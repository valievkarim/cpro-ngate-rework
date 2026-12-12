import json
import typing as tp

from ngate_common import ng_log, Constants
from ngate_common import run_process


class NGInfoLogDownloader:

    def getMCNodeNgInfo(self) -> tp.Tuple[bool, str]:
        try:
            args = [Constants.NG_INFO_EXEC_FNAME, "--json"]
            retcode, proc_data = run_process(args)
            if retcode:
                return False, proc_data
            start = "{"
            end = "}"
            clear_proc_data = proc_data[proc_data.find(start) + len(start):proc_data.rfind(end)]
            arch_name = json.loads(start + clear_proc_data + end)
            arch_name_full = arch_name["Result"]

            return True, arch_name_full

        except Exception as e:
            msg = 'Failed to get MC health check information'
            ng_log.logErr(Constants.PKI_SUPERUSER, msg, str(e))
            return False, msg + ': %s' % str(e)
