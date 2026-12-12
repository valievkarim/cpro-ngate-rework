#!/usr/bin/python3

import sys

from ngsessionkiller.ng_sessionkillerdemon import SessionKillerDemon
from ngate_common import Constants

if __name__ == "__main__":
    args = sys.argv
    nosyslog = False
    if len(sys.argv) == 3:
        if args[-1] == "--no-syslog":
            args = args[:-1]
            nosyslog = True

    daemon = SessionKillerDemon(Constants.SESS_KILL_PID_FNAME, Constants.CONFIG_CURRENT_CNF_FNAME, nosyslog)
    if len(args) == 2:
        if 'start' == args[1]:
            daemon.start()
        elif 'stop' == args[1]:
            daemon.stop()
        elif 'restart' == args[1]:
            daemon.restart()
        elif 'status' == args[1]:
            daemon.is_running()
        elif 'flat' == args[1]:
            SessionKillerDemon('', Constants.CONFIG_CURRENT_CNF_FNAME, nosyslog).run()
        else:
            print("Unknown command")
            sys.exit(2)
        sys.exit(0)
    else:
        print(f"usage: {sys.argv[0]} start|stop|restart|status|flat")
        sys.exit(2)
