import os
import typing as tp

from ngmgmbase.mgmbase_constants import MGMBaseConstants


class ResolvConfGenerator:
    """
    The format of resolv.conf file is:
    domain example.com example.local example.net
    nameserver 1.2.3.4
    nameserver 8.8.8.8
    nameserver 4.4.4.4
    search co.ru aa.ru
    """

    def genResolvConf(self, configDict: tp.Dict[str, tp.Any]) -> tp.Tuple[bool, tp.Optional[str]]:
        result = ''
        DNSServers = configDict.get('DNSServer')
        DNSSearchDomains = configDict.get('DNSSearchDomain')
        if (not DNSServers) and (not DNSSearchDomains):
            return False, None

        # 'domain' derective must be saved when resolv.conf file was edited
        result = self.saveExistedDomainSection()
        result = result + self.genDNSServerSection(DNSServers)
        result = result + self.genDNSSearchDomainSection(DNSSearchDomains)
        return True, result


    # 'domain' derective must be saved when resolv.conf file was edited
    def saveExistedDomainSection(self) -> str:
        res = ''
        # create resolv.conf file if its doesn't exits
        if not os.path.exists(MGMBaseConstants.NG_RESOLV_CONF_FNAME):
            f = open(MGMBaseConstants.NG_RESOLV_CONF_FNAME, 'w')
            f.close()
            return res

        with open(MGMBaseConstants.NG_RESOLV_CONF_FNAME, 'r') as my_file:
            content = my_file.readlines()
        for elem in content:
            if 'domain ' in elem:
                # remove '\n' form string
                res = res + str(elem).rstrip()
        return res


    def genDNSServerSection(self, DNSServers: tp.Optional[tp.List[str]]) -> str:
        res = ''
        if DNSServers:
            for nameserver in DNSServers:
                res = res + """
nameserver """ + str(nameserver)
        return res


    def genDNSSearchDomainSection(self, DNSSearchDomains: tp.Optional[tp.List[tp.Any]]) -> str:
        res = ''
        if DNSSearchDomains:
            res = "\nsearch "
            for search in DNSSearchDomains:
                res = res + str(search) + ' '
        return res
