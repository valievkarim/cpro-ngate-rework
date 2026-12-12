import subprocess

class ProcessRunner:

    @staticmethod
    def runProcess(args, env=None):
        try:
            p = subprocess.Popen(args=args, close_fds=True, env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            proc_out, proc_err = [x.decode("utf-8") for x in p.communicate()]
            retcode = p.wait()
            proc_data = ''
            if proc_out:
                proc_data += proc_out
            if proc_err:
                proc_data += proc_err

            return (retcode, proc_data)
        except OSError as e:
            return (e.errno, str(e))
        except Exception as e:
            return (3, str(e))
