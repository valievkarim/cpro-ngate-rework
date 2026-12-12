import ipaddress
import json
import sys
import time
import math
import typing as tp

import msgpack  # type: ignore
import ngate_crypto
import tarantool  # type: ignore
from tarantool.const import ITERATOR_ALL  # type: ignore

from ngate_common import ng_log, Constants, ConfigurationManager, ResourceBase, DynamicTunnel


class LimitError(Exception):
    pass


class SessionState:
    # nil is state -1

    SESS_EXTRA_AUTH_STATE = 0
    # unused state 1

    SESS_PARKED_STATE = 2
    SESS_ACTIVE_STATE = 3

    SESS_IP_RELEASE_STATE = 4
    # unused state 5

    SESS_ABORTED_STATE = 6
    # unused state 7


class Session:

    SESS_ID = 0
    SESS_HOST = 1
    SESS_RESOURCES = 2
    SESS_START_TIME = 3
    SESS_EXPIRY_TIME = 4
    SESS_LOGIN_NAME = 5
    SESS_USER_NAME = 6
    SESS_CLIENT_IP = 7
    SESS_CERT_SERIAL = 8
    SESS_AUTH_TYPE = 9
    SESS_AUTH_ALGO = 10
    SESS_EXTRA_DATA = 11
    SESS_ENCRYPTED_PASS = 12
    # can be changed only by tnt
    SESS_ACTIVE_NODE = 13
    SESS_STATE = 14
    SESS_STATE_EXPIRY_TIME = 15
    # --
    SESS_HMAC = 16
    SESS_FIELDS_NUM = 17

    id_cookie = None  # type: str
    host = None  # type: str
    resources = None  # type: tp.List[tp.Any]
    startTime = None  # type: int
    expiryTime = None  # type: int
    login = None  # type: str
    username = None  # type: str
    clientIP = None  # type: tp.Optional[str]
    cert_serial = None  # type: str
    auth_type = None  # type: int
    auth_algo = None  # type: int
    extra_data = None  # type: str
    encrypted_pass = None  # type: str
    active_node = None  # type: str
    state = None  # type: tp.Optional[int]
    stateExpiryTime = None  # type: tp.Optional[int]

    def __repr__(self):
        return f'Session({self.id_cookie!r}, {self.host!r}, {self.resources!r}, {self.startTime!r}, ' \
               f'{self.expiryTime!r}, {self.login!r}, {self.username!r}, {self.clientIP!r}, {self.cert_serial!r}, ' \
               f'{self.auth_type!r}, {self.auth_algo!r}, {self.extra_data!r}, {self.encrypted_pass!r}, {self.active_node!r}, ' \
               f'{self.state!r}, {self.stateExpiryTime!r})'

    def fromValues(self, id_cookie: str, host: str, resources: tp.List[ResourceBase], startTime: int, expiryTime: int,
                   login: str, username: str, clientIP: tp.Optional[str], cert_serial: str, auth_type: int, auth_algo: int,
                   extra_data: str) -> None:
        self.id_cookie = id_cookie
        self.host = host
        self.resources = []
        for res in resources:
            res_dict = res.to_dict()
            self.resources.append(res_dict)
        self.startTime = startTime
        self.expiryTime = expiryTime
        self.login = login
        self.username = username
        self.clientIP = clientIP
        self.cert_serial = cert_serial if cert_serial is not None else ''
        self.auth_type = auth_type
        self.auth_algo = auth_algo
        self.extra_data = extra_data
        self.active_node = ""
        self.state = None
        self.stateExpiryTime = None

    @staticmethod
    def _decode_as_string(val: tp.AnyStr, encoding: str = 'utf-8') -> tp.Any:
        if isinstance(val, bytes):
            return val.decode(encoding)
        return val

    def fromTuple(self, tupl_obj):
        self.id_cookie = self._decode_as_string(tupl_obj[self.SESS_ID])
        self.host = self._decode_as_string(tupl_obj[self.SESS_HOST])
        self.resources = msgpack.unpackb(tupl_obj[self.SESS_RESOURCES])
        self.startTime = tupl_obj[self.SESS_START_TIME]
        self.expiryTime = tupl_obj[self.SESS_EXPIRY_TIME]
        self.login = self._decode_as_string(tupl_obj[self.SESS_LOGIN_NAME])
        self.username = self._decode_as_string(tupl_obj[self.SESS_USER_NAME])
        rawIP = tupl_obj[self.SESS_CLIENT_IP]
        if rawIP is None or 0 == rawIP:
            self.clientIP = None
        else:
            self.clientIP = str(ipaddress.IPv4Address(rawIP))
        serial = tupl_obj[self.SESS_CERT_SERIAL]
        self.cert_serial = self._decode_as_string(serial) if serial else None
        self.auth_type = tupl_obj[self.SESS_AUTH_TYPE]
        self.extra_data = self._decode_as_string(tupl_obj[self.SESS_EXTRA_DATA])
        self.encrypted_pass = self._decode_as_string(tupl_obj[self.SESS_ENCRYPTED_PASS])
        self.auth_algo = tupl_obj[self.SESS_AUTH_ALGO]
        self.active_node = self._decode_as_string(tupl_obj[self.SESS_ACTIVE_NODE])
        self.state = tupl_obj[self.SESS_STATE]
        self.stateExpiryTime = tupl_obj[self.SESS_STATE_EXPIRY_TIME]

    def toTuple(self) -> tp.Tuple[str, str, bytes, int, int, str, str, int, str, int, int, str, str]:
        rawIP = 0
        if self.clientIP is not None:
            rawIP = int(ipaddress.IPv4Address(self.clientIP))

        res_data = msgpack.packb(self.resources)

        return (self.id_cookie, self.host, res_data, self.startTime, self.expiryTime, self.login,
                self.username, rawIP, self.cert_serial, self.auth_type, self.auth_algo, self.extra_data, self.encrypted_pass)

    def toDict(self) -> tp.Dict[str, tp.Any]:
        res = {'SessID': self.id_cookie,
               'Login': self.login,
               'Username': self.username,
               'StartTime': self.startTime,
               'ExpiryTime': self.expiryTime,
               'Host': self.host,
               'ClientIP': self.clientIP,
               'AuthType': self.auth_type,
               'CertSerial': self.cert_serial,
               'Resources': self.resources,
               'State': self.state,
               'ActiveNode': self.active_node,
               'StateExpiryTime': self.stateExpiryTime,
               'ClientAlgorithm': self.auth_algo}
        return res

    def setPassword(self, password: str, encryption_password: str) -> None:
        if encryption_password:
            self.encrypted_pass = ngate_crypto.encrypt_password(self.login, password, encryption_password)



class SessionMgr:
    SESSION_ID_LEN = 32
    SESSION_SPASE_NAME = 'ng_session'
    cnfMgr = None  # type: ConfigurationManager
    cookieKey = ('', '')  # type: tp.Tuple[str, str]

    def __init__(self, cnfMgr: ConfigurationManager) -> None:
        self.cnfMgr = cnfMgr
        with open(Constants.NG_COOKIE_KEY_FILE, 'r') as f:
            cookie_key_json = json.load(f)
            self.cookieKey = (cookie_key_json["Key"], cookie_key_json["ExpKey"])


    def _getTNT(self, encoding=None, tnt_addr=None, tnt_port=None) -> tarantool.Connection:
        if tnt_addr is None:
            tnt_addr = self.cnfMgr.serverCnf.cluster.tnt_addr
        if tnt_port is None:
            tnt_port = self.cnfMgr.serverCnf.cluster.tnt_port
        try:
            tnt = tarantool.connect(tnt_addr, tnt_port, encoding=encoding)
        except tarantool.error.NetworkError as e:
            ng_log.logErr(None, 'Authentication database error', str(e))
            raise tarantool.error.NetworkError('Authentication database has been stopped on this node: ' + str(e))
        return tnt


    def listAllSessions(self) -> tp.List[Session]:
        result = []  # type: tp.List[Session]
        try:
            tnt = self._getTNT()
            sp = tnt.space(self.SESSION_SPASE_NAME)
            # Python3 tarantool bugs
            if sys.version_info.major == 3:
                tnt.encoding = None
            session_list = sp.select(index=0, iterator=ITERATOR_ALL)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(None, 'Database error occurred while sessions list: ', str(e))
            raise ValueError('Database error occurred while getting sessions list: ' + str(e))

        for sess_tuple in session_list:
            sess_obj = Session()
            sess_obj.fromTuple(sess_tuple)
            result.append(sess_obj)

        return result

    def searchSessions(self, sess_id: tp.Optional[str], auth_type: tp.Optional[int], username: tp.Optional[str],
                       login: tp.Optional[str], host: tp.Optional[str], cert_number: tp.Optional[str],
                       client_ip: tp.Optional[int], status: tp.Optional[int]) -> tp.Tuple[int, tp.List[Session], int]:
        result = []  # type: tp.List[Session]
        try:
            tnt = self._getTNT()
            total_num, session_list, total_sessions = tnt.call('search_sessions', sess_id, auth_type, username, login, host, cert_number, client_ip, status)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(None, 'Database error occurred while sessions list: ', str(e))
            raise ValueError('Database error occurred while getting sessions list: ' + str(e))

        for sess_tuple in session_list:
            sess_obj = Session()
            sess_obj.fromTuple(sess_tuple)
            result.append(sess_obj)

        return total_num, result, total_sessions

    def _abortSessionsBy(self, func: str, *args: tp.Any) -> tp.Tuple[tp.List[str], tp.Optional[str]]:
        try:
            tnt = self._getTNT()
            deleted, error = tnt.call(func, args)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(None, f'Database error occurred while killing session by {func}: ', str(e))
            raise ValueError(f'Database error occurred while killing session by {func}: ' + str(e))
        return [delete.decode() for delete in deleted], error

    def abortSessionsById(self, sess_ids: tp.List[str]) -> tp.Tuple[tp.List[str], tp.Optional[str]]:
        return self._abortSessionsBy('abort_sessions_by_id', sess_ids)

    def abortSessionsByCertSerial(self, cert_serials: tp.List[str]) -> tp.Tuple[tp.List[str], tp.Optional[str]]:
        return self._abortSessionsBy('abort_sessions_by_cert_serial',
                                     ['0x' + serial.removeprefix('0x').upper() for serial in cert_serials])

    def abortSessionsByUserUId(self, uids: tp.List[str]) -> tp.Tuple[tp.List[str], tp.Optional[str]]:
        return self._abortSessionsBy('abort_sessions_by_user_unique_id', uids)

    def abortSessionsByIp(self, ips: tp.List[str]) -> tp.Tuple[tp.List[str], tp.Optional[str]]:
        return self._abortSessionsBy('abort_sessions_by_ip',
                                     [int(ipaddress.IPv4Address(ip)) for ip in ips])


    def getKilledSessions(self, limit=0) -> tp.List[str]:
        try:
            tnt = self._getTNT()
            sessions = [sess.decode() for sess in tnt.call('get_killed_sessions', (limit,))[0]]
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(None, 'Database error occurred while getting killed sessions: ', str(e))
            raise ValueError('Database error occurred while getting killed sessions:  ' + str(e))
        return sessions


    def removeKilledSessions(self, sessions: tp.List[str]) -> None:
        try:
            tnt = self._getTNT()
            tnt.call('remove_killed_sessions', (sessions, ))
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(None, 'Database error occurred while removing killed sessions: ', str(e))
            raise ValueError('Database error occurred while removing killed sessions:  ' + str(e))


    def checkSessionID(self, id_hmac: str) -> bool:
        return ngate_crypto.check_cookie(id_hmac, self.cookieKey[0], self.cookieKey[1])


    def getIpPoolsStat(self):
        tnt = self._getTNT(encoding='utf-8')
        return tnt.call('ng_ip_pools_stat')


    class __DBError:
        TNT_NO_ERR = 0
        TNT_INTERNAL_ERR = 1
        TNT_SESSIONS_LIMIT_EXCEEDED_ERR = 2
        TNT_SESSION_NOT_FOUND_ERR = 3


    def __getNextAddr(self, tnt, host, resource_name, userInfo) -> str:
        ng_log.logDebug(userInfo['login'], userInfo['realIP'] + " None Getting next address for "
                                     + host + "/" + resource_name, None)
        try:
            call_res = tnt.call('lease_IP', host, resource_name)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(userInfo['login'], userInfo['realIP']
                                       + ' None Database error occurred while getting/leasing a new IP address for '
                                       + host + '/' + resource_name + ': ', str(e))
            raise ValueError('Database error occurred: ' + str(e))

        if call_res.return_code:
            msg = 'Error obtaining IP address for ' + host + '/' + resource_name + ': '
            print(msg + ': ' + call_res.return_message)
            ng_log.logErr(userInfo['login'], userInfo['realIP'] + ' None ' + msg,
                                       call_res.return_message)
            raise ValueError(msg + call_res.return_message)

        rawIP = call_res.data[0]
        if rawIP is None or rawIP == 0:
            msg = "Resource '" + host + "/" + resource_name + "' run out of IP addresses!"
            ng_log.logErr(userInfo['login'],
                                       userInfo['realIP'] + ' None ' + msg,
                                       "Fail to issue an address.")
            raise ValueError(msg)

        clientIP = str(ipaddress.IPv4Address(rawIP))

        ng_log.logDebug(userInfo['login'], userInfo['realIP'] + " " + clientIP + " Leased IP for "
                                     + host + "/" + resource_name, "Success")
        return clientIP


    def __createSessionID(self) -> str:
        return ngate_crypto.create_cookie(self.SESSION_ID_LEN, self.cookieKey[0], self.cookieKey[1])


    def __createSession(self, tnt, host=None, login=None, username=None, resources=None, realIP=None, auth_type=None,
                        auth_algo=None, cert_serial=None, extra_data='', method='create_active_session', password=None,
                        encryption_password=None, extra_args_tuple=None, absolute_timeout=None) -> tp.Tuple[str, tp.Optional[str]]:
        id_cookie = self.__createSessionID()
        clientIP = None
        userInfo = {'login': login, 'realIP': realIP, 'prefix': realIP + ' None'}
        for res in resources:
            if isinstance(res, DynamicTunnel):
                clientIP = self.__getNextAddr(tnt, host, res.name, userInfo)
                userInfo['prefix'] = realIP + ' ' + clientIP
                break

        now = time.time()

        if absolute_timeout is None:
            absolute_timeout = self.cnfMgr.serverCnf.sessionAbsoluteTimeout

        if absolute_timeout > 24 * 60 - 1:
            # Date/time logic (especially weekdays constraints) will not work,
            # if sessionAbsoluteTimeout more than 1 day.
            absolute_timeout = 24 * 60 - 1

        delta = 60 * absolute_timeout
        start_time = int(math.floor(now)) - 20
        expiry_time = int(math.floor(now + delta)) + 20

        sess_obj = Session()
        sess_obj.fromValues(id_cookie, host=host, resources=resources, startTime=start_time, expiryTime=expiry_time,
                            login=login, username=username, clientIP=clientIP, cert_serial=cert_serial,
                            auth_type=auth_type, auth_algo=auth_algo, extra_data=extra_data)

        if password:
            sess_obj.setPassword(password, encryption_password)

        sess_tuple = sess_obj.toTuple()

        try:
            if extra_args_tuple:
                sess_tuple = sess_tuple + extra_args_tuple
            call_res = tnt.call(method, *sess_tuple)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(userInfo['login'],
                                       userInfo['prefix'] + 'Database error occurred while creating new session: ',
                                       str(e))
            raise ValueError('Database error occurred while creating a session: ' + str(e))

        if call_res.return_code:
            msg = 'Error occurred while creating new session: ' + call_res.return_message
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(id_cookie))
            raise ValueError(msg)

        err, err_msg = call_res.data
        if err != SessionMgr.__DBError.TNT_NO_ERR:
            if err == SessionMgr.__DBError.TNT_SESSIONS_LIMIT_EXCEEDED_ERR:
                msg = 'Sessions limit exceeded'
                ng_log.logErr(userInfo['login'],
                                           userInfo['prefix'] + msg + ", " + str(err) + ", " + str(err_msg),
                                           ngate_crypto.hash_G_256_bits(id_cookie))
                raise LimitError(msg)
            msg = 'Can not create session'
            ng_log.logErr(userInfo['login'],
                                       userInfo['prefix'] + msg + ", " + str(err) + ", " + str(err_msg),
                                       ngate_crypto.hash_G_256_bits(id_cookie))
            raise ValueError(msg)

        msg = realIP + ' ' + str(clientIP) + " Created session for client"

        ng_log.logInfo(login, msg, ngate_crypto.hash_G_256_bits(id_cookie))

        return id_cookie, clientIP


    def __refreshSession(self, tnt, host, old_id, clientAlgo, userInfo) -> tp.Tuple[str, Session]:
        new_id = self.__createSessionID()
        try:
            call_res = tnt.call('refresh_session', host, clientAlgo, old_id, new_id)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + 'Database error occurred while refreshing a session: ', str(e))
            raise ValueError('Database error occurred while refreshing a session: ' + str(e))

        if call_res.return_code:
            msg = 'Error refreshing session: ' + call_res.return_message
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(old_id))
            raise ValueError(msg)

        res = call_res.data[0]
        if res is None or res[0] is None:
            msg = 'Can not refresh session.'
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(old_id))
            raise ValueError(msg)

        sess_obj = Session()
        sess_obj.fromTuple(res)
        return new_id, sess_obj


    def __parkSession(self, tnt, host, sess_id, userInfo) -> tp.Optional[Session]:
        try:
            call_res = tnt.call('park_session', host, sess_id)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + 'Database error occurred while parking a session: ', str(e))
            raise ValueError('Database error occurred while parking a session: ' + str(e))

        if call_res.return_code:
            msg = 'Error parking session: ' + call_res.return_message
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(sess_id))
            raise ValueError(msg)

        res = call_res.data[0]
        if res is None or res[0] is None:
            msg = 'Could not park session. Is it already parked?'
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(sess_id))
            return None

        sess_obj = Session()
        sess_obj.fromTuple(res)
        return sess_obj


    def __abortSession(self, tnt, host, client_algorithm, sess_id, userInfo) -> tp.Optional[Session]:
        try:
            call_res = tnt.call('abort_session', host, client_algorithm, sess_id)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + 'Database error occurred while aborting a session: ', str(e))
            raise ValueError('Database error occurred while aborting a session: ' + str(e))

        if call_res.return_code:
            msg = 'Error aborting session: ' + call_res.return_message
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(sess_id))
            raise ValueError(msg)

        res = call_res.data[0]
        if res is None or res[0] is None:
            msg = 'Could not abort session'
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(sess_id))
            return None

        sess_obj = Session()
        sess_obj.fromTuple(res)
        return sess_obj

    def __getSession(self, tnt, host, sess_id, userInfo, function_name, function_info):
        try:
            call_res = tnt.call(function_name, host, sess_id)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(userInfo['login'], userInfo[
                'prefix'] + 'Database error occurred while getting ' + function_info + ' session: ', str(e))
            raise ValueError('Database error occurred while getting ' + function_info + ' session: ' + str(e))

        if call_res.return_code:
            msg = 'Error getting ' + function_info + ' session: ' + call_res.return_message
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(sess_id))
            raise ValueError(msg)

        sess_tuple = call_res.data[0]
        if sess_tuple is None or sess_tuple[0] is None:
            msg = 'Can not find ' + function_info + ' session.'
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(sess_id))
            raise ValueError(msg)

        sess_obj = Session()
        sess_obj.fromTuple(sess_tuple)
        return sess_obj

    def __getActiveSession(self, tnt, host, sess_id, userInfo):
        return self.__getSession(tnt, host, sess_id, userInfo, 'get_active_session', 'active')

    def __getParkedSession(self, tnt, host, sess_id, userInfo):
        return self.__getSession(tnt, host, sess_id, userInfo, 'get_parked_session', 'parked')

    def __checkAccess(self, tnt, host, sess_id, resource_name, remote_addr, client_algorithm, userInfo):
        try:
            call_res = tnt.call("check_access", host, ngate_crypto.hash_G_256_bits(sess_id), resource_name, remote_addr, client_algorithm)
        except tarantool.error.DatabaseError as e:
            ng_log.logErr(userInfo['login'], userInfo[
                'prefix'] + 'Database error occurred while checking access: ', str(e))
            raise ValueError('Database error occurred while checking access: ' + str(e))

        if call_res.return_code:
            msg = 'Error while checking access: ' + call_res.return_message
            ng_log.logErr(userInfo['login'], userInfo['prefix'] + msg, ngate_crypto.hash_G_256_bits(sess_id))
            raise ValueError(msg)

        access, login, username, encrypted_pass = call_res.data[0]
        return access
