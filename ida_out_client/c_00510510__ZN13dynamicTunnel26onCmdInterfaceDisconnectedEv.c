// EA 0x510510 _ZN13dynamicTunnel26onCmdInterfaceDisconnectedEv
void __fastcall dynamicTunnel::onCmdInterfaceDisconnected(dynamicTunnel *this)
{
  int v2; // edx
  __int64 v3; // rax
  __int64 v4; // rax
  QWebSocket *v5; // rdi
  __int64 v6; // [rsp+0h] [rbp-60h] BYREF
  _BYTE v7[8]; // [rsp+8h] [rbp-58h] BYREF
  _QWORD v8[10]; // [rsp+10h] [rbp-50h] BYREF

  if ( (unsigned int)(*((_DWORD *)this + 54) - 1) <= 1 )
  {
    *((_BYTE *)this + 220) = 0;
    v8[4] = "default";
    v8[1] = 2;
    v8[2] = 0;
    v8[3] = 0;
    QMessageLogger::critical((QMessageLogger *)&v6);
    v3 = v6;
    if ( *(int *)(v6 + 40) > 1 )
      *(_DWORD *)(v6 + 72) |= 1u;
    *(_BYTE *)(v3 + 32) = 0;
    v8[0] = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v2);
    QString::arg(v7, v8, this, 16, 16, 48);
    v4 = QDebug::operator<<(&v6, v7);
    QDebug::operator<<(
      v4,
      "Lost connection with tunnel command interface while tunnel still being opened or configured. Assume tunnel interfa"
      "ce will be deconfigured and closed by other party");
    QString::~QString(v7);
    QString::~QString(v8);
    QDebug::~QDebug((QDebug *)&v6);
    v5 = *((QWebSocket **)this + 25);
    *((_DWORD *)this + 54) = 0;
    if ( v5 )
    {
      if ( !(unsigned int)QWebSocket::state(v5) )
      {
        _InterlockedExchange((volatile __int32 *)this + 10, 0);
        tunnel::stateChanged(this);
      }
    }
  }
}
