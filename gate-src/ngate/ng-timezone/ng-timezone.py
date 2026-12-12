#!/usr/bin/python3

import os
import os.path
import sys

from dialog import Dialog

from constants import Constants
from ngtzdata import get_available_regions
from processrunner import ProcessRunner
from services import ServicesRestart, isGate


def clearquit():
    os.system('clear')
    sys.exit(0)


def get_current_timezone():
    try:
        with open(Constants.TIMEZONE_FILE, 'r') as f:
            current_timezone = f.readline()
    except Exception:
        current_timezone = 'Timezone is not set \n'

    return current_timezone


def activate_new_timezone(d, tag_region, tag_city):

    if tag_city is None:
        applying_timezone = tag_region
    else:
        applying_timezone = tag_region + '/' + tag_city

    try:
        # Remove existing link
        if os.path.exists(Constants.LOCALTIME_LINK):
            os.unlink(Constants.LOCALTIME_LINK)
        # Create new link
        os.symlink(Constants.USER_ZONEINFO_PATH + applying_timezone, Constants.LOCALTIME_LINK)

        if not os.path.exists(Constants.TIMEZONE_FILE):
            open(Constants.TIMEZONE_FILE, 'w').close()

        with open(Constants.TIMEZONE_FILE, 'w') as f:
            f.write(applying_timezone + '\n')

        if not isGate():
            (st, proc_data) = ServicesRestart().restartUwsgi()
            if not st:
                raise ValueError(proc_data)

        d.msgbox('Timezone: ' + applying_timezone + ' is set')

    except Exception as e:
        d.msgbox('Error:' + str(e))

    clearquit()


def menu_choice_country(d, tag, region_choice):
    if tag not in region_choice.keys():
        d.msgbox("Unknown region selected")
        clearquit()
    else:
        current_timezone = get_current_timezone()
        country_list = region_choice[tag]
        countries = zip(sorted(country_list), ('' for _ in range(0, len(country_list))))

        code, tag_country = d.menu('Current timezone is: ' + current_timezone + Constants.TXT_CITY_MENU_TITLE,
                                   choices=countries,
                                   title="Choose a city")

        return code, tag_country, country_list


def menu_section():
    d = Dialog(dialog='dialog')
    d.set_background_title(Constants.TXT_BACKGROUND_TITLE)
    return d


def main_menu(d, region_choices):
    current_timezone = get_current_timezone()
    regions = zip(sorted(region_choices.keys()), ('' for _ in range(0, len(region_choices.keys()))))
    code, tag = d.menu('Current timezone is: ' + current_timezone + Constants.TXT_MAIN_MENU_TITLE,
                       choices=regions,
                       title="Choose a region")
    if code == d.CANCEL:
        clearquit()
    return code, tag


if __name__ == '__main__':

    if os.getuid() != 0:
        print(Constants.TXT_ERR_ROOT_REQUIRED)
        sys.exit(1)

    d = menu_section()

    try:
        region_choices = get_available_regions()
    except ValueError as e:
        d.msgbox(str(e))
        clearquit()

    while True:
        (code, tag) = main_menu(d, region_choices)
        if code == d.OK:
            if region_choices[tag] == []:
                activate_new_timezone(d, tag, tag_city=None)
            else:
                (menu_country, tag_city, country_list) = menu_choice_country(d, tag, region_choices)
                if menu_country == d.OK:
                    activate_new_timezone(d, tag, tag_city)
        else:
            clearquit()
