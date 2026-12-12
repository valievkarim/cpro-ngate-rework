import sys
import argparse
from constants import Constant
from constants import Colours
from constants import LogLevelColour
from year_month_date_time_parse import year_date_time_parse


def validate_agrs(mode):
    log_mode = str(mode).lower()
    if log_mode != Constant.WEB and log_mode != Constant.SSH:
        raise Exception("Unexpected log mode: " + str(mode))

    return log_mode


def read_log_file(mode):
    log_record_list = []
    try:
        log_mode = validate_agrs(mode)
    except Exception as e:
        return False, log_record_list, str(e)

    if log_mode == Constant.WEB:
        with open(Constant.NG_ADMIN_LOG_FILE, 'r') as log_file:
            log_file_content = log_file.readlines()
    else:
        with open(Constant.NG_AUTH_LOG_FILE, 'r') as log_file:
            log_file_content = log_file.readlines()

    for log_line in log_file_content:
        log_record_data = {}
        log_record_payload = ''

        try:
            log_record_date = log_line.split()[0]
        except IndexError:
            log_record_date = ''

        (year_month_data, time_timezone) = year_date_time_parse(log_record_date)

        try:
            log_record_level = log_line.split()[2]
        except IndexError:
            log_record_level = ''
        try:
            log_record_user_name = log_line.split()[5]
        except IndexError:
            log_record_user_name = ''
        try:
            log_record_action= log_line.split()[7]
        except IndexError:
            log_record_action = ''
        try:
            for log_record in log_line.split()[7:]:
                log_record_payload += ' ' + log_record
        except Exception:
            log_record_payload = ''

        log_record_data["Date"] = year_month_data
        log_record_data["Time"] = time_timezone
        log_record_data["Level"] = log_record_level
        log_record_data["Username"] = log_record_user_name
        log_record_data["Action"] = log_record_action
        log_record_data["Data"] = log_record_payload

        log_record_list.append(log_record_data)

    return True, log_record_list, None


def search_for_results(log_record_list, keywords, level, action, month, day):

    log_matches_keywords_list = search_for_keywords(log_record_list, keywords)

    log_matches_loglevel_list = search_for_loglevel(log_matches_keywords_list, level)

    log_matches_action_list = search_for_action(log_matches_loglevel_list, action)

    log_matches_month_list = search_for_month(log_matches_action_list, month)

    log_matches_day_list = search_for_day(log_matches_month_list, day)

    return log_matches_day_list


def search_for_keywords(log_record_list, keywords):
    log_matches_keywords = []
    if keywords is not None and keywords != '':
        for log_record in log_record_list:
            if keywords.lower() in log_record['Data'].lower():
                log_matches_keywords.append(log_record)

        return log_matches_keywords

    return log_record_list


def search_for_loglevel(log_keywords_list, loglevel):
    log_matches_loglevel = []
    if loglevel is not None and loglevel != '':
        for log_record in log_keywords_list:
            if loglevel.lower() in log_record["Level"].lower():
                log_matches_loglevel.append(log_record)

        return log_matches_loglevel

    return log_keywords_list


def search_for_action(log_loglevel_list, logaction):
    log_matches_action = []
    if logaction is not None and logaction != '':
        for log_record in log_loglevel_list:
            if logaction.lower() in log_record["Action"].lower():
                log_matches_action.append(log_record)

        return log_matches_action

    return log_loglevel_list


def search_for_month(log_action_list, logmonth):
    log_matches_month = []
    if logmonth is not None and logmonth != '':
        for log_record in log_action_list:
            if logmonth.lower() == log_record["Month"].lower():
                log_matches_month.append(log_record)

        return log_matches_month

    return log_action_list


def search_for_day(log_month_list, logday):
    log_matches_day = []
    if logday is not None and logday != '':
        for log_record in log_month_list:
            if logday.lower() == log_record["Day"].lower():
                log_matches_day.append(log_record)

        return log_matches_day

    return log_month_list


def main():
    parser = argparse.ArgumentParser(description="NGate log viewer. "
                                                 "For printing all data enter only the first key, -web or -ssh.")

    parser.add_argument("-m", "--mode", action="store", type=str)
    parser.add_argument("-k", "--keyword", action="store", type=str)
    parser.add_argument("-l", "--level", action="store", type=str)
    parser.add_argument("-a", "--action", action="store", type=str)
    parser.add_argument("-mm", "--month", action="store", type=str)
    parser.add_argument("-dd", "--day", action="store", type=str)

    args = parser.parse_args(sys.argv[1:])

    (status, log_record_list, error_txt) = read_log_file(args.mode)

    if not status:
        print("Incorrect parameter, only 'web' and 'ssh' are allowed for the option -m." '\n' + error_txt)
    else:
        result_log_list = search_for_results(log_record_list, args.keyword, args.level, args.action, args.month, args.day)

        time_sorted_result_log_list = sorted(result_log_list, key=lambda log_field: "%s %s" % (log_field['Date'],
                                                                                               log_field['Time']))
        for log_record in time_sorted_result_log_list:
            if log_record["Level"] == LogLevelColour.INFO:
                colour = Colours.OKBLUE
            elif log_record["Level"] == LogLevelColour.SUCCESS:
                colour = Colours.OKGREEN
            elif log_record["Level"] == LogLevelColour.WARNING:
                colour = Colours.WARNING
            elif log_record["Level"] == LogLevelColour.ERROR:
                colour = Colours.ERROR
            else:
                colour = Colours.CYANBOLD

            print(colour + log_record['Date'], log_record['Time'], log_record['Level'], log_record['Username'], log_record['Action'], log_record['Data'])


if __name__ == '__main__':

    main()
    # Regular color returned
    print(Colours.WHITE)
