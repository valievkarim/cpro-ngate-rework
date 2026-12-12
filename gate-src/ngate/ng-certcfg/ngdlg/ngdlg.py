import os
import os.path
import socket
import sys
import subprocess
import typing as tp
import argparse
import locale

import dialog  # type: ignore
from dialog import Dialog  # type: ignore

from certcfg.constants import CertCfgConstants as Constants
from .ngaction import AdminCertBindAct, AdminCertUnbindAct, AdminCertGenReqAct, \
    AdminCertExportCertAct, AdminCertDeleteContainerAct, AdminCertShowAct
from .ngaction import CACertImportIntermediateAct, CACertShowRootAct, CACertShowIntermediateAct
from .ngaction import CACertImportRootAct, CACertDeleteAct, MCServerCertGenReqAct, MCServerCertGenerateAct, \
    MCServerCertImportAct, MCServerCertDeleteAct, MCServerCertShowAct
from .ngaction import EmptyAction, ngAction
from .ngaction import MCRootCertAndContDeleteAct, MCRootCertShowAct
from .ngaction import MCRootCertGenerateAct, MCRootCertImportAct, MCRootCertExportAct, MCRootCertDeleteAct
from .ngaction import MCServerCredCheckAct, MCServiceCredCheckAct
from .ngaction import MCServiceCertBindAct
from .ngaction import MCServiceCertDeleteContainerAct
from .ngaction import MCServiceCertExportAct, MCServiceCertUnbindAct, MCServiceCertImportAct, \
    MCServiceCertGenerateAct, MCServiceCertGenReqAct, MCServiceCertShowAct
from .ngaction import NodeServerCertGenReqAct, NodeServerSignReqAndExportCertAct, NodeServerCertImportAct, \
    NodeServerCertDeleteAct, NodeServerCertShowAct
from .ngaction import NodeServerCredCheckAct
from .ngaction import ExtGammaStatusAct, ExtGammaImportAct, ExtGammaGenerateAct
from .ngaction import CheckServiceKeys, CreateServiceKeys, ExportServiceKeys, ImportServiceKeys, DeleteServiceKeys, \
    checkPSKStorageKey, CreateRefreshPSKStorageKey
from .ngaction import AdminCertExportToUSBDrive, checkServiceKeysOK, getGammaAmount
from .ngaction import APICertGenReqAct, APICertGenerateAct, APICertImportAct, APICertExportAct, APICertAndContDeleteAct, \
    APICertShowAct, APICertExportToUSBDrive, APICertBindAct, APICertUnbindAct
from ngate_common import run_process, ng_log, is_mc, is_node, CertConfigManager


class ngDialog:

    def __init__(self):
        self.title = 'Dialog title'
        self.bg_title = Constants.TXT_BACKGROUND_TITLE
        self.d = Dialog(dialog='dialog')

    def setTitle(self, title: str) -> None:
        self.title = title

    def setBackgroundTitle(self, title: str) -> None:
        self.bg_title = title

    def cleanQuit(self) -> None:
        os.system('clear')
        sys.exit(0)

    def onOk(self, tag) -> None:
        raise NotImplementedError

    def onCancel(self) -> None:
        pass

    def show(self) -> None:
        raise NotImplementedError


class MenuDialog(ngDialog):

    def __init__(self, *args, **kwargs) -> None:
        super().__init__()
        self.menuItems: tp.List[tp.Any] = []

    def refresh(self, *args, **kwargs) -> None:
        """
        used to refresh menu items if they are prone to change
        :return: Nonetype
        """
        self.__init__(*args, **kwargs)  # type: ignore

    def addMenuItem(self, item: tp.Tuple[str, str]) -> None:
        self.menuItems.append(item)

    def show(self) -> None:
        self.d.set_background_title(self.bg_title)

        while True:
            code, tag = self.d.menu(self.title, choices=self.menuItems)
            if code == Dialog.OK:
                self.onOk(tag)
            elif code in (Dialog.CANCEL, Dialog.ESC):
                self.onCancel()
                return


class FormDialog(ngDialog):

    def __init__(self):
        super().__init__()
        self.formItems = []
        self.isOk = False
        self.values = []

    def addFormItem(self, item: tp.Tuple[str, int, int, str, int, int, int, int]) -> None:
        self.formItems.append(item)

    def show(self) -> None:
        code, values = self.d.form(self.title, self.formItems, width=70)
        if code == Dialog.OK:
            self.isOk = True
            self.onOk(values)
        elif code in (Dialog.CANCEL, Dialog.ESC):
            self.isOk = False
            self.onCancel()
            return

    def onOk(self, values: tp.List) -> None:
        self.values = values


class ServerCertRequestForm(FormDialog):

    def __init__(self) -> None:
        super().__init__()
        self.setTitle(Constants.TXT_HOST_CERT_REQUEST_FORM_TITLE)
        # title, row_1, column_1, field, row_1, column_20, field_length, input_length
        self.addFormItem((         'DNS names', 1, 1, self.getHostname(), 1, 20, 60, 60))
        self.addFormItem((      'Organisation', 2, 1, '',                 2, 20, 40, 40))
        self.addFormItem(( 'Organisation Unit', 3, 1, '',                 3, 20, 40, 40))
        self.addFormItem((           'Country', 4, 1, 'RU',               4, 20,  2,  2))

    @staticmethod
    def getHostname() -> str:
        return socket.getfqdn()


class ClientCertRequestForm(FormDialog):

    def __init__(self) -> None:
        super().__init__()
        self.setTitle(Constants.TXT_CLIENT_CERT_REQUEST_FORM_TITLE)
        # title, row_1, column_1, field, row_1, column_20, field_length, input_length
        self.addFormItem((      'Common Name', 1, 1, '',   1, 20, 40, 40))
        self.addFormItem((     'Organisation', 2, 1, '',   2, 20, 40, 40))
        self.addFormItem(('Organisation Unit', 3, 1, '',   3, 20, 40, 40))
        self.addFormItem((          'Country', 4, 1, 'RU', 4, 20, 2,  2))


class CACertRequestForm(FormDialog):

    def __init__(self) -> None:
        super().__init__()
        self.setTitle(Constants.TXT_CA_CERT_REQUEST_FORM_TITLE)
        # title, row_1, column_1, field, row_1, column_20, field_length, input_length
        self.addFormItem((             'Name', 1, 1, 'nGate Management Console',       1, 20, 40, 40))
        self.addFormItem((     'Organisation', 2, 1, '',                               2, 20, 40, 40))
        self.addFormItem(('Organisation Unit', 3, 1, 'nGate MC Certificate Authority', 3, 20, 40, 40))
        self.addFormItem((          'Country', 4, 1, 'RU',                             4, 20, 2,  2))


class NodeServerCertMenu(MenuDialog):

    def __init__(self, isInternal: bool) -> None:
        super().__init__()
        self.setTitle('Select Node certificate action')

        if is_node():
            self.addMenuItem(('1', 'Generate request'))

        if is_mc() and isInternal:
            self.addMenuItem(('2', 'Sign request and Export certificate'))

        if is_node():
            self.addMenuItem(('3', 'Import certificate'))
            self.addMenuItem(('4', 'Delete certificate&container'))
            self.addMenuItem(('5', 'Check credentials'))
            self.addMenuItem(('6', 'Show certificate'))


    @staticmethod
    def add_args(arg_parser: argparse.ArgumentParser) -> None:
        subparsers = arg_parser.add_subparsers()

        hostname = ServerCertRequestForm.getHostname()
        if not hostname:
            hostname = 'ngate'

        generate_parser = subparsers.add_parser('generate', help='')
        generate_parser.add_argument('-cn', '--name', default=hostname, help='DNS Names')
        generate_parser.add_argument('-o', '--organization', default='')
        generate_parser.add_argument('-ou', '--organization-unit', default='')
        generate_parser.add_argument('-c', '--country-name', default='RU')
        generate_parser.add_argument("-f", "--file", help="", required=True)
        generate_parser.set_defaults(func=lambda args: NodeServerCertGenReqAct.process(args.file,
                                                                                       args.name, args.organization,
                                                                                       args.organization_unit,
                                                                                       args.country_name))

        delete_parser = subparsers.add_parser('delete', help='')
        delete_parser.set_defaults(func=lambda args: NodeServerCertDeleteAct.process())

        sign_export_parser = subparsers.add_parser('sign-and-export', help='Sign request and Export certificate')
        sign_export_parser.add_argument("--req", help="Request path", required=True)
        sign_export_parser.add_argument("--cert", help="Path for signed certificate", required=True)
        sign_export_parser.set_defaults(func=lambda args: NodeServerSignReqAndExportCertAct.process(args.req, args.cert))

        export_parser = subparsers.add_parser('import', help='')
        export_parser.add_argument("-f", "--file", help="", required=True)
        export_parser.set_defaults(func=lambda args: NodeServerCertImportAct.process(args.file))

        check_parser = subparsers.add_parser('check', help='')
        check_parser.set_defaults(func=lambda args: NodeServerCredCheckAct.process())


    def onOk(self, tag: str) -> None:
        action: ngAction = EmptyAction()
        if tag == '1':
            submenu = ServerCertRequestForm()
            submenu.show()
            if submenu.isOk:
                action = NodeServerCertGenReqAct(submenu.values)
        elif tag == '2':
            action = NodeServerSignReqAndExportCertAct()
        elif tag == '3':
            action = NodeServerCertImportAct()
        elif tag == '4':
            action = NodeServerCertDeleteAct()
        elif tag == '5':
            action = NodeServerCredCheckAct()
        elif tag == '6':
            action = NodeServerCertShowAct()
        else:
            raise NotImplementedError

        try:
            action.do()
        except dialog.error as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "NodeServerCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "NodeServerCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)


class CACertMenu(MenuDialog):

    def __init__(self) -> None:
        super().__init__()
        self.setTitle('Select external CA certificate action')
        self.addMenuItem(('1', 'Import Root CA certificate'))
        self.addMenuItem(('2', 'Import Intermediate CA certificate'))
        self.addMenuItem(('3', 'Delete certificates'))
        self.addMenuItem(('4', 'Show Root CA certificate'))
        self.addMenuItem(('5', 'Show Intermediate CA certificates'))

    def onOk(self, tag: str) -> None:
        if tag == '1':
            action: ngAction = CACertImportRootAct()
        elif tag == '2':
            action = CACertImportIntermediateAct()
        elif tag == '3':
            action = CACertDeleteAct()
        elif tag == '4':
            action = CACertShowRootAct()
        elif tag == '5':
            action = CACertShowIntermediateAct()
        else:
            raise NotImplementedError
        try:
            action.do()
        except dialog.error as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "CACertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "CACertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)


class MCRootCertMenu(MenuDialog):

    def __init__(self) -> None:
        super().__init__()
        self.setTitle('Select MC Root certificate actions')
        if is_mc():
            self.addMenuItem(('1', 'Generate'))
        if is_node():
            self.addMenuItem(('2', 'Import certificate'))

        if is_mc():
            self.addMenuItem(('3', 'Export certificate'))

        if not is_mc():
            self.addMenuItem(('4', 'Delete certificate'))
        else:
            self.addMenuItem(('5', 'Delete certificate & container'))

        self.addMenuItem(('6', 'Show certificate'))


    @staticmethod
    def add_args(arg_parser: argparse.ArgumentParser) -> None:
        subparsers = arg_parser.add_subparsers()

        generate_parser = subparsers.add_parser('generate', help='')
        generate_parser.add_argument('-cn', '--name', default='nGate Management Console')
        generate_parser.add_argument('-o', '--organization', default='')
        generate_parser.add_argument('-ou', '--organization-unit', default='nGate MC Certificate Authority')
        generate_parser.add_argument('-c', '--country-name', default='RU')
        generate_parser.set_defaults(func=lambda args: MCRootCertGenerateAct.process(args.name, args.organization,
                                                                                     args.organization_unit,
                                                                                     args.country_name))

        delete_parser = subparsers.add_parser('delete', help='')
        delete_parser.set_defaults(func=lambda args: MCRootCertDeleteAct.process())

        delete_with_cont_parser = subparsers.add_parser('delete-with-container', help='')
        delete_with_cont_parser.set_defaults(func=lambda args: MCRootCertAndContDeleteAct.process())

        export_parser = subparsers.add_parser('export', help='')
        export_parser.add_argument("-f", "--file", help="", required=True)
        export_parser.set_defaults(func=lambda args: MCRootCertExportAct.process(args.file))

        import_parser = subparsers.add_parser('import', help='')
        import_parser.add_argument("-f", "--file", help="", required=True)
        import_parser.set_defaults(func=lambda args: MCRootCertImportAct.process(args.file))


    def onOk(self, tag: str) -> None:
        action: ngAction = EmptyAction()
        if tag == '1':
            code = self.d.yesno('Previous internal MC Root certificate and key container (if present) will be deleted.'
                                ' Connection to all nodes will be lost. Do you want to continue?', width=0, height=0)
            if code == Dialog.OK:
                submenu = CACertRequestForm()
                submenu.show()
                if submenu.isOk:
                    action = MCRootCertGenerateAct(submenu.values)
        elif tag == '2':
            action = MCRootCertImportAct()
        elif tag == '3':
            action = MCRootCertExportAct()
        elif tag == '4':
            action = MCRootCertDeleteAct()
        elif tag == '5':
            action = MCRootCertAndContDeleteAct()
        elif tag == '6':
            action = MCRootCertShowAct()
        else:
            raise NotImplementedError

#        action.do()
        try:
            action.do()
        except dialog.error as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "MCRootCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "MCRootCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)


class MCServerCertMenu(MenuDialog):

    def __init__(self, isInternal: bool) -> None:
        super().__init__()
        self.setTitle('Select MC Server certificate action')
        if not isInternal:
            self.addMenuItem(('1', 'Generate request'))
        else:
            self.addMenuItem(('2', 'Generate key and certificate'))

        if not isInternal:
            self.addMenuItem(('3', 'Import certificate'))

        self.addMenuItem(('4', 'Delete certificate&container'))

        if is_mc():
            self.addMenuItem(('5', 'Check credentials'))
            self.addMenuItem(('6', 'Show certificate'))

    def onOk(self, tag: str) -> None:
        action: ngAction = EmptyAction()
        if tag == '1':
            submenu = ServerCertRequestForm()
            submenu.show()
            if submenu.isOk:
                action = MCServerCertGenReqAct(submenu.values)
            else:
                action = EmptyAction()
        elif tag == '2':
            rootSN = CertConfigManager.get_config().mcRootCertSN  # type: ignore
            if rootSN is None or rootSN == '':
                self.d.msgbox('Generate ROOT MC certificate first.', width=0, height=0)
            else:
                submenu = ServerCertRequestForm()
                submenu.show()
                if submenu.isOk:
                    action = MCServerCertGenerateAct(submenu.values)
        elif tag == '3':
            action = MCServerCertImportAct()
        elif tag == '4':
            action = MCServerCertDeleteAct()
        elif tag == '5':
            action = MCServerCredCheckAct()
        elif tag == '6':
            action = MCServerCertShowAct()
        else:
            raise NotImplementedError

        try:
            action.do()
        except dialog.error as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "MCServerCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "MCServerCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)


class MCServiceCertMenu(MenuDialog):

    def __init__(self, isInternal: bool) -> None:
        super().__init__()
        self.setTitle('Select MC Service certificate action')

        if not is_mc() and not is_node():
            raise Exception("Cannot determine if distribution is Node or MC.")

        if is_mc():
            if not isInternal:
                self.addMenuItem(('1', 'Generate request'))
            else:
                self.addMenuItem(('2', 'Generate key and certificate'))

            if not isInternal:
                self.addMenuItem(('3', 'Import certificate'))

        if is_mc():
            self.addMenuItem(('4', 'Export certificate'))

        if is_node():
            self.addMenuItem(('5', 'Create certificate bindings'))
            self.addMenuItem(('6', 'Delete certificate bindings'))

        if is_mc():
            self.addMenuItem(('7', 'Delete certificate&container'))

        if is_mc():
            self.addMenuItem(('8', 'Check credentials'))
            self.addMenuItem(('9', 'Show certificate'))


    @staticmethod
    def add_args(arg_parser: argparse.ArgumentParser) -> None:
        subparsers = arg_parser.add_subparsers()

        generate_parser = subparsers.add_parser('generate_key_and_cert', help='')
        generate_parser.add_argument('-cn', '--name', default='ngate', help='Common Name')
        generate_parser.add_argument('-o', '--organization', default='')
        generate_parser.add_argument('-ou', '--organization-unit', default='')
        generate_parser.add_argument('-c', '--country-name', default='RU')
        generate_parser.set_defaults(func=lambda args: MCServiceCertGenerateAct.process(args.name, args.organization,
                                                                                        args.organization_unit,
                                                                                        args.country_name))

        generate_req_parser = subparsers.add_parser('generate_request', help='')
        generate_req_parser.add_argument('-cn', '--name', default='ngate', help='Common Name')
        generate_req_parser.add_argument('-o', '--organization', default='')
        generate_req_parser.add_argument('-ou', '--organization-unit', default='')
        generate_req_parser.add_argument('-c', '--country-name', default='RU')
        generate_req_parser.add_argument("-f", "--file", help="path for request file", required=True)
        generate_req_parser.set_defaults(func=lambda args: MCServiceCertGenReqAct.process(args.file,
                                                                                          args.name, args.organization,
                                                                                          args.organization_unit,
                                                                                          args.country_name))

        delete_parser = subparsers.add_parser('delete', help='')
        delete_parser.set_defaults(func=lambda args: MCServiceCertDeleteContainerAct.process())

        export_parser = subparsers.add_parser('export', help='')
        export_parser.add_argument("-f", "--file", help="", required=True)
        export_parser.set_defaults(func=lambda args: MCServiceCertExportAct.process(args.file))

        import_parser = subparsers.add_parser('import', help='')
        import_parser.add_argument("-f", "--file", help="", required=True)
        import_parser.set_defaults(func=lambda args: MCServiceCertImportAct.process(args.file))

        bind_parser = subparsers.add_parser('bind', help='')
        bind_parser.add_argument("-f", "--file", help="MC Service certificate", required=True)
        bind_parser.set_defaults(func=lambda args: MCServiceCertBindAct.process(args.file))

        unbind_parser = subparsers.add_parser('unbind', help='')
        unbind_parser.set_defaults(func=lambda args: MCServiceCertUnbindAct.process())

        check_parser = subparsers.add_parser('check', help='')
        check_parser.set_defaults(func=lambda args: MCServiceCredCheckAct.process())


    def onOk(self, tag: str) -> None:
        if tag == '1':
            submenu = ClientCertRequestForm()
            submenu.show()
            if submenu.isOk:
                action: ngAction = MCServiceCertGenReqAct(submenu.values)
        elif tag == '2':
            submenu = ClientCertRequestForm()
            submenu.show()
            if submenu.isOk:
                action = MCServiceCertGenerateAct(submenu.values)
        elif tag == '3':
            action = MCServiceCertImportAct()
        elif tag == '4':
            action = MCServiceCertExportAct()
        elif tag == '5':
            action = MCServiceCertBindAct()
        elif tag == '6':
            action = MCServiceCertUnbindAct()
        elif tag == '7':
            action = MCServiceCertDeleteContainerAct()
        elif tag == '8':
            action = MCServiceCredCheckAct()
        elif tag == '9':
            action = MCServiceCertShowAct()
        else:
            raise NotImplementedError

        try:
            action.do()
        except dialog.error as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "MCServiceCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "MCServiceCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)


class APIServiceCertMenu(MenuDialog):
    def __init__(self, isInternal: bool):
        super().__init__()
        self.setTitle('Select API service certificate action')

        if is_mc():
            # Not used yet
            # self.addMenuItem(('1', 'Generate request'))
            # self.addMenuItem(('3', 'Import certificate'))
            if isInternal:
                self.addMenuItem(('2', 'Generate key and certificate'))
                self.addMenuItem(('4', 'Export certificate for bindings'))
                self.addMenuItem(('5', 'Delete certificate & container'))
                self.addMenuItem(('6', 'Show certificate'))
                self.addMenuItem(('7', 'Export to USB'))
        if is_node():
            self.addMenuItem(('8', 'Bind API Service certificate'))
            self.addMenuItem(('9', 'Unbind API Service certificate'))

    def onOk(self, tag: str) -> None:
        action: ngAction = EmptyAction()
        if tag == '1':
            submenu = ClientCertRequestForm()
            submenu.show()
            if submenu.isOk:
                action = APICertGenReqAct(submenu.values)
        elif tag == '2':
            submenu = ClientCertRequestForm()
            submenu.show()
            if submenu.isOk:
                action = APICertGenerateAct(submenu.values)
        elif tag == '3':
            action = APICertImportAct()
        elif tag == '4':
            action = APICertExportAct()
        elif tag == '5':
            action = APICertAndContDeleteAct()
        elif tag == '6':
            action = APICertShowAct()
        elif tag == '7':
            action = APICertExportToUSBDrive()
        elif tag == '8':
            action = APICertBindAct()
        elif tag == '9':
            action = APICertUnbindAct()
        else:
            raise NotImplementedError

        try:
            action.do()
        except dialog.error as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "APIServiceCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "APIServiceCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)


class AdminCertMenu(MenuDialog):
    def __init__(self, isInternal) -> None:
        super().__init__()
        self.setTitle('Select Administrator certificate action')

        if isInternal:
            self.addMenuItem(('1', 'Generate key and certificate'))
            self.addMenuItem(('2', 'Export certificate for bindings'))
#            self.addMenuItem(('3', 'Export container'))

        self.addMenuItem(('3', 'Activate superadmin portal'))
        self.addMenuItem(('4', 'Disable superadmin portal'))

        self.addMenuItem(('5', 'Activate admin portal'))
        self.addMenuItem(('6', 'Disable admin portal'))

        if isInternal and is_mc():
            self.addMenuItem(('7', 'Delete certificate & container'))
            self.addMenuItem(('8', 'Show certificate'))
            self.addMenuItem(('9', 'Export Administrator key to USB'))

    def onOk(self, tag: str) -> None:
        action: ngAction = EmptyAction()
        if tag == '1':
            submenu = ClientCertRequestForm()
            submenu.show()
            if submenu.isOk:
                action = AdminCertGenReqAct(submenu.values)
        elif tag == '2':
            action = AdminCertExportCertAct()
#        elif tag == '3':
#            action = AdminCertExportContAct()
        elif tag == '3':
            action = AdminCertBindAct(superadmin=True)
        elif tag == '4':
            action = AdminCertUnbindAct(superadmin=True)
        elif tag == '5':
            action = AdminCertBindAct(superadmin=False)
        elif tag == '6':
            action = AdminCertUnbindAct(superadmin=False)
        elif tag == '7':
            action = AdminCertDeleteContainerAct()
        elif tag == '8':
            action = AdminCertShowAct()
        elif tag == '9':
            action = AdminCertExportToUSBDrive()
        else:
            raise NotImplementedError

        try:
            action.do()
        except dialog.error as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "AdminCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "AdminCertMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)

class ExtGammaMenu(MenuDialog):
    def __init__(self) -> None:
        super().__init__()
        self.setTitle('Select action for external gamma operation')
        self.addMenuItem(('1', 'Status'))
        self.addMenuItem(('2', 'Import'))
        self.addMenuItem(('3', 'Generate'))


    @staticmethod
    def add_args(arg_parser: argparse.ArgumentParser) -> None:
        subparsers = arg_parser.add_subparsers()
        import_parser = subparsers.add_parser('import', help='import external gamma')
        import_parser.add_argument("-f", "--file", help="File with external gamma", required=True)
        import_parser.set_defaults(func=lambda args: ExtGammaImportAct.process(args.file))

        status_parser = subparsers.add_parser('status', help='')
        status_parser.set_defaults(func=lambda args: ExtGammaStatusAct.process())


    def onOk(self, tag: str) -> None:
        action: tp.Optional[ngAction] = None
        submenu: tp.Optional[MenuDialog] = None
        if tag == '1':
            action = ExtGammaStatusAct()
        elif tag == '2':
            action = ExtGammaImportAct()
        elif tag == '3':
            submenu = GammaGenerateMenu()
        else:
            raise NotImplementedError

        try:
            if action is not None:
                action.do()
            elif submenu is not None:
                submenu.show()
            else:
                raise NotImplementedError
        except dialog.error as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "ExtGammaMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "ExtGammaMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)


class GammaGenerateMenu(MenuDialog):
    def __init__(self) -> None:
        super().__init__()
        self.setTitle('For how many keys would you like to generate gamma?')
        self.addMenuItem(('1', '2'))
        self.addMenuItem(('2', '4'))
        self.addMenuItem(('3', '6'))
        self.addMenuItem(('4', '8'))

    def onOk(self, tag: str) -> None:
        keys = int(tag) * 2
        action = ExtGammaGenerateAct(keys)

        try:
            action.do()
        except dialog.error as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "GammaGenerateMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, "GammaGenerateMenu action " + tag, "failed: " + repr(e))
            self.d.msgbox('Action failed: ' + str(e), width=0, height=0)

class ExternalCAMenu(MenuDialog):

    def __init__(self) -> None:
        super().__init__()

        self.setTitle(Constants.TXT_EXT_CA_MENU_TITLE)
        self.addMenuItem(('0', 'External Gamma'))
        self.addMenuItem(('1', 'CA certificate'))
        if is_mc():
            self.addMenuItem(('2', 'MC Server Certificate'))
        self.addMenuItem(('3', 'MC Service Certificate'))
        if is_node():
            self.addMenuItem(('4', 'Node Management Server Certificate'))
        if is_mc():
            self.addMenuItem(('5', 'Administrator certificate'))
        if is_node():
            self.addMenuItem(('6', 'API service certificate'))

        if CertConfigManager.get_config().caMode is not None and \
                CertConfigManager.get_config().caMode != Constants.EXTERNAL_CA_MODE:
            self.d.msgbox(Constants.CA_TYPE_WARNING, width=60, height=14)


    def onOk(self, tag: str) -> None:
        if tag == '0':
            submenu: MenuDialog = ExtGammaMenu()
        elif tag == '1':
            submenu = CACertMenu()
        elif tag == '2':
            submenu = MCServerCertMenu(isInternal=False)
        elif tag == '3':
            submenu = self
            try:
                submenu = MCServiceCertMenu(isInternal=False)
            except Exception as e:
                ng_log.logErr(Constants.PKI_SUPERUSER, "ExternalCAMenu action " + tag, "failed: " + repr(e))
                self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        elif tag == '4':
            submenu = NodeServerCertMenu(isInternal=False)
        elif tag == '5':
            submenu = AdminCertMenu(isInternal=False)
        elif tag == '6':
            submenu = APIServiceCertMenu(isInternal=False)
        else:
            raise NotImplementedError

        submenu.show()


class InternalMCMenu(MenuDialog):

    def __init__(self) -> None:
        super().__init__()
        self.setTitle(Constants.TXT_INT_MC_MENU_TITLE)
        self.addMenuItem(('0', 'External Gamma'))
        self.addMenuItem(('1', 'MC Root Certificate'))
        if is_mc():
            self.addMenuItem(('2', 'MC Server Certificate'))
        self.addMenuItem(('3', 'MC Service Certificate'))
        self.addMenuItem(('4', 'Node Management Server Certificate'))
        if is_mc():
            self.addMenuItem(('5', 'Administrator certificate'))
        self.addMenuItem(('6', 'API service certificate'))

        if CertConfigManager.get_config().caMode is not None and \
                CertConfigManager.get_config().caMode != Constants.INTERNAL_CA_MODE:
            self.d.msgbox(Constants.CA_TYPE_WARNING, width=60, height=14)


    @staticmethod
    def add_args(arg_parser: argparse.ArgumentParser) -> None:
        subparsers = arg_parser.add_subparsers()

        root_parser = subparsers.add_parser('root', help='Root certificate')
        MCRootCertMenu.add_args(root_parser)

        service_parser = subparsers.add_parser('service', help='MC Service certificate')
        MCServiceCertMenu.add_args(service_parser)

        node_server_parser = subparsers.add_parser('node', help='Node Management Server certificate')
        NodeServerCertMenu.add_args(node_server_parser)

    def onOk(self, tag: str) -> None:
        if tag == '0':
            submenu: MenuDialog = ExtGammaMenu()
        elif tag == '1':
            submenu = MCRootCertMenu()
        elif tag == '2':
            submenu = MCServerCertMenu(isInternal=True)
        elif tag == '3':
            submenu = self
            try:
                submenu = MCServiceCertMenu(isInternal=True)
            except Exception as e:
                ng_log.logErr(Constants.PKI_SUPERUSER, "InternalMCMenu action " + tag, "failed: " + repr(e))
                self.d.msgbox('Action failed: ' + str(e), width=0, height=0)
        elif tag == '4':
            submenu = NodeServerCertMenu(isInternal=True)
        elif tag == '5':
            submenu = AdminCertMenu(isInternal=True)
        elif tag == '6':
            submenu = APIServiceCertMenu(isInternal=True)
        else:
            raise NotImplementedError

        submenu.show()


class ServiceKeysMenu(MenuDialog):

    def __init__(self, showErrors=True) -> None:
        super().__init__()
        gamma_keys = getGammaAmount()
        sk_list = Constants.PKI_SERVICE_KEYS_USERS.copy()
        sk_list.pop(Constants.PKI_PSK_STORAGE_CONTAINER_NO_PREFIX, None)
        sk_amount = len(sk_list)
        self.setTitle(Constants.TXT_SERVICE_KEYS_MENU_TITLE)
        self.showErrors = showErrors
        self.addMenuItem(('1', 'Check status'))
        if is_mc():
            if gamma_keys >= sk_amount:
                self.addMenuItem(('2', 'Generate'))
            elif self.showErrors:
                self.d.msgbox(f'You don\'t have enough gamma to generate service keys. You need enough gamma for {sk_amount} '
                              'keys.', width=60, height=14)
            if checkServiceKeysOK(check_psk_storage_key=False):
                self.addMenuItem(('3', 'Export to flash'))
            if checkPSKStorageKey():
                self.addMenuItem(('4', 'Swap PSK storage key'))
            else:
                self.addMenuItem(('4', 'Generate PSK storage key'))
        self.addMenuItem(('5', 'Import from flash'))
        self.addMenuItem(('6', 'Delete keys'))


    @staticmethod
    def add_args(arg_parser: argparse.ArgumentParser) -> None:
        subparsers = arg_parser.add_subparsers()

        create_parser = subparsers.add_parser("create", help="")
        create_parser.set_defaults(func=lambda args: CreateServiceKeys.process())

        delete_parser = subparsers.add_parser("delete", help="")
        delete_parser.set_defaults(func=lambda args: DeleteServiceKeys.process())

        check_parser = subparsers.add_parser('check', help='')
        check_parser.set_defaults(func=lambda args: CheckServiceKeys.process())

        # Not implemented yet
        # export_parser = subparsers.add_parser("export", help="")
        # import_parser = subparsers.add_parser("import", help="")


    def onOk(self, tag: str) -> None:
        if tag == '1':
            action: ngAction = CheckServiceKeys()
        elif tag == '2':
            action = CreateServiceKeys()
        elif tag == '3':
            action = ExportServiceKeys()
        elif tag == '4':
            action = CreateRefreshPSKStorageKey()
        elif tag == '5':
            action = ImportServiceKeys()
        elif tag == '6':
            action = DeleteServiceKeys()
        else:
            raise NotImplementedError
        action.do()
        self.refresh(False)


class MainMenu(MenuDialog):

    def __init__(self, args_gammaonly: bool) -> None:
        super().__init__()
        self.args_gammaonly = args_gammaonly
        self.setTitle(Constants.TXT_MAIN_MENU_TITLE)
        if args_gammaonly:
            self.addMenuItem(('1', 'External Gamma'))
        else:
            self.addMenuItem(('1', 'Work with external CA'))
            self.addMenuItem(('2', 'Work with internal MC service'))
            self.addMenuItem(('3', 'Service keys management'))
            self.addMenuItem(('4', 'External gamma management'))
        try:
            p = subprocess.Popen(Constants.CSP_LICENSE_COMMAND, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            pOut, pErr = p.communicate()
            retcode = p.wait()

            if retcode != 0:
                pResult = "CSP license warning: "

                if pOut:
                    pResult += pOut.decode('utf-8')

                if pErr:
                    pResult += pErr.decode('utf-8')

        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error while CSP license check on ng-certcfg start',
                          repr(e))

    def __del__(self) -> None:
        try:
            args = ['/opt/ngate/sbin/ng-cred-expiry', '--infra', '--service', '--all', '--json', '--zero-exit']
            (retcode, proc_data) = run_process(args)

            if os.path.exists(Constants.NG_CERT_EXPIRATION_DATA_DIR):
                if not os.path.isdir(Constants.NG_CERT_EXPIRATION_DATA_DIR):
                    os.unlink(Constants.NG_CERT_EXPIRATION_DATA_DIR)

            if not os.path.exists(Constants.NG_CERT_EXPIRATION_DATA_DIR):
                os.mkdir(Constants.NG_CERT_EXPIRATION_DATA_DIR)

            with open(Constants.NG_CERT_EXPIRATION_DATA_DIR + Constants.NG_CERT_EXPIRATION_DATA_FILE, 'w', encoding=locale.getpreferredencoding()) as f:
                f.write(proc_data)
        except Exception as e:
            ng_log.logErr(Constants.PKI_SUPERUSER, 'Error while attempting update certicates expiration dates on ng-certcfg exit',
                          repr(e))



    @staticmethod
    def add_args(arg_parser: argparse.ArgumentParser) -> None:
        arg_parser.add_argument("--no-syslog", action="store_true", default=False, help="Use stderr for logs")

        subparsers = arg_parser.add_subparsers()

        gui_parser = subparsers.add_parser("gui", help="")
        gui_parser.add_argument("-g", "--gammaonly", action="store_true", default=False,
                                help="Only external gamma generation is available while in this mode.")
        gui_parser.set_defaults(func=MainMenu.process)

        internal_CA_parser = subparsers.add_parser("internal-CA", help="")
        gamma_parser = subparsers.add_parser("gamma", help="")
        service_keys_parser = subparsers.add_parser("service-keys", help="")

        InternalMCMenu.add_args(internal_CA_parser)
        ExtGammaMenu.add_args(gamma_parser)
        ServiceKeysMenu.add_args(service_keys_parser)


    @staticmethod
    def process(args) -> None:
        mm = MainMenu(args.gammaonly)
        mm.show()
        ng_log.logInfo(Constants.PKI_SUPERUSER, "ng-certcfg finished", "")
        os.system('clear')
        sys.exit(0)


    def onOk(self, tag: str) -> None:
        if self.args_gammaonly:
            if tag == '1':
                submenu: MenuDialog = ExtGammaMenu()
            else:
                raise NotImplementedError
        else:
            if tag == '1':
                submenu = ExternalCAMenu()
            elif tag == '2':
                submenu = InternalMCMenu()
            elif tag == '3':
                submenu = ServiceKeysMenu()
            elif tag == '4':
                submenu = ExtGammaMenu()
            else:
                raise NotImplementedError

        submenu.show()

    def onCancel(self) -> None:
        print('Cancel pressed')
