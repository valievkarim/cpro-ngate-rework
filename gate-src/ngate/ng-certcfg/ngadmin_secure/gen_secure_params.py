import locale
from certcfg.constants import CertCfgConstants as Constants
from ngate_common import run_process


class GenNGAdminSecureParams:

    def genSecureParams(self):
        # Delete secure params before adding them
        self.delSecureParams()

        secure_params = '\n\n' \
                        'CSRF_COOKIE_SECURE = True\n' \
                        'SESSION_COOKIE_SECURE = True\n' \
                        'LANGUAGE_COOKIE_SECURE = True\n' \
                        'SECURE_HSTS_SECONDS = 315360000\n\n'

        with open(Constants.NG_ADMIN_SETTINGS_PY, 'a', encoding=locale.getpreferredencoding()) as settingsFile:
            settingsFile.write(secure_params)

    def delSecureParams(self):
        secureParamsList = ['CSRF_COOKIE_SECURE', 'SESSION_COOKIE_SECURE',
                            'LANGUAGE_COOKIE_SECURE', 'SECURE_HSTS_SECONDS']
        with open(Constants.NG_ADMIN_SETTINGS_PY, 'r', encoding=locale.getpreferredencoding()) as settingsFile:
            settingsList = list(settingsFile)

        for idx, elem in enumerate(settingsList):
            for secure_param in secureParamsList:
                if secure_param in elem:
                    settingsList[idx] = ''

        with open(Constants.NG_ADMIN_SETTINGS_PY, 'w', encoding=locale.getpreferredencoding()) as settingsFile:
            settingsFile.writelines(settingsList)


class ServicesRestart:

    def restartNginx(self):
        args = ["systemctl", "restart", "ng-nginx"]
        ret_code, proc_data = run_process(args)
        if ret_code:
            return (False, proc_data)
        return (True, "Success")

    def restartUwsgi(self):
        args = ["systemctl", "restart", "uwsgi"]
        ret_code, proc_data = run_process(args)
        if ret_code:
            return (False, proc_data)
        return (True, "Success")
