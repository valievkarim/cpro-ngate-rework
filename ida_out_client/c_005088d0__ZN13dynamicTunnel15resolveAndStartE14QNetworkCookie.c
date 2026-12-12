// EA 0x5088d0 _ZN13dynamicTunnel15resolveAndStartE14QNetworkCookie
void __fastcall dynamicTunnel::resolveAndStart(unsigned int *a1, __int64 a2)
{
  volatile __int32 *v3; // r13
  int v4; // edx
  QHostInfo *v5; // rdi
  const char *v6; // rcx
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // rbp
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  _BYTE v13[8]; // [rsp+10h] [rbp-88h] BYREF
  _BYTE v14[8]; // [rsp+18h] [rbp-80h] BYREF
  __int64 v15; // [rsp+20h] [rbp-78h] BYREF
  __int64 v16; // [rsp+28h] [rbp-70h] BYREF
  _BYTE v17[8]; // [rsp+30h] [rbp-68h] BYREF
  _BYTE v18[8]; // [rsp+38h] [rbp-60h] BYREF
  int v19[2]; // [rsp+40h] [rbp-58h] BYREF
  __int64 v20; // [rsp+48h] [rbp-50h]
  __int64 v21; // [rsp+50h] [rbp-48h]
  char *v22; // [rsp+58h] [rbp-40h]

  if ( a1[10] )
  {
    *(_QWORD *)v19 = 2;
    v22 = "default";
    v20 = 0;
    v21 = 0;
    QMessageLogger::critical((QMessageLogger *)&v16);
    v11 = v16;
    if ( *(int *)(v16 + 40) > 1 )
      *(_DWORD *)(v16 + 72) |= 1u;
    *(_BYTE *)(v11 + 32) = 0;
    QString::QString((QString *)v18, " DTx%1 ");
    QString::arg(v17, v18, a1, 16, 16, 48);
    v12 = QDebug::operator<<(&v16, v17);
    QDebug::operator<<(v12, "Dynamic tunnel not in closed state while start requested");
    QString::~QString(v17);
    QString::~QString(v18);
    QDebug::~QDebug((QDebug *)&v16);
    (*(void (__fastcall **)(unsigned int *))(*(_QWORD *)a1 + 136LL))(a1);
  }
  else
  {
    v3 = (volatile __int32 *)(a1 + 10);
    QNetworkCookie::operator=(a1 + 28, a2);
    if ( (unsigned __int8)QHostAddress::isNull((QHostAddress *)(a1 + 40)) )
    {
      tunnelConfig::getTunnelRemoteURI((tunnelConfig *)v19, (__int64)(a1 + 32), v4);
      QUrl::QUrl(v14, v19, 0);
      QString::~QString(v19);
      QUrl::host((QString *)v19);
      QHostAddress::QHostAddress((QHostAddress *)v13, (const QString *)v19);
      QString::~QString(v19);
      if ( (unsigned __int8)QHostAddress::isNull((QHostAddress *)v13) )
      {
        v5 = (QHostInfo *)a1[42];
        if ( (int)v5 >= 0 )
        {
          QHostInfo::abortHostLookup(v5, (int)v19);
          a1[42] = -1;
        }
        QUrl::host((QString *)v19);
        a1[42] = QHostInfo::lookupHost(
                   (QHostInfo *)v19,
                   (const QString *)a1,
                   (QObject *)"1onResolve(const QHostInfo)",
                   v6);
        QString::~QString(v19);
        _InterlockedExchange(v3, 1);
        tunnel::stateChanged((tunnel *)a1);
        *(_QWORD *)v19 = 2;
        v22 = "default";
        v20 = 0;
        v21 = 0;
        QMessageLogger::debug((QMessageLogger *)&v15);
        v7 = v15;
        if ( *(int *)(v15 + 40) > 1 )
          *(_DWORD *)(v15 + 72) |= 1u;
        *(_BYTE *)(v7 + 32) = 0;
        QString::QString((QString *)v17, " DTx%1 ");
        QString::arg(&v16, v17, a1, 16, 16, 48);
        v8 = QDebug::operator<<(&v15, &v16);
        v9 = QDebug::operator<<(v8, "Resolving tunnel gateway hostname (");
        QUrl::host((QString *)v18);
        v10 = QDebug::operator<<(v9, v18);
        QDebug::operator<<(v10, ").");
        QString::~QString(v18);
        QString::~QString(&v16);
        QString::~QString(v17);
        QDebug::~QDebug((QDebug *)&v15);
      }
      else
      {
        QHostAddress::operator=(a1 + 40, v13);
        (*(void (__fastcall **)(unsigned int *))(*(_QWORD *)a1 + 128LL))(a1);
      }
      QHostAddress::~QHostAddress((QHostAddress *)v13);
      QUrl::~QUrl((QUrl *)v14);
    }
  }
}
