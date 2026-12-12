// EA 0x4fa500 vpnSession::start(void)
void __fastcall vpnSession::start(vpnSession *this)
{
  int v2; // edx
  __int64 v3; // rax
  __int64 v4; // rax
  int *v5; // r15
  certificateStoragesThread *v6; // rdi
  char *v7; // r15
  void *v8; // rdi
  __int64 v9; // rax
  void *v10; // rdi
  __int64 v11; // rax
  __int64 v12; // rax
  cspCertificateStorage *v13; // rax
  __int64 v14; // rax
  __int64 v15; // rax
  __int64 v16; // rax
  __int64 v17; // rax
  char *v18; // [rsp+8h] [rbp-90h]
  __int64 v19; // [rsp+8h] [rbp-90h]
  __int64 v20; // [rsp+10h] [rbp-88h]
  volatile __int32 *v21; // [rsp+18h] [rbp-80h]
  __int64 v22; // [rsp+28h] [rbp-70h] BYREF
  _BYTE v23[8]; // [rsp+30h] [rbp-68h] BYREF
  __int64 v24; // [rsp+38h] [rbp-60h] BYREF
  __int64 v25; // [rsp+40h] [rbp-58h] BYREF
  __int64 v26; // [rsp+48h] [rbp-50h]
  __int64 v27; // [rsp+50h] [rbp-48h]
  char *v28; // [rsp+58h] [rbp-40h]

  v21 = (volatile __int32 *)((char *)this + 24);
  if ( *((_DWORD *)this + 6) > 1u )
  {
    v25 = 2;
    v28 = "default";
    v26 = 0;
    v27 = 0;
    QMessageLogger::debug((QMessageLogger *)&v22);
    v11 = v22;
    if ( *(int *)(v22 + 40) > 1 )
      *(_DWORD *)(v22 + 72) |= 1u;
    *(_BYTE *)(v11 + 32) = 0;
    QString::QString((QString *)&v24, "  Vx%1 ");
    QString::arg(v23, &v24, this, 16, 16, 48);
    v12 = QDebug::operator<<(&v22, v23);
    QDebug::operator<<(v12, "VPN session not in resolving or offline state. Unable to start.");
    QString::~QString(v23);
    QString::~QString(&v24);
    QDebug::~QDebug((QDebug *)&v22);
  }
  else
  {
    v25 = 2;
    v26 = 0;
    v28 = "default";
    v27 = 0;
    QMessageLogger::debug((QMessageLogger *)&v22);
    v3 = v22;
    if ( *(int *)(v22 + 40) > 1 )
      *(_DWORD *)(v22 + 72) |= 1u;
    *(_BYTE *)(v3 + 32) = 0;
    v24 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v2);
    QString::arg(v23, &v24, this, 16, 16, 48);
    v4 = QDebug::operator<<(&v22, v23);
    QDebug::operator<<(v4, "Authorizing and acquiring configuration");
    QString::~QString(v23);
    QString::~QString(&v24);
    QDebug::~QDebug((QDebug *)&v22);
    v5 = *((int **)this + 46);
    *((_QWORD *)this + 46) = QListData::shared_null;
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v5) )
    {
      v9 = (__int64)&v5[2 * v5[3] + 4];
      v19 = (__int64)&v5[2 * v5[2] + 4];
      while ( v19 != v9 )
      {
        v10 = *(void **)(v9 - 8);
        v9 -= 8;
        if ( v10 )
        {
          v20 = v9;
          operator delete(v10);
          v9 = v20;
        }
      }
      QListData::dispose(v5);
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)QListData::shared_null) )
    {
      v7 = (char *)&unk_B19670 + 8 * unk_B1966C;
      v18 = (char *)&unk_B19670 + 8 * unk_B19668;
      while ( v18 != v7 )
      {
        v8 = *((void **)v7 - 1);
        v7 -= 8;
        if ( v8 )
          operator delete(v8);
      }
      QListData::dispose(QListData::shared_null);
    }
    certificateStoragesThread::globalInstance((certificateStoragesThread *)QListData::shared_null);
    if ( !(unsigned __int8)certificateStoragesThread::isCSPBasedStorage((certificateStoragesThread *)QListData::shared_null) )
    {
      if ( certificateStoragesThread::globalInstance((certificateStoragesThread *)QListData::shared_null) )
      {
        certificateStoragesThread::getCaCertificates((certificateStoragesThread *)&v25);
        QSslConfiguration::setCaCertificates((char *)this + 112, &v25);
        QList<QSslCertificate>::~QList(&v25, &v25);
      }
LABEL_9:
      vpnSession::login(this);
      certificateStoragesThread::globalInstance(this);
      if ( (unsigned __int8)certificateStoragesThread::isCSPBasedStorage(this) )
        QSslConfiguration::setSslOption((char *)this + 112, 0x20000000, 0);
      return;
    }
    QSslConfiguration::setSslOption((char *)this + 112, 0x80000000LL, 1);
    v6 = (vpnSession *)((char *)this + 112);
    QSslConfiguration::setSslOption((char *)this + 112, 0x40000000, 1);
    certificateStoragesThread::globalInstance((vpnSession *)((char *)this + 112));
    if ( !(unsigned __int8)certificateStoragesThread::isCryptoPROProviderAvailable((vpnSession *)((char *)this + 112)) )
    {
LABEL_12:
      if ( !*((_QWORD *)this + 23) )
        QSslConfiguration::setSslOption((char *)this + 112, 0x20000000, 1);
      goto LABEL_9;
    }
    certificateStoragesThread::globalInstance(v6);
    v13 = (cspCertificateStorage *)certificateStoragesThread::globalCSPCertificateStorage(v6);
    if ( (unsigned int)cspCertificateStorage::checkCryptoPROLicense(v13) != 2 )
    {
      if ( *((_BYTE *)this + 108) )
      {
        v25 = 2;
        v28 = "default";
        v26 = 0;
        v27 = 0;
        QMessageLogger::debug((QMessageLogger *)&v22);
        v14 = v22;
        if ( *(int *)(v22 + 40) > 1 )
          *(_DWORD *)(v22 + 72) |= 1u;
        *(_BYTE *)(v14 + 32) = 0;
        QString::QString((QString *)&v24, "  Vx%1 ");
        QString::arg(v23, &v24, this, 16, 16, 48);
        v15 = QDebug::operator<<(&v22, v23);
        QDebug::operator<<(v15, "Root certificate obtaining enabled");
        QString::~QString(v23);
        QString::~QString(&v24);
        QDebug::~QDebug((QDebug *)&v22);
      }
      goto LABEL_12;
    }
    v25 = 2;
    v28 = "default";
    v26 = 0;
    v27 = 0;
    QMessageLogger::debug((QMessageLogger *)&v22);
    v16 = v22;
    if ( *(int *)(v22 + 40) > 1 )
      *(_DWORD *)(v22 + 72) |= 1u;
    *(_BYTE *)(v16 + 32) = 0;
    QString::QString((QString *)&v24, "  Vx%1 ");
    QString::arg(v23, &v24, this, 16, 16, 48);
    v17 = QDebug::operator<<(&v22, v23);
    QDebug::operator<<(v17, "VPN session unable to start as no correct CryptoPro CSP license was found.");
    QString::~QString(v23);
    QString::~QString(&v24);
    QDebug::~QDebug((QDebug *)&v22);
    LODWORD(v25) = 32;
    QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v25);
    _InterlockedExchange(v21, 0);
    vpnSession::stateUpdated(this);
    vpnSession::stopped(this);
  }
}
