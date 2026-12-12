#!/usr/bin/python3

import argparse
import requests
import json
import os
import sys
import typing as tp
from requests import exceptions

# sys.path.append('/opt/auth-backend')

from ngsessionkiller.sessionkiller_constants import SessionKillerConstants

#  you have merely adopted overengineering – I was born in it, molded by it
MESSAGES_LIST = sorted([
    (exceptions.ProxyError, 'Proxy error'),
    (exceptions.SSLError, 'SSL error'),
    (exceptions.ConnectTimeout, 'ConnectionTimeout'),
    (exceptions.ReadTimeout, 'Reply timeout'),
    (exceptions.TooManyRedirects, 'Too many redirects'),
    # (exceptions.InvalidProxyURL, 'Invalid proxy URL'), # @TODO: Uncomment it with requests (>=2.25)
    (exceptions.ChunkedEncodingError, 'Invalid chunk recieved'),
    (exceptions.StreamConsumedError, 'Response content already consumed'),
    (exceptions.RetryError, 'Retry failed'),
    (exceptions.UnrewindableBodyError, 'Cannot rewind body'),
    (exceptions.InvalidSchema, 'Internal error'),
    (exceptions.MissingSchema, 'Internal error'),
    (exceptions.URLRequired, 'Internal error'),
    (exceptions.InvalidURL, 'Internal error'),
    (exceptions.InvalidHeader, 'Internal error'),
    (exceptions.Timeout, 'Timeout'),
    (exceptions.ConnectionError, 'Connection error'),
    (exceptions.RequestException, 'Unexpected error')
    # sorting by inheritance depth from highest to lowest
], key=lambda x: len(x[0].mro()), reverse=True)


def parse_request_exception(e: exceptions.RequestException) -> tp.Tuple[tp.Any, str]:
    """
    parse RequestException into a tuple of two error messages: for client and for log output
    also no, it doesn't seem like there is a pretty way to extract the full error message formatted in a human readable fashion.
    """

    for exceptionType, exceptionMessage in MESSAGES_LIST:
        if isinstance(e, exceptionType):
            return exceptionMessage, repr(e)

    #  sanity check
    raise NotImplementedError('Received unexpected exception type; the exception was ' + repr(e))


def make_search_filter(cmd_args) -> tp.Dict[str, str]:
    filter_args = {}
    if cmd_args.portal is not None:
        filter_args['Host'] = cmd_args.portal
    if cmd_args.login is not None:
        filter_args['Login'] = cmd_args.login
    if cmd_args.username is not None:
        filter_args['Username'] = cmd_args.username
    if cmd_args.serial is not None:
        filter_args['CertSerial'] = cmd_args.serial
    if cmd_args.sess_id is not None:
        filter_args['SessID'] = cmd_args.sess_id
    if cmd_args.ip_addr is not None:
        filter_args['ClientIP'] = cmd_args.ip_addr
    return filter_args


def make_request(url, payload) -> tp.Dict[str, tp.Any]:
    try:
        r = requests.post(url, files=payload)
    except exceptions.RequestException as e:
        display_msg, log_msg = parse_request_exception(e)
        print("Error while search sessions", display_msg, ":", log_msg)
        raise

    if not r.ok:
        print('Error while interacting')
        raise RuntimeError("ERROR: Interaction error")

    parsed_reply = {}  # type: tp.Dict[str, tp.Any]
    try:
        parsed_reply = json.loads(r.text)
    except ValueError as e:
        print('Error while parsing server reply: ', str(e))
        raise RuntimeError("ERROR: Could not parse server reply")

    if "Error" in parsed_reply and parsed_reply["Error"]:
        print('Error on server: ' + parsed_reply['Error'])
        raise RuntimeError("ERROR: Operation failed on the server")

    return parsed_reply


def session_killer_url(path: str) -> str:
    return f'http://{SessionKillerConstants.SESS_KILL_LISTEN_ADDR}:{SessionKillerConstants.SESS_KILL_LISTEN_PORT}' \
           f'{SessionKillerConstants.SESSION_KILLER_PREFIX}{path}'


def search_sessions(filter_obj) -> tp.List[tp.Dict[str, str]]:
    filters = json.dumps(filter_obj)
    url = session_killer_url(SessionKillerConstants.SESSION_SEARCH_PATH)

    files = {'file': ('search.json', filters)}
    parsed_reply = make_request(url, files)

    found_sessions = []  # type: tp.List[tp.Dict[str, str]]
    for sess in parsed_reply['Sessions']:
        found_sessions.append({
            key: sess[key]
            for key in ('Login', 'Host', 'SessID', 'ClientIP')
        })

    return found_sessions


def show_sessions(found_sessions, no_header) -> None:
    if not no_header:
        print('Login', 'Portal\t', 'Client IP', 'Session ID', sep='\t')
    for sess in found_sessions:
        print(sess['Login'], sess['Host'], sess['ClientIP'] or '<no IP>',  sess['SessID'], sep='\t')


def kill_sessions(found_sessions) -> tp.Dict[str, tp.Any]:
    sess_id_to_kill = []
    for sess in found_sessions:
        sess_id_to_kill.append(sess['SessID'])

    kill_list = {
        'SessID': sess_id_to_kill
    }

    kill_list_json = json.dumps(kill_list)
    files = {'file': ('kill.json', kill_list_json)}
    url = session_killer_url(SessionKillerConstants.SESSION_KILL_ID_PATH)

    parsed_reply = make_request(url, files)
    return parsed_reply


def show_kill_results(kill_results) -> None:
    if "KilledNum" in kill_results:
        print('Killed: ', str(kill_results["KilledNum"] or 0), sep='\t')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument("-p", "--portal", help="Portal name to search.", dest="portal")
    parser.add_argument("-l", "--login", help="Login to search.", dest="login")
    parser.add_argument("-u", "--username", help="Full username to search.", dest="username")
    parser.add_argument("-s", "--serial", help="Cert serial to search.", dest="serial")
    parser.add_argument("-i", "--id", help="Session ID to search.", dest="sess_id")
    parser.add_argument("-a", "--ip-addr", help="Client IP address to search.", dest="ip_addr")
    parser.add_argument("-k", "--kill", action="store_true", default=False,
                        help="Perform actual kill.")
    parser.add_argument("-e", "--empty-filter", action="store_true", default=False,
                        help="I know what I am doing, and I want to kill all sessions on the host, "
                             "without search criteria.")
    parser.add_argument("-q", "--no-list", action="store_true", default=False,
                        help="Do not show list of found sessions.")
    parser.add_argument("-n", "--no-header", action="store_true", default=False,
                        help="Do not show header for list of found sessions.")
    parser.add_argument("-j", "--json", action="store_true", default=False,
                        help="Show results as JSON.")
    parser.add_argument("-z", "--zero-exit", action="store_true", default=False,
                        help="Always exit with zero return code.")

    args = parser.parse_args(sys.argv[1:])

    ret_code = 5

    try:
        if os.getuid() != 0:
            print('Sorry, root privileges required.')
            raise SystemExit(7)

        search_filter = make_search_filter(args)

        if not search_filter and not args.empty_filter:
            print('Specify at least one search filter or run with --empty-filter option.')
            raise SystemExit(7)

        sessions = search_sessions(search_filter)
        if not args.no_list:
            show_sessions(sessions, args.no_header)

        if args.kill:
            kill_results = kill_sessions(sessions)
            if args.json:
                print(json.dumps(kill_results, indent=2, sort_keys=True))
            else:
                show_kill_results(kill_results)

        ret_code = 0

    except Exception as e:
        print('Error: ' + str(e))
        ret_code = 7

    if args.zero_exit:
        ret_code = 0

    raise SystemExit(ret_code)
