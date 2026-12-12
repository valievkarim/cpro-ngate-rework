import sys
import argparse
from constants import Constant
from constants import Colours
from constants import LogLevelColour
from constants import Months
from constants import LogLevelTNT
import os.path
import time
from year_month_date_time_parse import year_date_time_parse


# No year is set in ng-auth-backend log
# Calculate it form file
def auth_backend_file_creation_date():
    try:
        timedate = time.ctime(os.path.getctime(Constant.NG_AUTH_BACKEND_LOG_FILE))
        year = timedate.split(' ')[4]
        return year

    except Exception:
        return ''


#/var/log/ngate/nginx/error.log
def read_nginx_log_file():
    log_record_list = []

    try:
        with open(Constant.NG_NGINX_LOG_ERROR_FILE, 'r') as log_file:
            log_file_content = log_file.readlines()
    except IOError:
        return log_record_list

    for log_line in log_file_content:
        log_record_data = {}
        log_record_payload = ''

        try:
            log_record_date = log_line.split()[0].replace('/', '-')
        except IndexError:
            log_record_date = ''

        try:
            log_record_time = log_line.split()[1]
        except IndexError:
            log_record_time = ''

        # by default [notice], [warn]...
        try:
            # Take first letter, capitalize it, try to get value by key from dict which contains full labels
            log_record_level_label = log_line.split()[2].replace('[', '').replace(']', '').upper()[0]
            log_record_level = LogLevelTNT.LogLabels[log_record_level_label]
        except Exception:
            log_record_level = ''
        try:
            for log_record in log_line.split()[4:]:
                log_record_payload += ' ' + log_record
        except IndexError:
            log_record_payload = ''

        log_record_data["Date"] = log_record_date
        log_record_data["Time"] = log_record_time
        log_record_data["Component"] = 'nginx'
        log_record_data["PID"] = 'None'
        log_record_data["Level"] = log_record_level
        log_record_data["Username"] = 'nginx'
        log_record_data["Data"] = log_record_payload

        log_record_list.append(log_record_data)

    return log_record_list


#/var/log/ngate/ng-authd/ng-auth-backend.log
def read_auth_backend_log_file():
    log_record_list = []

    try:
        with open(Constant.NG_AUTH_BACKEND_LOG_FILE, 'r') as log_file:
            log_file_content = log_file.readlines()
    except IOError:
        return log_record_list

    for log_line in log_file_content:
        log_record_data = {}
        log_record_payload = ''

        try:
            log_record_date = log_line.split()[0]
        except IndexError:
            log_record_date = ''

        (year_month_data, time_timezone) = year_date_time_parse(log_record_date)

        try:
            log_record_component = log_line.split()[2]
        except IndexError:
            log_record_component = ''

        try:
            log_record_pid = log_line.split()[3]
        except IndexError:
            log_record_pid = ''

        try:
            log_record_level = log_line.split()[4]
        except IndexError:
            log_record_level = ''
        try:
            log_record_user_name = log_line.split()[5]
        except IndexError:
            log_record_user_name = ''
        try:
            for log_record in log_line.split()[7:]:
                log_record_payload += ' ' + log_record
        except Exception:
            log_record_payload = ''

        log_record_data["Date"] = year_month_data
        log_record_data["Time"] = time_timezone
        log_record_data["Component"] = log_record_component
        log_record_data["PID"] = log_record_pid
        log_record_data["Level"] = log_record_level
        log_record_data["Username"] = log_record_user_name
        log_record_data["Data"] = log_record_payload

        log_record_list.append(log_record_data)

    return log_record_list


#/var/log/tarantool/ng_tnt.log
def read_tarantool_log_file():
    log_record_list = []

    with open(Constant.NG_TARANTOOL_LOG_FILE, 'r') as log_file:
        log_file_content = log_file.readlines()

    for log_line in log_file_content:
        log_record_data = {}
        log_record_payload = ''
        log_record_level_label = ''

        try:
            log_record_date = log_line.split()[0]
        except IndexError:
            log_record_date = ''

        try:
            log_record_time = log_line.split()[1]
        except IndexError:
            log_record_time = ''

        try:
            log_record_pid = log_line.split()[2].replace('[', '').replace(']', '')
        except IndexError:
            log_record_pid = ''

        try:
            # > is before log letter such as V, E...
            log_record_level_pos = log_line.find(">")
            # go back for 1 step and get a letter
            log_record_level = log_line[log_record_level_pos-1]
            for log_label in LogLevelTNT.LogLabels.keys():
                if log_label in log_record_level:
                    log_record_level_label = LogLevelTNT.LogLabels[log_label]

        except IndexError:
            log_record_level_label = ''

        try:
            for log_record in log_line.split()[3:]:
                log_record_payload += ' ' + log_record
        except IndexError:
            log_record_payload = ''

        log_record_data["Date"] = log_record_date
        log_record_data["Time"] = log_record_time
        log_record_data["Component"] = 'tarantool'
        log_record_data["PID"] = log_record_pid
        log_record_data["Level"] = log_record_level_label
        log_record_data["Username"] = 'root'
        log_record_data["Data"] = log_record_payload

        log_record_list.append(log_record_data)

    return log_record_list


def search_for_results(nginx_log_record, authbackend_log_record, tarantool_log_record, keywords, level, logdate_start, logdate_end, logtime_start, logtime_end):

    combine_log_records = combine_nginx_authbackend_tarantool_logs(nginx_log_record, authbackend_log_record, tarantool_log_record)

    log_matches_keywords_list = search_for_keywords(combine_log_records, keywords)

    log_matches_loglevel_list = search_for_loglevel(log_matches_keywords_list, level)

    log_matches_logdate_list = search_for_logdate(log_matches_loglevel_list, logdate_start, logdate_end)

    log_matches_logtime_list = search_for_logtime(log_matches_logdate_list, logtime_start, logtime_end)

    return log_matches_logtime_list


def combine_nginx_authbackend_tarantool_logs(nginx_log_record, authbackend_log_record, tarantool_log_record):
    result = []

    result.extend(nginx_log_record)
    result.extend(authbackend_log_record)
    result.extend(tarantool_log_record)

    return result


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


def search_for_logdate(log_loglevel_list, logdate_start, logdate_end):
    log_matches_date = []
    if logdate_start is None or logdate_start == '':
        logdate_start = "2000-01-01"
    if logdate_end is None or logdate_end == '':
        logdate_end = "3100-01-01"

    for log_record in log_loglevel_list:
        if (log_record["Date"] >= logdate_start) and (log_record["Date"] <= logdate_end):
            log_matches_date.append(log_record)

    if len(log_matches_date) > 0:
        return log_matches_date
    else:
        return log_loglevel_list


def search_for_logtime(search_for_logdate, logtime_start, logtime_end):
    log_matches_time = []
    if logtime_start is None or logtime_start == '':
        logtime_start = "00:00:00"
    if logtime_end is None or logtime_end == '':
        logtime_end = "23:59:59"

    for log_record in search_for_logdate:
        if (log_record["Time"].rsplit('.', 1)[0] >= logtime_start) and (log_record["Time"].rsplit('.', 1)[0] <= logtime_end):
            log_matches_time.append(log_record)

    if len(log_matches_time) > 0:
        return log_matches_time
    else:
        return search_for_logdate


def main():
    parser = argparse.ArgumentParser(description="NGate log viewer. "
                                                 "For printing all data enter only the first key, -web or -ssh.")

    parser.add_argument("-k", "--keyword", action="store", type=str)
    parser.add_argument("-l", "--level", action="store", type=str)
    parser.add_argument("-ds", "--date-start", action="store", type=str)
    parser.add_argument("-de", "--date-end", action="store", type=str)
    parser.add_argument("-ts", "--time-start", action="store", type=str)
    parser.add_argument("-te", "--time-end", action="store", type=str)

    args = parser.parse_args(sys.argv[1:])

    nginx_log_record = read_nginx_log_file()
    authbackend_log_record = read_auth_backend_log_file()
    tarantool_log_record = read_tarantool_log_file()

    result_log_list = search_for_results(nginx_log_record, authbackend_log_record, tarantool_log_record, args.keyword, args.level, args.date_start, args.date_end, args.time_start, args.time_end)
    # Sort result list, where logs from all the components are presented, by date and time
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
        elif log_record["Level"] == LogLevelColour.CRITICAL:
            colour = Colours.CRITICAL
        elif log_record["Level"] == LogLevelColour.VERBOSE:
            colour = Colours.VERBOSE
        elif log_record["Level"] == LogLevelColour.DEBUG:
            colour = Colours.DEBUG
        elif log_record["Level"] == LogLevelColour.NOTICE:
            colour = Colours.NOTICE
        else:
            colour = Colours.CYANBOLD

        print(colour + log_record['Date'], log_record['Time'], log_record["Component"], log_record["PID"], log_record['Level'], log_record["Username"], log_record['Data'])


if __name__ == '__main__':

    main()
    # Regular color returned
    print(Colours.WHITE)
