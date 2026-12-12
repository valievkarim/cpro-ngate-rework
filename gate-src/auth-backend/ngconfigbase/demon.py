'''
***
Modified generic daemon class
***
Author:         http://www.jejik.com/articles/2007/02/
                        a_simple_unix_linux_daemon_in_python/www.boxedice.com
License:        http://creativecommons.org/licenses/by-sa/3.0/
Changes:        23rd Jan 2009 (David Mytton <david@boxedice.com>)
                - Replaced hard coded '/dev/null in __init__ with os.devnull
                - Added OS check to conditionally remove code that doesn't
                  work on OS X
                - Added output to console on completion
                - Tidied up formatting
                11th Mar 2009 (David Mytton <david@boxedice.com>)
                - Fixed problem with daemon exiting on Python 2.4
                  (before SystemExit was part of the Exception base)
                13th Aug 2010 (David Mytton <david@boxedice.com>
                - Fixed unhandled exception if PID file is empty
'''

# Core modules
import atexit
import os
import signal
import sys
import time
import typing as tp


class Daemon:

    # Default daemon parameters.
    # File mode creation mask of the daemon.
    UMASK = 0

    # Default maximum for the number of available file descriptors.
    MAXFD = 1024

    # The standard I/O file descriptors are redirected to /dev/null by default.
    if hasattr(os, "devnull"):
        REDIRECT_TO = os.devnull
    else:
        REDIRECT_TO = "/dev/null"

    # pylint: disable=pointless-string-statement
    """
    A generic daemon class.
    Usage: subclass the Daemon class and override the run() method
    """
    def __init__(self, pidfile: str, stdin: str = os.devnull,
                 stdout: str = os.devnull, stderr: str = os.devnull,
                 home_dir: str = '.', umask: int = 0o22, verbose: int = 1) -> None:
        self.stdin = stdin
        self.stdout = stdout
        self.stderr = stderr
        self.pidfile = pidfile
        self.home_dir = home_dir
        self.verbose = verbose
        self.umask = umask
        self.daemon_alive = True

    def daemonize(self) -> None:
        """
        Do the UNIX double-fork magic, see Stevens' "Advanced
        Programming in the UNIX Environment" for details (ISBN 0201563177)
        http://www.erlenstar.demon.co.uk/unix/faq_2.html#SEC16
        """
        try:
            pid = os.fork()
            if pid > 0:
                # Exit first parent
                #sys.exit(0)
                os._exit(0)
        except OSError as e:
            sys.stderr.write(
                "fork #1 failed: %d (%s)\n" % (e.errno, e.strerror))
            sys.exit(1)

        # Decouple from parent environment
        os.chdir(self.home_dir)
        os.setsid()
        os.umask(self.umask)

        # Do second fork
        try:
            pid = os.fork()
            if pid > 0:
                # Exit from second parent
                #sys.exit(0)
                os._exit(0)
        except OSError as e:
            sys.stderr.write(
                "fork #2 failed: %d (%s)\n" % (e.errno, e.strerror))
            sys.exit(1)


        # Use the getrlimit method to retrieve the maximum file descriptor number
        # that can be opened by this process.  If there is not limit on the
        # resource, use the default value.
        # pylint: disable=import-outside-toplevel
        import resource		# Resource usage information.
        maxfd = resource.getrlimit(resource.RLIMIT_NOFILE)[1]
        if maxfd == resource.RLIM_INFINITY:
            maxfd = self.MAXFD

        # Iterate through and close all file descriptors.
        for fd in range(0, maxfd):
            try:
                #pass
                os.close(fd)
            except OSError:	# ERROR, fd wasn't open to begin with (ignored)
                pass

        # Redirect the standard I/O file descriptors to the specified file.  Since
        # the daemon has no controlling terminal, most daemons redirect stdin,
        # stdout, and stderr to /dev/null.  This is done to prevent side-effects
        # from reads and writes to the standard I/O file descriptors.

        # This call to open is guaranteed to return the lowest file descriptor,
        # which will be 0 (stdin), since it was closed above.
        os.open(self.REDIRECT_TO, os.O_RDWR)	# standard input (0)

        # Duplicate standard input to standard output and standard error.
        os.dup2(0, 1)			# standard output (1)
        os.dup2(0, 2)			# standard error (2)

#        if sys.platform != 'darwin':  # This block breaks on OS X
#            # Redirect standard file descriptors
#            sys.stdout.flush()
#            sys.stderr.flush()
#            si = file(self.stdin, 'r')
#            so = file(self.stdout, 'a+')
#            if self.stderr:
#                se = file(self.stderr, 'a+', 0)
#            else:
#                se = so
#            os.dup2(si.fileno(), sys.stdin.fileno())
#            os.dup2(so.fileno(), sys.stdout.fileno())
#            os.dup2(se.fileno(), sys.stderr.fileno())

        def sigtermhandler(signum, frame):  # pylint: disable=unused-argument
            self.daemon_alive = False
            sys.exit()

        signal.signal(signal.SIGTERM, sigtermhandler)
        signal.signal(signal.SIGINT, sigtermhandler)

        if self.verbose >= 1:
            print("Started")

        # Write pidfile
        atexit.register(self.delpid)  # Make sure pid file is removed if we quit
        str_pid = str(os.getpid())
        with open(self.pidfile, 'w+') as f:
            f.write("%s\n" % str_pid)

    def delpid(self) -> None:
        os.remove(self.pidfile)

    def start(self, *args, **kwargs) -> None:
        """
        Start the daemon
        """

        if self.verbose >= 1:
            print("Starting...")

        # Check for a pidfile to see if the daemon already runs
        try:
            with open(self.pidfile, 'r') as f:
                pid = int(f.read().strip())  # type: tp.Optional[int]
        except IOError:
            pid = None
        except SystemExit:
            pid = None

        if pid:
            message = "pidfile %s already exists. Is it already running?\n"
            sys.stderr.write(message % self.pidfile)
            sys.exit(1)

        # Start the daemon
        self.daemonize()
        self.run(*args, **kwargs)  # type: ignore

    def stop(self) -> None:
        """
        Stop the daemon
        """

        if self.verbose >= 1:
            print("Stopping...")

        # Get the pid from the pidfile
        pid = self.get_pid()

        if not pid:
            message = "pidfile %s does not exist. Not running?\n"
            sys.stderr.write(message % self.pidfile)

            # Just to be sure. A ValueError might occur if the PID file is
            # empty but does actually exist
            if os.path.exists(self.pidfile):
                os.remove(self.pidfile)

            return  # Not an error in a restart

        # Try killing the daemon process
        try:
            i = 0
            while 1:
                os.kill(pid, signal.SIGTERM)
                time.sleep(0.1)
                i = i + 1
                if i % 10 == 0:
                    os.kill(pid, signal.SIGHUP)
        except OSError as err:
            if str(err).find("No such process") > 0:
                if os.path.exists(self.pidfile):
                    os.remove(self.pidfile)
            else:
                print(str(err))
                sys.exit(1)

        if self.verbose >= 1:
            print("Stopped")

    def restart(self) -> None:
        """
        Restart the daemon
        """
        self.stop()
        self.start()

    def get_pid(self) -> tp.Optional[int]:
        try:
            with open(self.pidfile, 'r') as f:
                pid = int(f.read().strip())  # type: tp.Optional[int]
        except IOError:
            pid = None
        except SystemExit:
            pid = None
        return pid

    def is_running(self) -> bool:
        pid = self.get_pid()

        if pid is None:
            print('Process is stopped')
        elif os.path.exists('/proc/%d' % pid):
            print('Process (pid %d) is running...' % pid)
        else:
            print('Process (pid %d) is killed' % pid)

        return pid is not None and os.path.exists('/proc/%d' % pid)

    def run(self) -> None:
        """
        You should override this method when you subclass Daemon.
        It will be called after the process has been
        daemonized by start() or restart().
        """
        raise NotImplementedError
