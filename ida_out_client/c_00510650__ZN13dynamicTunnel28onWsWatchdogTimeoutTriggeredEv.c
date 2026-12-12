// EA 0x510650 _ZN13dynamicTunnel28onWsWatchdogTimeoutTriggeredEv
__int64 __fastcall dynamicTunnel::onWsWatchdogTimeoutTriggered(QWebSocket **this)
{
  int v2; // edx
  __int64 v3; // rax
  _QWORD *v4; // rbp
  volatile signed __int32 *v5; // rdi
  signed __int32 v6; // et0
  __int64 v8; // [rsp+8h] [rbp-60h] BYREF
  __int64 v9; // [rsp+10h] [rbp-58h] BYREF
  volatile signed __int32 *v10[10]; // [rsp+18h] [rbp-50h] BYREF

  v10[4] = (volatile signed __int32 *)"default";
  v10[1] = (volatile signed __int32 *)2;
  v10[2] = nullptr;
  v10[3] = nullptr;
  QMessageLogger::critical((QMessageLogger *)&v8);
  v3 = v8;
  if ( *(int *)(v8 + 40) > 1 )
    *(_DWORD *)(v8 + 72) |= 1u;
  *(_BYTE *)(v3 + 32) = 0;
  v10[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v2);
  QString::arg(&v9, v10, this, 16, 16, 48);
  QDebug::putString((QDebug *)&v8, (const QChar *)(*(_QWORD *)(v9 + 16) + v9), *(unsigned int *)(v9 + 4));
  if ( *(_BYTE *)(v8 + 32) )
    QTextStream::operator<<(v8, 32);
  v4 = (_QWORD *)QDebug::operator<<(&v8, "WebSocket connection failed to respond in ");
  QTextStream::operator<<(*v4, *((unsigned int *)this + 63) / 0x3E8uLL);
  if ( *(_BYTE *)(*v4 + 32LL) )
    QTextStream::operator<<(*v4, 32);
  QDebug::operator<<(v4, " seconds. Aborting connection.");
  QString::~QString(&v9);
  v5 = v10[0];
  if ( !*v10[0] || *v10[0] != -1 && (v6 = _InterlockedSub(v10[0], 1u), v5 = v10[0], !v6) )
    QArrayData::deallocate(v5, 2, 8);
  QDebug::~QDebug((QDebug *)&v8);
  return QWebSocket::abort(*(this + 25));
}
