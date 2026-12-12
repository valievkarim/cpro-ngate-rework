import typing as tp

from ngmgmbase.mgmbase_constants import MGMBaseConstants


class NTPServerConfigGenerator:
    def genNTPServerConfig(self, configDict) -> tp.Tuple[bool, tp.Optional[str]]:
        NTPServers = configDict.get('NTPServers')

        if NTPServers is None:
            return False, None

        with open(MGMBaseConstants.NTP_CNF_FNAME, 'r') as NTPCnfFile:
            confLines = NTPCnfFile.read().strip().split('\n')
            fallbackLine = ''
            for line in confLines:
                if line.startswith('FallbackNTP='):
                    fallbackLine = line
                    break

        result = """
[Time]
NTP="""
        for addr in NTPServers:
            result += addr + ' '
        result += """
""" + fallbackLine + """
"""
        return True, result
