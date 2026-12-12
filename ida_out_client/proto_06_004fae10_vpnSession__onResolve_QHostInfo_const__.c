// EA 0x4fae10 vpnSession::onResolve(QHostInfo const&)
__int64 __fastcall vpnSession::onResolve(vpnSession *this, const QHostInfo *a2)
{
  _DWORD *v2; // rax
  QHostAddress **v3; // r14
  QHostAddress *v4; // r15
  __int64 v5; // r14
  QRandomGenerator *v6; // rax
  unsigned int v7; // ebx
  unsigned __int64 v8; // rbx
  int v9; // edx
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  __int64 *v13; // rsi
  __int64 v14; // r9
  __int64 v16; // rax
  __int64 v17; // rax
  __int64 v18; // rax
  __int64 v19; // [rsp+0h] [rbp-A0h]
  __int64 v20; // [rsp+8h] [rbp-98h]
  _DWORD *v21; // [rsp+28h] [rbp-78h] BYREF
  __int64 v22; // [rsp+30h] [rbp-70h] BYREF
  _BYTE v23[8]; // [rsp+38h] [rbp-68h] BYREF
  __int64 v24; // [rsp+40h] [rbp-60h] BYREF
  _BYTE v25[8]; // [rsp+48h] [rbp-58h] BYREF
  __int64 v26; // [rsp+50h] [rbp-50h] BYREF
  __int64 v27; // [rsp+58h] [rbp-48h]
  __int64 v28; // [rsp+60h] [rbp-40h]
  char *v29; // [rsp+68h] [rbp-38h]

  *((_DWORD *)this + 26) = -1;
  QHostInfo::addresses((QHostInfo *)&v21);
  if ( *v21 > 1u )
    QList<QHostAddress>::detach_helper(&v21, (unsigned int)v21[1]);
  v2 = v21;
  v3 = (QHostAddress **)&v21[2 * v21[2] + 4];
  while ( 1 )
  {
    if ( *v2 > 1u )
      QList<QHostAddress>::detach_helper(&v21, (unsigned int)v21[1]);
    if ( v3 == (QHostAddress **)&v21[2 * v21[3] + 4] )
      break;
    if ( (unsigned int)QHostAddress::protocol(*v3) )
    {
      if ( *v21 > 1u )
      {
        v5 = ((char *)v3 - (char *)&v21[2 * v21[2] + 4]) >> 3;
        QList<QHostAddress>::detach_helper(&v21, (unsigned int)v21[1]);
        v3 = (QHostAddress **)&v21[2 * (int)v5 + 4 + 2 * (__int64)(int)v21[2]];
      }
      v4 = *v3;
      if ( *v3 )
      {
        QHostAddress::~QHostAddress(*v3);
        operator delete(v4);
      }
      v3 = (QHostAddress **)QListData::erase((QListData *)&v21, (void **)v3);
    }
    else
    {
      ++v3;
    }
    v2 = v21;
  }
  if ( (unsigned int)QHostInfo::error(a2) && v21[3] == v21[2] )
  {
    v26 = 2;
    v29 = "default";
    v27 = 0;
    v28 = 0;
    QMessageLogger::critical((QMessageLogger *)&v22);
    v16 = v22;
    if ( *(int *)(v22 + 40) > 1 )
      *(_DWORD *)(v22 + 72) |= 1u;
    *(_BYTE *)(v16 + 32) = 0;
    QString::QString((QString *)&v24, "  Vx%1 ");
    QString::arg(v23, &v24, this, 16, 16, 48);
    v17 = QDebug::operator<<(&v22, v23);
    v19 = QDebug::operator<<(v17, "Gateway hostname (");
    QHostInfo::hostName((QHostInfo *)v25);
    v18 = QDebug::operator<<(v19, v25);
    QDebug::operator<<(v18, ") can't be resolved to IPv4 address.");
    QString::~QString(v25);
    QString::~QString(v23);
    QString::~QString(&v24);
    QDebug::~QDebug((QDebug *)&v22);
    v13 = &v26;
    LODWORD(v26) = 7;
    QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v26);
    _InterlockedExchange((volatile __int32 *)this + 6, 0);
    vpnSession::stateUpdated(this);
    vpnSession::stopped(this);
  }
  else
  {
    v6 = (QRandomGenerator *)QRandomGenerator64::global(a2);
    v7 = v21[3] - v21[2];
    QRandomGenerator::_fillRange(v6, &v26, (char *)&v26 + 4);
    v8 = ((unsigned int)v26 * (unsigned __int64)v7) >> 32;
    if ( *v21 > 1u )
      QList<QHostAddress>::detach_helper(&v21, (unsigned int)v21[1]);
    QHostAddress::operator=((char *)this + 96, *(_QWORD *)&v21[2 * v21[2] + 4 + 2 * (__int64)(int)v8]);
    v26 = 2;
    v27 = 0;
    v28 = 0;
    v29 = "default";
    QMessageLogger::debug((QMessageLogger *)&v22);
    v10 = v22;
    if ( *(int *)(v22 + 40) > 1 )
      *(_DWORD *)(v22 + 72) |= 1u;
    *(_BYTE *)(v10 + 32) = 0;
    v24 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v9);
    QString::arg(v23, &v24, this, 16, 16, 48);
    v11 = QDebug::operator<<(&v22, v23);
    v20 = QDebug::operator<<(v11, "Gateway hostname resolved to address (");
    QHostAddress::toString((QHostAddress *)v25);
    v12 = QDebug::operator<<(v20, v25);
    QDebug::operator<<(v12, ").");
    QString::~QString(v25);
    QString::~QString(v23);
    QString::~QString(&v24);
    QDebug::~QDebug((QDebug *)&v22);
    v13 = (__int64 *)"start";
    QMetaObject::invokeMethod(this, "start", 2, 0, 0, v14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  }
  return QList<QHostAddress>::~QList(&v21, v13);
}
