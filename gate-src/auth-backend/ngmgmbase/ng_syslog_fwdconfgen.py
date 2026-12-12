import typing as tp

from ngate_common import SyslogServerProtocol
from ngmgmbase.mgmbase_constants import MGMBaseConstants


class SyslogServerFWDConfigGenerator:
    def genSyslogForwardingConfig(self, forwardSyslogLogs: bool, SyslogServers: tp.List[tp.Dict[str, tp.Any]]) -> tp.Tuple[bool, str]:
        # If Log Forwarding is enabled, but no syslog servers are assigned, then - error
        if forwardSyslogLogs and (SyslogServers is None or SyslogServers == []):
            raise ValueError("Syslog Forwarding is enabled, but no Syslog Servers are assigned")
        # If Log Forwarding is disabled, but syslog server are assigned, then - do nothing
        elif not forwardSyslogLogs:
            return True, ''

        # Generate
        result = self.genSyslogForwardingForEachServer(SyslogServers)

        return True, result


    def genSyslogForwardingForEachServer(self, SyslogServers: tp.List[tp.Dict[str, tp.Any]]) -> str:
        result = """
$template NGSyslogExportFormat,"<%PRI%>%timestamp:::date-rfc3339% %HOSTNAME% %syslogtag%%msg:::sp-if-no-1st-sp%%msg:::drop-last-lf%\\n"

"""
        rule_number = 0
        if SyslogServers:
            for syslog_server in SyslogServers:
                rule_number = rule_number + 1
                syslog_server_name = syslog_server["Name"]
                syslog_server_addr = syslog_server["Address"]
                syslog_server_port = syslog_server["Port"]
                syslog_server_prot = syslog_server["Protocol"]

                if syslog_server_prot == SyslogServerProtocol.UDP:
                    syslog_server_prot_label = "@"
                elif syslog_server_prot == SyslogServerProtocol.TCP:
                    syslog_server_prot_label = "@@"
                else:
                    raise ValueError("Unexpected protocol for Syslog Server, must be UDP or TCP, but got: " + str(syslog_server_prot))
                # Starts numbers from 0 (01, 02...)
                rule_number_str_2 = str(rule_number).zfill(2)

                result += """
# server name is """ + syslog_server_name + """
# start forwarding rule """ + rule_number_str_2 + """
$ActionQueueType LinkedList
$ActionQueueMaxDiskSpace 1g # 1 Gb
$ActionQueueFileName """ + 'syslogfwd_' + rule_number_str_2 + """
$ActionResumeRetryCount -1
$ActionQueueSaveOnShutdown on
""" + MGMBaseConstants.NG_RSYSLOG_FACILITIES + """ """ + syslog_server_prot_label + syslog_server_addr + ":" + str(syslog_server_port) + ';NGSyslogExportFormat' + """
# end forwarding rule """ + rule_number_str_2 + """
"""
        return result
