import time

import sys
import logging
import logging.handlers
import typing as tp


class LogLevel:
    LOG_CRIT, LOG_ERR, LOG_WARNING, LOG_INFO, LOG_DEBUG = range(0,5)


def initHealthCheckLog(entityName, logMaxLevel, no_syslog: bool = False):
    if no_syslog:
        return initialize_no_syslog(entityName, logMaxLevel)
    return initialize_syslog(entityName, logMaxLevel, logging.handlers.SysLogHandler.LOG_LOCAL6)


def initialize_syslog(entityName: str, logMaxLevel: int, facility) -> 'Logger':
    inst = Logger(entityName, logMaxLevel, handlers=[logging.handlers.SysLogHandler(address='/dev/log', facility=facility)])
    Logger.instance = inst
    return inst


def initialize_no_syslog(entityName: str, logMaxLevel: int) -> 'Logger':
    inst = Logger(entityName, logMaxLevel, handlers=[logging.StreamHandler(sys.stderr)])
    Logger.instance = inst
    return inst


class Logger(object):
    entityName = None  # type: tp.Optional[str]
    logMaxLevel = LogLevel.LOG_DEBUG  # type: int
    instance = None  # type: tp.Optional[Logger]
    syslog_logger = None  # type: tp.Optional[logging.Logger]

    def __init__(self, entityName: str, logMaxLevel: int, handlers: tp.List[tp.Any] = None) -> None:
        if handlers is None:
            raise RuntimeError("No handlers for logger")
        self.entityName = entityName
        self.logMaxLevel = logMaxLevel

        logformat = entityName + ' %(process)s' + ': %(levelname)-9s %(name)-8s %(threadName)-8s %(message)s'
        self.syslog_logger = logging.getLogger()

        if not self.syslog_logger:
            raise RuntimeError("No syslog logger")

        self.syslog_logger.setLevel(logging.DEBUG)
        # Clearing previous logs
        self.syslog_logger.handlers = []

        formatter = logging.Formatter(logformat)
        for h in handlers:
            h.setFormatter(formatter)
            self.syslog_logger.addHandler(h)

        self.instance = self

    def closeLog(self):
        pass

    def getCurrentTime(self) -> str:
        return time.strftime("%d/%m/%Y %H:%M:%S")

    def logCrit(self, user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
        self.log(LogLevel.LOG_CRIT, user, action, result)

    def logErr(self, user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
        self.log(LogLevel.LOG_ERR, user, action, result)

    def logWarning(self, user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
        self.log(LogLevel.LOG_WARNING, user, action, result)

    def logInfo(self, user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
        self.log(LogLevel.LOG_INFO, user, action, result)

    def logDebug(self, user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
        self.log(LogLevel.LOG_DEBUG, user, action, result)

    def log(self, logLevel: int, user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
        self.log2syslog(logLevel, user, action, result)

    def getLogString(self, logLevel: int, user: tp.Optional[str], action: str, result: tp.Optional[str]) -> str:
        logstring = ""
        logstring = logstring + str(logLevel) + " - "

        if user is not None:
            logstring = logstring + user + " - "
        else:
            logstring = logstring + " - "

        if action is not None:
            logstring = logstring + action + " - "
        else:
            logstring = logstring + " - "

        if result is not None:
            logstring = logstring + result + ""
        else:
            logstring = logstring + ""

        return logstring

    def log2syslog(self, logLevel: int, user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
        if not self.syslog_logger:
            raise RuntimeError("No syslog logger")

        if logLevel > self.logMaxLevel:
            return

        logstring = self.getLogString(logLevel, user, action, result)

        if LogLevel.LOG_CRIT == logLevel:
            self.syslog_logger.critical(logstring)
        elif LogLevel.LOG_ERR == logLevel:
            self.syslog_logger.error(logstring)
        elif LogLevel.LOG_WARNING == logLevel:
            self.syslog_logger.warning(logstring)
        elif LogLevel.LOG_INFO == logLevel:
            self.syslog_logger.info(logstring)
        elif LogLevel.LOG_DEBUG == logLevel:
            self.syslog_logger.debug(logstring)
        else:
            raise ValueError("Unknown loglevel")

def logCrit(user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
    if Logger.instance:
        Logger.instance.log(LogLevel.LOG_CRIT, user, action, result)


def logErr(user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
    if Logger.instance:
        Logger.instance.log(LogLevel.LOG_ERR, user, action, result)


def logWarning(user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
    if Logger.instance:
        Logger.instance.log(LogLevel.LOG_WARNING, user, action, result)


def logInfo(user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
    if Logger.instance:
        Logger.instance.log(LogLevel.LOG_INFO, user, action, result)


def logDebug(user: tp.Optional[str], action: str, result: tp.Optional[str]) -> None:
    if Logger.instance:
        Logger.instance.log(LogLevel.LOG_DEBUG, user, action, result)


if __name__ == '__main__':
    logMgr = initialize_syslog('logtest', LogLevel.LOG_DEBUG, logging.handlers.SysLogHandler.LOG_AUTH)

    logMgr.logCrit("a", "b", "crit")
    logMgr.logErr("a", "b", "error")
    logMgr.logWarning("a", "b", "warning")
    logMgr.logInfo("a", "b", "info")
    logMgr.logDebug("a", "b", "debug")

    logCrit("a", "b", "c")
    logErr("a", "b", "c")
    logWarning("a", "b", "c")
    logInfo("a", "b", "c")
    logDebug("a", "b", "c")

    logMgr.closeLog()
