// EA 0x4ffdf0 _ZN10vpnSession15scheduleRefreshEv
void __fastcall vpnSession::scheduleRefresh(vpnSession *this)
{
  int v1; // edx
  __int64 v2; // rax
  __int64 v3; // rax
  QRandomGenerator *v4; // rax
  __int64 v5; // r12
  __int64 v6; // rax
  int v7; // r15d
  unsigned int v8; // r15d
  __int64 v9; // rax
  __int64 v10; // rax
  _QWORD *v11; // rbx
  _QWORD *v12; // rbx
  __int64 v13; // [rsp+8h] [rbp-70h] BYREF
  _BYTE v14[8]; // [rsp+10h] [rbp-68h] BYREF
  __int64 v15; // [rsp+18h] [rbp-60h] BYREF
  __int64 v16; // [rsp+20h] [rbp-58h] BYREF
  __int64 v17; // [rsp+28h] [rbp-50h]
  __int64 v18; // [rsp+30h] [rbp-48h]
  char *v19; // [rsp+38h] [rbp-40h]

  if ( *((unsigned __int8 *)this + 376) >= (int)*((unsigned __int16 *)this + 110) )
  {
    v16 = 2;
    v19 = "default";
    v17 = 0;
    v18 = 0;
    QMessageLogger::debug((QMessageLogger *)&v13);
    v2 = v13;
    if ( *(int *)(v13 + 40) > 1 )
      *(_DWORD *)(v13 + 72) |= 1u;
    *(_BYTE *)(v2 + 32) = 0;
    v15 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v1);
    QString::arg(v14, &v15, this, 16, 16, 48);
    v3 = QDebug::operator<<(&v13, v14);
    QDebug::operator<<(v3, "VPN session allowed attempts to refresh exceeded. Close VPN session.");
    QString::~QString(v14);
    QString::~QString(&v15);
    QDebug::~QDebug((QDebug *)&v13);
    vpnSession::stop(this, (int)"VPN session allowed attempts to refresh exceeded. Close VPN session.");
  }
  else if ( *(int *)(*((_QWORD *)this + 49) + 16LL) < 0 )
  {
    v4 = (QRandomGenerator *)QRandomGenerator64::global(this);
    v5 = *((unsigned int *)this + 56);
    QRandomGenerator::_fillRange(v4, &v16, (char *)&v16 + 4);
    v6 = (unsigned int)v16;
    v7 = *((_DWORD *)this + 56) * *((unsigned __int8 *)this + 376);
    v16 = 2;
    v17 = 0;
    v19 = "default";
    v18 = 0;
    v8 = ((unsigned __int64)(v6 * v5) >> 32) + v7;
    QMessageLogger::debug((QMessageLogger *)&v13);
    v9 = v13;
    if ( *(int *)(v13 + 40) > 1 )
      *(_DWORD *)(v13 + 72) |= 1u;
    *(_BYTE *)(v9 + 32) = 0;
    QString::QString((QString *)&v15, "  Vx%1 ");
    QString::arg(v14, &v15, this, 16, 16, 48);
    v10 = QDebug::operator<<(&v13, v14);
    v11 = (_QWORD *)QDebug::operator<<(v10, "VPN session allowed ");
    QTextStream::operator<<(*v11, *((unsigned __int16 *)this + 110) - (unsigned int)*((unsigned __int8 *)this + 376));
    if ( *(_BYTE *)(*v11 + 32LL) )
      QTextStream::operator<<(*v11, 32);
    v12 = (_QWORD *)QDebug::operator<<(v11, " attempts to refresh yet. Schedule refresh (in ");
    QTextStream::operator<<(*v12, v8);
    if ( *(_BYTE *)(*v12 + 32LL) )
      QTextStream::operator<<(*v12, 32);
    QDebug::operator<<(v12, "ms).");
    QString::~QString(v14);
    QString::~QString(&v15);
    QDebug::~QDebug((QDebug *)&v13);
    QTimer::setInterval(*((QTimer **)this + 49), v8);
    QTimer::start(*((QTimer **)this + 49));
    ++*((_BYTE *)this + 376);
    _InterlockedExchange((volatile __int32 *)this + 6, 12);
    vpnSession::stateUpdated(this);
  }
}
