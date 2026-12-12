#!/usr/bin/python3

import sys

from ngconfigdemon.cnf_receiver_server import ConfigDaemon

if __name__ == "__main__":
    daemon = ConfigDaemon(ConfigDaemon.PID_FILE)
    if len(sys.argv) == 2:
        if 'start' == sys.argv[1]:
            daemon.start()
        elif 'stop' == sys.argv[1]:
            daemon.stop()
        elif 'restart' == sys.argv[1]:
            daemon.restart()
        elif 'status' == sys.argv[1]:
            daemon.is_running()
        elif 'flat' == sys.argv[1]:
            ConfigDaemon('').run()
        else:
            print("Unknown command")
            sys.exit(2)
        sys.exit(0)
    else:
        print(f"usage: {sys.argv[0]} start|stop|restart|status|flat")
        sys.exit(2)
