#!/usr/bin/python3

import sys
import argparse
from nghealthch.cnf_receiver_server import HealthCheckDaemon
from nghealthch.constants import Constants

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("command", choices=["start", "stop", "restart", "status", "flat"], type=str)
    parser.add_argument("--no-syslog", dest="noSyslog", action="store_true")

    args = parser.parse_args()
    daemon = HealthCheckDaemon(Constants.HEALTH_CHECK_HTTP_PID_FNAME, args.noSyslog)

    if 'start' == args.command:
        daemon.start()
    elif 'stop' == args.command:
        daemon.stop()
    elif 'restart' == args.command:
        daemon.restart()
    elif 'status' == args.command:
        daemon.is_running()
    elif 'flat' == args.command:
        HealthCheckDaemon('', args.noSyslog).run()
    else:
        print("Unknown command")
        print("usage: %s start|stop|restart|status|flat" % args.command)
        sys.exit(2)
    sys.exit(0)

