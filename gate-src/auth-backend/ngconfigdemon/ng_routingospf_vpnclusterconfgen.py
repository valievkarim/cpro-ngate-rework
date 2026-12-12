import ipaddress
import typing as tp

from ngate_common import Constants, VPNBalancingType, HTTPPortal
from ngconfigdemon import ng_generator

from jinja2 import Environment, FileSystemLoader, select_autoescape


class RoutingOSPFBalancingConfGenerator(ng_generator.ng_generator):
    def __init__(self, configurationFile: str) -> None:
        super().__init__(configurationFile)
        self.ospfActive = (VPNBalancingType.ROUTING_OSPF == self.cnfMgr.serverCnf.cluster.vpn_balancing.vpnBalancingType)


    def genRoutingOSPFConf(self) -> tp.Tuple[str, str]:
        result_ospf_daemons = self.routingOSPFDaemonsSection()
        result_ospf_ospfd = ''

        if self.ospfActive:
            result_ospf_ospfd = result_ospf_ospfd + self.routingOSPFospfdSection()
        else:
            return result_ospf_daemons, ''
        return result_ospf_daemons, result_ospf_ospfd


    def routingOSPFDaemonsSection(self) -> str:
        env = Environment(loader=FileSystemLoader(Constants.OSPF_FRR_TEMPLATE_DIR),
                          autoescape=select_autoescape(),
                          extensions=[
                              'jinja2.ext.loopcontrols',  # add 'continue' tag
                          ],
                          finalize=lambda x: x if x is not None else '',  # suppress errors when rendering 'None'
                          # whitespace control
                          trim_blocks=True,
                          lstrip_blocks=True
                          )
        template = env.get_template(Constants.OSPF_FRR_DAEMONS_TEMPLATE)
        return template.render(ospfd='yes' if self.ospfActive else 'no')


    def routingOSPFospfdSection(self) -> str:
        res = ''
        res = res + """
hostname """ + str(self.cnfMgr.serverCnf.cluster.vpn_balancing.hostname)
        res = res + """
password """ + str(self.cnfMgr.serverCnf.cluster.vpn_balancing.password) + '\n'
        res = res + 'router ospf'
        res = res + """
 ospf router-id """ + str(self.cnfMgr.serverCnf.cluster.vpn_balancing.router_id)
        net_addr_mask = str(self.cnfMgr.serverCnf.cluster.vpn_balancing.net_address) + u'/' + str(self.cnfMgr.serverCnf.cluster.vpn_balancing.net_mask)
        slash_netmask = ipaddress.IPv4Network(net_addr_mask).prefixlen
        res = res + """
 network """ + str(self.cnfMgr.serverCnf.cluster.vpn_balancing.net_address) + '/' + str(slash_netmask) + ' area ' + str(self.cnfMgr.serverCnf.cluster.vpn_balancing.net_area) + '\n'
        res = res + ' redistribute kernel\n'
        res = res + ' distribute-list onlyvpn out connected\n'
        for site in self.cnfMgr.serverCnf.sites:
            if isinstance(site, HTTPPortal) and site.tunnel:
                network_addr = str(site.tunnel.ClientAddress['startIPStr'])
                netmask = str(site.tunnel.netmask)
                vpn_permit = str(ipaddress.IPv4Network(network_addr + u'/' + netmask, strict=False))

                res = res + """
 access-list onlyvpn permit """ + vpn_permit + '\n'

        res = res + 'access-list onlyvpn deny any\n'
        res = res + '''ip prefix-list PL-DENY-ROUTES deny any

route-map RM-DENY-ROUTES permit 10
 match ip address prefix-list PL-DENY-ROUTES

ip protocol ospf route-map RM-DENY-ROUTES
log syslog
'''


        return res


if __name__ == '__main__':
    routingOSPFGen = RoutingOSPFBalancingConfGenerator(Constants.CONFIG_NEXT_CNF_FNAME)
    routingospf_daemonscnf, routingospf_ospfdcnf = routingOSPFGen.genRoutingOSPFConf()
    print(routingospf_daemonscnf)
    print(routingospf_ospfdcnf)
