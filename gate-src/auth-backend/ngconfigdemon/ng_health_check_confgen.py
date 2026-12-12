import json
import typing as tp

from ngate_common import Constants
from ngconfigdemon import ng_generator


class HealthCheckConfigGenerator(ng_generator.ng_generator):
    def __init__(self, configurationFile: str) -> None:
        super().__init__(configurationFile)

    def genHealthCheckConfig(self) -> str:
        result = self.genConfig()
        return result

    def genConfig(self) -> str:
        health_check_obj = self.getConfig()
        health_check_str = json.dumps(health_check_obj, indent=2, sort_keys=True)
        return health_check_str

    def getConfig(self) -> tp.Dict[str, tp.Any]:
        ng_health_check_time_address = {}  # type: tp.Dict[str, tp.Any]
        ng_health_check_conf = {}  # type: tp.Dict[str, tp.Any]

        if (self.cnfMgr.serverCnf.cluster is not None) and (self.cnfMgr.serverCnf.cluster.health_check_ref_time is not None) and isinstance(self.cnfMgr.serverCnf.cluster.health_check_ref_time, int):
            ng_health_check_time_address["health_check_interval"] = self.cnfMgr.serverCnf.cluster.health_check_ref_time
            ng_health_check_time_address["health_check_address"] = self.getHealthcheckAddr()
            ng_health_check_conf["ng-health-check-config"] = ng_health_check_time_address
        else:
            raise ValueError("Bad value for Health check interval. A digit is expected, but got " + str(self.cnfMgr.serverCnf.cluster.health_check_ref_time))

        return ng_health_check_conf

    def getHealthcheckAddr(self) -> tp.Any:
        return self.cnfMgr.serverCnf.cluster.healthcheck_address if \
            self.cnfMgr.serverCnf.cluster.healthcheck_address else ""


if __name__ == '__main__':
    healthCheckGen = HealthCheckConfigGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
    healtcheckcnf = healthCheckGen.genHealthCheckConfig()
    print(healtcheckcnf)
