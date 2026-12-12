// EA 0x4faad0 _ZN10vpnSession15resolveAndStartEv
void __fastcall vpnSession::resolveAndStart(vpnSession *this)
{
  volatile __int32 *v2; // r13
  QHostInfo *v3; // rdi
  const char *v4; // rcx
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // r12
  __int64 v8; // rax
  int v9; // edx
  __int64 v10; // rax
  __int64 v11; // rax
  _BYTE v12[8]; // [rsp+18h] [rbp-80h] BYREF
  __int64 v13; // [rsp+20h] [rbp-78h] BYREF
  __int64 v14; // [rsp+28h] [rbp-70h] BYREF
  _BYTE v15[8]; // [rsp+30h] [rbp-68h] BYREF
  __int64 v16; // [rsp+38h] [rbp-60h] BYREF
  int v17[2]; // [rsp+40h] [rbp-58h] BYREF
  __int64 v18; // [rsp+48h] [rbp-50h]
  __int64 v19; // [rsp+50h] [rbp-48h]
  char *v20; // [rsp+58h] [rbp-40h]

  if ( *((_DWORD *)this + 6) )
  {
    *(_QWORD *)v17 = 2;
    v20 = "default";
    v18 = 0;
    v19 = 0;
    QMessageLogger::debug((QMessageLogger *)&v14);
    v10 = v14;
    if ( *(int *)(v14 + 40) > 1 )
      *(_DWORD *)(v14 + 72) |= 1u;
    *(_BYTE *)(v10 + 32) = 0;
    v16 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v9);
    QString::arg(v15, &v16, this, 16, 16, 48);
    v11 = QDebug::operator<<(&v14, v15);
    QDebug::operator<<(v11, "VPN session not in offline state. Unable to start.");
    QString::~QString(v15);
    QString::~QString(&v16);
    QDebug::~QDebug((QDebug *)&v14);
  }
  else
  {
    v2 = (volatile __int32 *)((char *)this + 24);
    if ( (unsigned __int8)QHostAddress::isNull((vpnSession *)((char *)this + 96)) )
    {
      QUrl::host((QString *)v17);
      QHostAddress::QHostAddress((QHostAddress *)v12, (const QString *)v17);
      QString::~QString(v17);
      if ( (unsigned __int8)QHostAddress::isNull((QHostAddress *)v12) )
      {
        v3 = (QHostInfo *)*((unsigned int *)this + 26);
        if ( (int)v3 >= 0 )
        {
          QHostInfo::abortHostLookup(v3, (int)v17);
          *((_DWORD *)this + 26) = -1;
        }
        QUrl::host((QString *)v17);
        *((_DWORD *)this + 26) = QHostInfo::lookupHost(
                                   (QHostInfo *)v17,
                                   this,
                                   (QObject *)"1onResolve(const QHostInfo )",
                                   v4);
        QString::~QString(v17);
        _InterlockedExchange(v2, 1);
        vpnSession::stateUpdated(this);
        *(_QWORD *)v17 = 2;
        v20 = "default";
        v18 = 0;
        v19 = 0;
        QMessageLogger::debug((QMessageLogger *)&v13);
        v5 = v13;
        if ( *(int *)(v13 + 40) > 1 )
          *(_DWORD *)(v13 + 72) |= 1u;
        *(_BYTE *)(v5 + 32) = 0;
        QString::QString((QString *)v15, "  Vx%1 ");
        QString::arg(&v14, v15, this, 16, 16, 48);
        v6 = QDebug::operator<<(&v13, &v14);
        v7 = QDebug::operator<<(v6, "Resolving gateway hostname (");
        QUrl::host((QString *)&v16);
        v8 = QDebug::operator<<(v7, &v16);
        QDebug::operator<<(v8, ").");
        QString::~QString(&v16);
        QString::~QString(&v14);
        QString::~QString(v15);
        QDebug::~QDebug((QDebug *)&v13);
      }
      else
      {
        QHostAddress::operator=((char *)this + 96, v12);
        vpnSession::start(this);
      }
      QHostAddress::~QHostAddress((QHostAddress *)v12);
    }
    else
    {
      vpnSession::start(this);
    }
  }
}
