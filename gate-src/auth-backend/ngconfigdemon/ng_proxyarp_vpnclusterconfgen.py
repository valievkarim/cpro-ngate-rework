import typing as tp

from ngate_common import Constants, VPNBalancingType
from ngconfigdemon import ng_generator


class ProxyARPBalancingConfGenerator(ng_generator.ng_generator):
    """
    #
    # sysctl.d/99-proxyarp.conf - Configuration file for enabling proxy arp
    #

    net.ipv4.conf.ens34.proxy_arp=1
    """
    def __init__(self, configurationFile: str) -> None:
        super().__init__(configurationFile)

    def genProxyARPConf(self) -> tp.Tuple[bool, str]:
        result = ''
        if VPNBalancingType.PROXY_ARP == self.cnfMgr.serverCnf.cluster.vpn_balancing.vpnBalancingType:
            result = result + self.proxyARPSection()
        else:
            return False, result
        return True, result


    def proxyARPSection(self) -> str:
        res = '#\n'
        res = res + '# sysctl.d/99-proxyarp.conf - Configuration file for enabling proxy arp\n'
        res = res + '#\n\n'
        return res


if __name__ == '__main__':
    proxyARPGen = ProxyARPBalancingConfGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
    (status, proxyarpcnf) = proxyARPGen.genProxyARPConf()
    print(proxyarpcnf)
