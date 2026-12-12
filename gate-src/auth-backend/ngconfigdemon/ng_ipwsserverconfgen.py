import typing as tp

from ngate_common import VPNBalancingType, HTTPPortal, Constants
from ngconfigdemon import ng_generator


class IPWSServerConfigGenerator(ng_generator.ng_generator):
    def __init__(self, configurationFile: str) -> None:
        super().__init__(configurationFile)

    def genIPWSServerConfig(self) -> str:
        result = ""
        (doGen, serverLocalIP, serverLocalPort, Interface) = self.getCommonFields()
        if doGen:
            result = self.genConfig(serverLocalIP, serverLocalPort, Interface)

        return result


    def getCommonFields(self) -> tp.Tuple[bool, tp.Any, tp.Any, tp.Any]:
        doGen = False
        serverLocalIP = None
        serverLocalPort = None
        Interface = None
        for site in self.cnfMgr.serverCnf.sites:
            if isinstance(site, HTTPPortal) and site.tunnel:
                doGen = True
                if serverLocalIP is None:
                    serverLocalIP = site.tunnel.serverLocalIP
                if serverLocalPort is None:
                    serverLocalPort = site.tunnel.serverLocalPort
                if Interface is None:
                    Interface = site.tunnel.interface

                if serverLocalIP != site.tunnel.serverLocalIP or serverLocalPort != site.tunnel.serverLocalPort or Interface != site.tunnel.interface:
                    raise ValueError('Server local IP, Server local port and Interface for all dynamic-tunnel resources for all sites should be the same.')

        return doGen, serverLocalIP, serverLocalPort, Interface

    def genConfig(self, serverLocalIP: tp.Any, serverLocalPort: tp.Any, Interface: tp.Any) -> str:

        result = """
listen=""" + str(serverLocalIP) + """
port=""" + str(serverLocalPort) + """
tunnel=""" + str(Interface) + """
diraddr=""" + str(self.cnfMgr.serverCnf.backendAddr) + """
dirport=""" + str(self.cnfMgr.serverCnf.backendPort) + """
sessionsthreads=""" + str(self.cnfMgr.serverCnf.vpnProcessingThreads) + """
queuesthreads=""" + str(self.cnfMgr.serverCnf.vpnTunnelThreads) + """


"""

        for site in self.cnfMgr.serverCnf.sites:
            if isinstance(site, HTTPPortal) and site.tunnel:
                result += """
# """ + site.tunnel.name + """
address=""" + str(site.tunnel.gatewayAddress) + """
"""
        MTU_res = 1500
        for site in self.cnfMgr.serverCnf.sites:
            if isinstance(site, HTTPPortal) and site.tunnel:
                if MTU_res > site.tunnel.MTU:
                    MTU_res = site.tunnel.MTU

        result += """
mtu=""" + str(MTU_res) + """
"""
        if VPNBalancingType.PROXY_ARP == self.cnfMgr.serverCnf.cluster.vpn_balancing.vpnBalancingType:
            result += """
proxyarp=1\n"""
        if VPNBalancingType.ROUTING_OSPF == self.cnfMgr.serverCnf.cluster.vpn_balancing.vpnBalancingType:
            result += """
interfacename=""" + str(self.cnfMgr.serverCnf.cluster.vpn_balancing.internalIface) + """
delay=""" + str(self.cnfMgr.serverCnf.cluster.vpn_balancing.buffer_delay) + """
"""
        return result


if __name__ == '__main__':
    confGen = IPWSServerConfigGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
    config = confGen.genIPWSServerConfig()
    print(config)
