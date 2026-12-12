// EA 0x4ff9a0 _ZN10vpnSessionD1Ev
// Alternative name is '_ZN10vpnSessionD2Ev'
void __fastcall vpnSession::~vpnSession(QTimer **this, int a2)
{
  QTimer *v3; // rdi
  QObject *v4; // rdi
  QHostInfo *v5; // rdi
  int v6; // eax
  int v7; // eax
  int v8; // edx
  __int64 v9; // rax
  __int64 v10; // rax
  const char *v11; // rsi
  char *v12; // r13
  __int64 v13; // r12
  void *v14; // rdi
  QMapDataBase *v15; // rdi
  void *v16; // rdi
  int v17; // edx
  __int64 v18; // rax
  __int64 v19; // rax
  __int64 v20; // rax
  __int64 v21; // rax
  __int64 v22; // rbx
  __int64 v23; // r14
  void *v24; // rdi
  __int64 v25; // [rsp+8h] [rbp-70h] BYREF
  _BYTE v26[8]; // [rsp+10h] [rbp-68h] BYREF
  _QWORD v27[12]; // [rsp+18h] [rbp-60h] BYREF

  *this = (QTimer *)&off_DD72E0;
  QTimer::stop(*(this + 50));
  QObject::deleteLater(*(this + 50));
  v3 = *(this + 49);
  *(this + 50) = nullptr;
  QTimer::stop(v3);
  QObject::deleteLater(*(this + 49));
  v4 = *(this + 30);
  *(this + 49) = nullptr;
  QObject::deleteLater(v4);
  v5 = (QHostInfo *)*((unsigned int *)this + 26);
  *(this + 30) = nullptr;
  if ( (int)v5 >= 0 )
  {
    QHostInfo::abortHostLookup(v5, a2);
    *((_DWORD *)this + 26) = -1;
  }
  v6 = *((_DWORD *)this + 6);
  if ( v6 && (unsigned int)(v6 - 10) > 1 )
    vpnSession::stop((vpnSession *)this, a2);
  v7 = *((_DWORD *)*(this + 33) + 1);
  v27[1] = 2;
  v27[2] = 0;
  v27[3] = 0;
  v27[4] = "default";
  if ( v7 )
  {
    QMessageLogger::debug((QMessageLogger *)&v25);
    v18 = v25;
    if ( *(int *)(v25 + 40) > 1 )
      *(_DWORD *)(v25 + 72) |= 1u;
    *(_BYTE *)(v18 + 32) = 0;
    v12 = (char *)(this + 33);
    v27[0] = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v17);
    QString::arg(v26, v27, this, 16, 16, 48);
    v19 = QDebug::operator<<(&v25, v26);
    v20 = QDebug::operator<<(v19, "VPN session destroyed (current SessionId was ");
    v21 = QDebug::operator<<(v20, this + 33);
    v11 = ")";
    QDebug::operator<<(v21, ")");
    QString::~QString(v26);
    QString::~QString(v27);
    QDebug::~QDebug((QDebug *)&v25);
  }
  else
  {
    QMessageLogger::debug((QMessageLogger *)&v25);
    v9 = v25;
    if ( *(int *)(v25 + 40) > 1 )
      *(_DWORD *)(v25 + 72) |= 1u;
    *(_BYTE *)(v9 + 32) = 0;
    v27[0] = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v8);
    QString::arg(v26, v27, this, 16, 16, 48);
    v10 = QDebug::operator<<(&v25, v26);
    v11 = "VPN session destroyed.";
    QDebug::operator<<(v10, "VPN session destroyed.");
    v12 = (char *)(this + 33);
    QString::~QString(v26);
    QString::~QString(v27);
    QDebug::~QDebug((QDebug *)&v25);
  }
  QMutex::~QMutex((QMutex *)(this + 48));
  v13 = (__int64)*(this + 46);
  if ( *(_DWORD *)v13 )
  {
    if ( *(_DWORD *)v13 == -1 || _InterlockedSub((volatile signed __int32 *)v13, 1u) )
      goto LABEL_13;
    v13 = (__int64)*(this + 46);
  }
  v22 = v13 + 16 + 8LL * *(int *)(v13 + 12);
  v23 = v13 + 16 + 8LL * *(int *)(v13 + 8);
  while ( v23 != v22 )
  {
    v24 = *(void **)(v22 - 8);
    v22 -= 8;
    if ( v24 )
    {
      v11 = (const char *)4;
      operator delete(v24);
    }
  }
  QListData::dispose((void *)v13);
LABEL_13:
  QList<QByteArray>::~QList(this + 45);
  QList<QSslCertificate>::~QList(this + 44, v11);
  v14 = *(this + 43);
  if ( v14 )
    QSharedPointer<certificateRevocationList>::deref(v14);
  v15 = *(this + 41);
  if ( !*(_DWORD *)v15 )
    goto LABEL_31;
  if ( *(_DWORD *)v15 != -1 && !_InterlockedSub((volatile signed __int32 *)v15, 1u) )
  {
    v15 = *(this + 41);
LABEL_31:
    QMapData<QString,dynamicTunnel *>::destroy(v15);
  }
  QJsonArray::~QJsonArray((QJsonArray *)(this + 39));
  QJsonArray::~QJsonArray((QJsonArray *)(this + 37));
  QJsonObject::~QJsonObject((QJsonObject *)(this + 35));
  QJsonDocument::~QJsonDocument((QJsonDocument *)(this + 34));
  QString::~QString(v12);
  QNetworkCookie::~QNetworkCookie((QNetworkCookie *)(this + 32));
  QList<QByteArray>::~QList(this + 26);
  v16 = *(this + 24);
  if ( v16 )
    QSharedPointer<certificateRevocationList>::deref(v16);
  QString::~QString(this + 22);
  QString::~QString(this + 21);
  QString::~QString(this + 20);
  QString::~QString(this + 18);
  QString::~QString(this + 17);
  QString::~QString(this + 16);
  QString::~QString(this + 15);
  QSslConfiguration::~QSslConfiguration((QSslConfiguration *)(this + 14));
  QHostAddress::~QHostAddress((QHostAddress *)(this + 12));
  QUrl::~QUrl((QUrl *)(this + 11));
  QString::~QString(this + 10);
  QList<QString>::~QList(this + 9);
  QReadWriteLock::~QReadWriteLock((QReadWriteLock *)(this + 2));
  QObject::~QObject((QObject *)this);
}
