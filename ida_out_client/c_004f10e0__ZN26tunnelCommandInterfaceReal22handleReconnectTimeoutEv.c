// EA 0x4f10e0 _ZN26tunnelCommandInterfaceReal22handleReconnectTimeoutEv
__int64 __fastcall tunnelCommandInterfaceReal::handleReconnectTimeout(tunnelCommandInterfaceReal *this)
{
  int v1; // edx
  volatile signed __int32 *v2; // rdi
  __int64 result; // rax
  signed __int32 v4; // et0
  volatile signed __int32 *v5[4]; // [rsp+8h] [rbp-20h] BYREF

  QObject::connect(v5, (char *)this + 16, "2disconnected()", this, "1handleDisconnectedSocket()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v5);
  v5[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"/tmp/ngatetuncmdint", (const char *)0x13, v1);
  QLocalSocket::connectToServer((tunnelCommandInterfaceReal *)((char *)this + 16));
  v2 = v5[0];
  result = (unsigned int)*v5[0];
  if ( !(_DWORD)result )
    return QArrayData::deallocate(v2, 2, 8);
  if ( (_DWORD)result != -1 )
  {
    v4 = _InterlockedSub(v5[0], 1u);
    v2 = v5[0];
    if ( !v4 )
      return QArrayData::deallocate(v2, 2, 8);
  }
  return result;
}
