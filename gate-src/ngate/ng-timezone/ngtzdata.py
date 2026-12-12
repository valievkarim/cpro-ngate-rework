from constants import Constants
from processrunner import ProcessRunner


def make_regions_list(data):
    region_result_dict = {}

    regions_list = data.split('\n')
    for region in regions_list:
        if region != '':
            splitted_region = region.split('/')
            if region.count('/') > 1:
                region_result_dict.setdefault(splitted_region[0], []).append(splitted_region[1] + '/' + splitted_region[2])
            elif region.count('/') == 1:
                region_result_dict.setdefault(splitted_region[0], []).append(splitted_region[1])
            else:
                # UTC
                region_result_dict[splitted_region[0]] = []

    return region_result_dict


def get_available_regions():
    (ret_code, pRes) = ProcessRunner.runProcess(Constants.GET_NODE_TIMEZONES)
    if ret_code:
        raise ValueError(pRes)
    region_dict = make_regions_list(pRes)

    return region_dict
