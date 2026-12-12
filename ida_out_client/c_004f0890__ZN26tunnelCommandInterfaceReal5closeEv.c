// EA 0x4f0890 _ZN26tunnelCommandInterfaceReal5closeEv
__int64 __fastcall tunnelCommandInterfaceReal::close(
        tunnelCommandInterfaceReal *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        const char *a5)
{
  __int64 result; // rax

  if ( *((int *)this + 12) >= 0 )
    QTimer::stop((tunnelCommandInterfaceReal *)((char *)this + 32));
  QObject::disconnect(
    (tunnelCommandInterfaceReal *)((char *)this + 16),
    (const QObject *)"2disconnected()",
    (const char *)this,
    (const QObject *)"1handleDisconnectedSocket()",
    a5);
  result = QLocalSocket::state((tunnelCommandInterfaceReal *)((char *)this + 16));
  if ( (_DWORD)result == 3 )
    return QLocalSocket::disconnectFromServer((tunnelCommandInterfaceReal *)((char *)this + 16));
  return result;
}
