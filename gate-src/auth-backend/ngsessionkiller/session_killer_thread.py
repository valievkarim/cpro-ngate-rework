import asyncio
import base64
import json
import threading
import time
import traceback
import typing as tp

import aiohttp
from certool_interact import CertoolInteract

from ngate_common import ng_log, Constants, ConfigurationManager
from .db_session import SessionMgr
from .sessionkiller_constants import SessionKillerConstants


async def kill_ip_ws_proxy_sessions_by_id(ids: tp.List[str], anyTunnel: bool) -> tp.Tuple[
    tp.List[str], tp.Optional[str]]:
    if not anyTunnel:
        return [], None
    error = None
    killed = None
    try:
        url = 'http://' + SessionKillerConstants.IP_WS_PROXY_LISTEN_ADDR + ':' + \
              str(SessionKillerConstants.IP_WS_PROXY_LISTEN_PORT) + '/v01/kill_sessions'
        async with aiohttp.ClientSession() as session:
            async with session.post(url, json={"SessID": ids}) as resp:
                json_data = await resp.json()
                killed = []
                if "KilledSessID" in json_data:
                    killed = json_data["KilledSessID"]
    except Exception as e:
        error = str(e)
    return killed, error


def get_cert_serials_from_crl(binary_data: bytes) -> tp.Set[str]:
    crl_json = json.dumps({"crl": base64.b64encode(binary_data).decode()})
    crl_parsed = CertoolInteract.crlParseCrlJson(Constants.PKI_OWNER, crl_json)
    if 'Entries' in crl_parsed['Crl']:
        return set(crl_parsed['Crl']['Entries'])
    return set()


class SessionKiller:
    stopper = threading.Event()
    worker = None  # type: SessionKillerThread

    @staticmethod
    def wrap2json(jsonData: tp.Any) -> str:
        return json.dumps(jsonData, indent=2, sort_keys=True)

    @staticmethod
    def getStatus() -> str:
        obj = {}
        if SessionKiller.worker is not None:
            obj['Status'] = SessionKiller.worker.getStatus()
        else:
            obj['Status'] = SessionKillerThread.STOPPED
        return SessionKiller.wrap2json(obj)

    @staticmethod
    def reset() -> str:
        SessionKiller.stopper.set()
        if SessionKiller.worker is not None:
            ng_log.logCrit(Constants.PKI_SUPERUSER, 'Waiting another killer process to finish...',
                           'Reseting in progress...')
            SessionKiller.worker.join()
            ng_log.logCrit(Constants.PKI_SUPERUSER, 'Waiting another killer process to finish...', 'Reseting done')

        SessionKiller.stopper.clear()
        st = SessionKiller.getStatus()
        if SessionKiller.worker is not None:
            SessionKiller.worker.resetStatus()
        return st

    @staticmethod
    def start(cnfMgr: ConfigurationManager, sessionMgr: SessionMgr, anyTunnel: bool) -> str:
        if SessionKiller.worker is not None and SessionKiller.worker.getStatus() != SessionKillerThread.STOPPED:
            ng_log.logCrit(Constants.PKI_SUPERUSER, 'Another killer process is in progress. Reset it first.', 'Ignored')
            raise RuntimeError('Another killer process is in progress. Reset it first.')

        SessionKiller.stopper.set()
        if SessionKiller.worker is not None:
            ng_log.logCrit(Constants.PKI_SUPERUSER, 'Waiting another killer process to finish...', None)
            SessionKiller.worker.join()
            ng_log.logCrit(Constants.PKI_SUPERUSER, 'Waiting another killer process to finish...', 'Done')

        SessionKiller.stopper.clear()
        SessionKiller.worker = SessionKillerThread(stopper=SessionKiller.stopper, cnfMgr=cnfMgr, sessionMgr=sessionMgr,
                                                   anyTunnel=anyTunnel)
        SessionKiller.worker.start()

        return SessionKiller.getStatus()


async def load_crl_from_cdp(cdp_url: str, session: aiohttp.ClientSession):
    try:
        async with session.get(cdp_url, timeout=5) as resp:
            res = await resp.read()
            return get_cert_serials_from_crl(res)
    except Exception as e:
        ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Error while downloading crl from {}'.format(cdp_url),
                      str(e) + '\n' + repr(traceback.format_exc()))
        return []


class SessionKillerThread(threading.Thread):
    STOPPED, WORKING = range(1, 3)

    #: An event that tells the thread to stop
    stopper = None  # type: threading.Event
    cnfMgr = None  # type: ConfigurationManager
    sessionMgr = None  # type: SessionMgr
    anyTunnel = None  # type: bool
    workerStatus = STOPPED

    def __init__(self, stopper: threading.Event, cnfMgr: ConfigurationManager, sessionMgr: SessionMgr, anyTunnel: bool):
        super(SessionKillerThread, self).__init__()
        self.stopper = stopper
        self.cnfMgr = cnfMgr
        self.sessionMgr = sessionMgr
        self.anyTunnel = anyTunnel

    def run(self) -> None:
        try:
            self.workerStatus = self.WORKING

            time.sleep(SessionKillerConstants.SECONDS_SLEEP_BEFORE_START)

            loop = asyncio.new_event_loop()
            asyncio.set_event_loop(loop)

            cdp_checker = loop.create_task(self.cpd_checker())
            ip_ws_checker = loop.create_task(self.ip_ws_checker())

            loop.run_until_complete(ip_ws_checker)
            loop.run_until_complete(cdp_checker)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "Error killing sessions", str(e))
            self.workerStatus = self.STOPPED
        ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'Working finished', None)

    def getStatus(self) -> int:
        return self.workerStatus

    def resetStatus(self) -> None:
        self.workerStatus = self.STOPPED

    async def check_cdp(self):
        ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'Checking cdp', None)
        serial_numbers = set()  # type: tp.Set[str]

        try:
            async with aiohttp.ClientSession() as session:
                tasks = []
                for cdp in self.cnfMgr.serverCnf.CDPs:
                    tasks.append(asyncio.ensure_future(load_crl_from_cdp(cdp, session)))

                crl_serials = await asyncio.gather(*tasks)
                for serials in crl_serials:
                    serial_numbers.update(serials)
        except Exception as e:
            ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Error while downloading crls',
                          str(e) + '\n' + repr(traceback.format_exc()))
            return

        if self.stopper.is_set():
            return

        aborted_ids = []
        error = None
        try:
            if serial_numbers:
                # ОСТОРОЖНО, ниже присутствует синхронная операция по сети. Мы того не хотели, но пришлось
                aborted_ids, error = self.sessionMgr.abortSessionsByCertSerial(list(serial_numbers))
        except Exception as e:
            error = e
        if error:
            ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Error while aborting session by cert serial',
                          str(error))

        ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'CDP KILLER: Aborted {} sessions'.format(len(aborted_ids)), None)
        if aborted_ids:
            ng_log.logDebug(SessionKillerConstants.PKI_SUPERUSER, 'CDP KILLER: Aborted {}'.format(', '.join(aborted_ids)), None)

    async def cpd_checker(self):
        # Одна секунда для отложенного запуска
        await asyncio.sleep(1)

        if not self.cnfMgr.serverCnf.CDPs:
            ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER, 'No CDP in config. CDP check stopped', None)
            return

        while not self.stopper.is_set() and self.workerStatus != self.STOPPED:
            start_time = time.time()

            try:
                await self.check_cdp()
            except Exception as e:
                ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Error on cdp check', f'{str(e)}: '
                                                                                          f'{traceback.format_exc()}')

            spent_time = time.time() - start_time
            to_wait = self.cnfMgr.serverCnf.CDPCheckPeriod * 60 - spent_time

            if to_wait > 0:
                await asyncio.sleep(to_wait)

    async def check_ip_ws(self):
        # ng_log.logDebug(SessionKillerConstants.PKI_SUPERUSER, 'Checking ip-ws killed sessions', None)
        try:
            while True:
                # ОСТОРОЖНО, ниже присутствует синхронная операция по сети. Мы того не хотели, но пришлось
                killed_sessions = self.sessionMgr.getKilledSessions(SessionKillerConstants.SESSIONS_PER_REQUEST_LIMIT)
                if not killed_sessions:
                    return
                ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER,
                               'Got {} killed sessions'.format(len(killed_sessions)), None)
                for killed_session in killed_sessions:
                    ng_log.logInfo(SessionKillerConstants.PKI_SUPERUSER,
                                   'Got killed session id', killed_session)
                killed_in_ip_ws, error = await kill_ip_ws_proxy_sessions_by_id(killed_sessions, self.anyTunnel)
                if error:
                    ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Error while aborting sessions in ip-ws', str(error))
                    return
                self.sessionMgr.removeKilledSessions(killed_sessions)
                if len(killed_sessions) != SessionKillerConstants.SESSIONS_PER_REQUEST_LIMIT:
                    break
                ng_log.logWarning(SessionKillerConstants.PKI_SUPERUSER, 'Killing sessions limit exceed', None)
        except Exception as e:
            ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Error while aborting sessions in ip-ws', str(e))

    async def ip_ws_checker(self):
        # Одна секунда для отложенного запуска
        await asyncio.sleep(1)

        while not self.stopper.is_set() and self.workerStatus != self.STOPPED:
            start_time = time.time()

            try:
                await self.check_ip_ws()
            except Exception as e:
                ng_log.logErr(SessionKillerConstants.PKI_SUPERUSER, 'Error on ip ws check', f'{str(e)}: '
                                                                                            f'{traceback.format_exc()}')

            spent_time = time.time() - start_time
            to_wait = 20 - spent_time

            if to_wait > 0:
                await asyncio.sleep(to_wait)
