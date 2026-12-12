import json
import typing as tp

from ngate_common import Constants, SessionStorageSize
from ngconfigdemon import ng_generator


class TNTConfigGenerator(ng_generator.ng_generator):
    def __init__(self, configurationFile: str) -> None:
        super().__init__(configurationFile)


    def genTNTconfig(self) -> str:
        return self.genConfig()


    def genConfig(self) -> str:
        tnt_cnf_obj = self.getConfig()
        tnt_cnf_str = json.dumps(tnt_cnf_obj, indent=2, sort_keys=True)
        return tnt_cnf_str


    def getConfig(self) -> tp.Dict[str, tp.Any]:
        tnt_conf_obj = {'tnt_listen_addr': self.cnfMgr.serverCnf.cluster.tnt_addr,
                        'tnt_listen_port': self.cnfMgr.serverCnf.cluster.tnt_port,
                        'tnt_replicator_passwd': self.cnfMgr.serverCnf.cluster.tnt_replicator_passwd,
                        'session_absolute_timeout': self.cnfMgr.serverCnf.sessionAbsoluteTimeout,
                        'session_parking_timeout': self.cnfMgr.serverCnf.sessionParkTimeMinutes,
                        'session_aborting_timeout': self.cnfMgr.serverCnf.sessionAbortTimeMinutes,
                        'session_extra_auth_timeout': self.cnfMgr.serverCnf.sessionExtraAuthTimeMinutes,
                        'session_connecting_timeout': self.cnfMgr.serverCnf.sessionConnectionTimeMinutes,
                        'session_storage_size': self.getTNTsessionStorageSize(),
                        'log_level': self.getTNTLogLevel(),
                        'tnt_other_nodes': [ip + ':' + str(self.cnfMgr.serverCnf.cluster.tnt_port) for ip in
                                            self.cnfMgr.serverCnf.cluster.otherNodes],
                        'selfNodeID': self.cnfMgr.serverCnf.cluster.selfNodeID,
                        'selfCodename': self.cnfMgr.serverCnf.cluster.selfCodename,
                        'ip_ranges': self.getIPranges(),
                        'use_syslog': self.cnfMgr.serverCnf.useSyslogForTarantool,
                        'log_nonblock': self.cnfMgr.serverCnf.logNonblock,
                        'replication_sync_lag': self.cnfMgr.serverCnf.replicationSyncLag,
                        'login_portal_tnt_index_enabled': self.cnfMgr.serverCnf.login_portal_tnt_index_enabled}
        res_obj = {'ng-tnt-config': tnt_conf_obj}
        return res_obj


    def getIPranges(self) -> tp.List[tp.Dict[str, tp.Any]]:
        ip_ranges = []
        for node_obj in self.cnfMgr.serverCnf.cluster.nodes:
            for range_obj in node_obj.ip_ranges:
                range_dict = range_obj.to_dict()
                ip_ranges.append(range_dict)

        return ip_ranges


    def getTNTLogLevel(self) -> int:
        result = 5

        if 0 == self.cnfMgr.serverCnf.backendLogMaxLevel:
            result = 2  # SYSERROR + ERROR
        elif 1 == self.cnfMgr.serverCnf.backendLogMaxLevel:
            result = 3  # CRITICAL
        elif 2 == self.cnfMgr.serverCnf.backendLogMaxLevel:
            result = 4  # WARNING
        elif 3 == self.cnfMgr.serverCnf.backendLogMaxLevel:
            result = 5  # INFO
        elif 4 == self.cnfMgr.serverCnf.backendLogMaxLevel:
            result = 6  # VERBOSE

        if self.cnfMgr.serverCnf.enableDebugLog:
            result = 6  # VERBOSE

        return result

    # Set session_secret_string in tnt_conf.json as 256 if there are inappropriate values
    def getTNTsessionStorageSize(self) -> int:
        if (self.cnfMgr.serverCnf.sessionStorageSize is None) or (self.cnfMgr.serverCnf.sessionStorageSize < SessionStorageSize.MIN_SIZE):
            return SessionStorageSize.MIN_SIZE
        elif self.cnfMgr.serverCnf.sessionStorageSize > SessionStorageSize.MAX_SIZE:
            return SessionStorageSize.MAX_SIZE
        return self.cnfMgr.serverCnf.sessionStorageSize


if __name__ == '__main__':
    confGen = TNTConfigGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
    config = confGen.genTNTconfig()
    print(config)
