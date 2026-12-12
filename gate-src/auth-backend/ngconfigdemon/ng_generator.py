import typing as tp
import urllib.parse

from ngate_common import ConfigurationManager, HTTPPortal, StreamPortal, PortalBase, ResourceBase, IPSecCommunity


class ng_generator:
    cnfMgr = None  # type: ConfigurationManager

    def __init__(self, configurationFile: str) -> None:
        self.cnfMgr = ConfigurationManager(configurationFile)
        self.cnfMgr.parseConfigFile()

    def isCSPKey(self, cred: tp.Dict[str, tp.Any]) -> bool:
        try:
            if 1 == cred['privateKeyType']:
                return True
            return False
        except KeyError as e:
            raise TypeError('Invalid credentials dict passed to isCSPKey')

    def credentialsAreConsistent(self, serv_cred_list: tp.List[tp.Dict[str, tp.Any]]) -> bool:
        return all(self.isCSPKey(cred) for cred in serv_cred_list) or len(serv_cred_list) == 1

    def getSafeString(self, str_arg: str) -> str:
        return urllib.parse.quote(str_arg.encode('utf8'), safe='')

    def getSiteDesc(self, site: PortalBase) -> str:
        if isinstance(site, HTTPPortal):
            return "'%s' ('%s:%s')" % (site.name, site.serverName, str(site.listenPort))
        elif isinstance(site, StreamPortal):
            return "'%s' (':%s')" % (site.name, str(site.listenPort))
        raise RuntimeError('Unknown portal type: ' + str(type(site)))

    def getResourceDesc(self, site: PortalBase, res: ResourceBase) -> str:
        return "'" + res.name + "'" + " " + self.getSiteDesc(site)

    def getSiteStoreName(self, cnfID: int, site: PortalBase) -> str:
        if isinstance(site, HTTPPortal):
            return 'ng_site_trusted_ROOT_{0:0>6}_{1}_{2}'.format(cnfID, self.getSafeString(site.serverName), site.listenPort)
        elif isinstance(site, StreamPortal):
            return 'ng_site_trusted_ROOT_{0:0>6}_{1}'.format(cnfID, site.listenPort)

        raise RuntimeError('Unknown portal type: ' + str(type(site)))

    def getCommunityStoreName(self, cnfID: int, community: IPSecCommunity) -> str:
        return f"ng_ipsec_trusted_ROOT_{cnfID:0>6}_{community.id}"

    def getResStoreName(self, cnfID: int, site: PortalBase, res: ResourceBase) -> str:
        if isinstance(site, HTTPPortal):
            site_serverName = self.getSafeString(site.serverName)
            res_name = self.getSafeString(res.name)
            return 'ng_res_trusted_ROOT_{0:0>6}_{1}_{2}_{3}'.format(cnfID, site_serverName, site.listenPort, res_name)
        elif isinstance(site, StreamPortal):
            return 'ng_res_trusted_ROOT_{0:0>6}_{1}'.format(cnfID, site.listenPort)

        raise RuntimeError('Unknown portal type: ' + str(type(site)))
