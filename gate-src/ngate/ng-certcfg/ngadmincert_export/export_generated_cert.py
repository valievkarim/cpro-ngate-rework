from certcfg.constants import CertCfgConstants as Constants
from ngate_common import run_process, ng_log
import json
import os
import datetime


class USBDevice:

    def parseExistingUSBUSBDevices(self):
        devices_list = USBDevicesCommands()
        (status, existing_usb) = devices_list.getAllDevices()
        try:
            existing_usb_dict = json.loads(existing_usb)
            existing_usb_list = existing_usb_dict['blockdevices']
        except Exception as exc:
            raise Exception("USB devices info is corrupted.") from exc

        return existing_usb_list

    def findUSBFlashDevice(self):
        usb_dev_name_list = []
        try:
            existing_usb_list = self.parseExistingUSBUSBDevices()
        except Exception as exc:
            raise Exception("Cannot gather USB device info") from exc
        for usb_device in existing_usb_list:
            try:
                usb_devices_children = usb_device['children']
                for usb_child in usb_devices_children:
                    flash_name = ""
                    flash_size = ""
                    flash_label = ""
                    # fstype must be vfat
                    if Constants.USB_DEVICE_MARKED_FIELDS[0] in usb_child and \
                            usb_child[Constants.USB_DEVICE_MARKED_FIELDS[0]] == Constants.USB_DEVICE_FS_TYPE:
                        if usb_child['name'] is not None:
                            flash_name = usb_child['name']
                        if usb_child['size'] is not None:
                            flash_size = usb_child['size']
                            # Skip a system partition or boot partitions
                            if "K" in flash_size or usb_child["mountpoint"] and usb_child["mountpoint"].startswith("/boot"):
                                continue
                        if usb_child['label'] is not None:
                            flash_label = usb_child['label']

                        usb_dev_name_list.append((flash_name, flash_size + ' ' + flash_label))
            except KeyError:
                continue

        return usb_dev_name_list

    def mountUSBFlashDrive(self):

        usb_dev_name = self.findUSBFlashDevice()
        mount_device = USBDevicesCommands()
        status = False
        proc_data = ""

        if usb_dev_name != "":
            try:
                status, proc_data = mount_device.mountUSBDevice(usb_dev_name)
            except Exception as exc:
                raise Exception(f"USB device {mount_device} has not been mounted: {proc_data}.") from exc

        return status


class USBDevicesCommands:

    def getAllDevices(self):
        # -O full data output
        # -J json output
        args = ["lsblk", "-O", "-J"]
        ret_code, proc_data = run_process(args)
        if ret_code:
            return False, proc_data
        return True, proc_data

    def mountUSBDevice(self, usb_dev_name):
        args = ["mount", "/dev/" + usb_dev_name, Constants.USB_DEVICE_MOUNT_PATH, "-o", "umask=000"]
        ret_code, proc_data = run_process(args)
        if ret_code:
            return False, proc_data
        return True, "Success"

    def unmountUSBDevice(self):
        args = ["umount", Constants.USB_DEVICE_MOUNT_PATH]
        ret_code, proc_data = run_process(args)
        if ret_code:
            return False, proc_data
        return True, "Success"

    def getUSBDeviceFreeSpace(self):
        args = ['df', '-k', Constants.USB_DEVICE_MOUNT_PATH]
        ret_code, proc_data = run_process(args)
        if ret_code:
            return 0  # if we couldn't get free space in device, might as well display some sort of warning

        # since we specify a single path, there's two lines: table header and the device information
        output_lines = proc_data.strip().split('\n')
        try:
            return int(output_lines[1].split()[output_lines[0].split().index(Constants.AVAILABLE_SPACE_HEADER_STRING)])
        except Exception:
            return 0  # again, if df return format is somehow different from expected, something's not right

    # /mnt/
    def isFlashMountDir(self):
        if os.path.isdir(Constants.USB_DEVICE_MOUNT_PATH):
            return True, "Success"
        args = ["mkdir", Constants.USB_DEVICE_MOUNT_PATH]
        ret_code, proc_data = run_process(args)
        if ret_code:
            return False, proc_data
        return True, "Success"

    def exportCont(self, passwd, cont_name_owner_dict, add_date_postfix):
        if add_date_postfix:
            todayData = datetime.datetime.today()
            postfix = '_' + str(todayData.year).zfill(4) + str(todayData.month).zfill(2) \
                      + str(todayData.day).zfill(2) + '_' + str(todayData.hour).zfill(2) \
                      + str(todayData.minute).zfill(2) + str(todayData.second).zfill(2)
        else:
            postfix = ''

        for cont, user in cont_name_owner_dict.items():
            machine = Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(cont)
            flash = Constants.PKI_SERVICE_KEY_FLASH_COPY_WRAPPER.format(cont)
            ng_log.logInfo(user, f'Copy {machine} to {flash}', '...')
            args = ["sudo", "-u", user, f"/opt/cprocsp/bin/{Constants.ARCH_NAME}/csptest", "-keycopy", "-contsrc", machine,
                    "-contdest", flash + postfix, "-typesrc", "80", "-typedest", "80", "-pindest", str(passwd), "-silent"]
            ret_code, proc_data = run_process(args)
            if ret_code:
                ng_log.logInfo(user, 'Copying failed!', proc_data)
                return False, proc_data
        return True, "Success"

    def importCont(self, pinsrc, cont_name_owner_dict):
        for cont, user in cont_name_owner_dict.items():
            machine = Constants.PKI_SERVICE_KEY_CONTAINER_WRAPPER.format(cont)
            flash = Constants.PKI_SERVICE_KEY_FLASH_COPY_WRAPPER.format(cont)
            ng_log.logInfo(user, f'Copy {machine} to {flash}', '...')
            args = ["sudo", "-u", user, f"/opt/cprocsp/bin/{Constants.ARCH_NAME}/csptest", "-keycopy", "-contsrc", flash,
                    "-contdest", machine, "-typesrc", "80", "-typedest", "80", "-pinsrc", str(pinsrc), "-pindest", "", "-silent"]
            ret_code, proc_data = run_process(args)
            if ret_code:
                ng_log.logInfo(user, 'Copying failed!', proc_data)
                return False, proc_data
        return True, "Success"
