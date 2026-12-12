// EA 0x4f96f0 vpnSession::login(void)
void __fastcall vpnSession::login(vpnSession *this)
{
  int v1; // edx
  __int64 v2; // rax
  __int64 v3; // r13
  char v4; // bl
  __int64 v5; // rax
  QTimer *v6; // r15
  QObject *v7; // r15
  int v8; // eax
  QNetworkReply *v9; // rax
  __int64 v10; // rsi
  _DWORD *v11; // rcx
  char isNull; // bl
  __int64 v13; // [rsp+0h] [rbp-68h] BYREF
  QtPrivate::RefCount *v14; // [rsp+8h] [rbp-60h] BYREF
  _BYTE v15[8]; // [rsp+10h] [rbp-58h] BYREF
  _DWORD *v16; // [rsp+18h] [rbp-50h] BYREF
  _QWORD v17[9]; // [rsp+20h] [rbp-48h] BYREF

  certificateStoragesThread::globalInstance(this);
  if ( (unsigned __int8)certificateStoragesThread::isCSPBasedStorage(this) )
  {
    v11 = (_DWORD *)QSslConfiguration::msspiIssuerList;
    QSslConfiguration::msspiIssuerList = QListData::shared_null;
    v17[0] = QListData::shared_null;
    v16 = v11;
    QList<QByteArray>::~QList(&v16);
    QList<QByteArray>::~QList(v17);
  }
  v17[0] = QString::fromAscii_helper((QString *)"/ng_login_and_cln_tunnels", (const char *)0x19, v1);
  createRequestWithReplacedHostname(&v13, (char *)this + 88, v17, (char *)this + 96);
  QString::~QString(v17);
  v2 = *((_QWORD *)this + 23);
  if ( v2 )
  {
    v3 = v2 + 16;
    QSslConfiguration::localCertificate((QSslConfiguration *)v17);
    v4 = QSslCertificate::operator==(v17, v3);
    QSslCertificate::~QSslCertificate((QSslCertificate *)v17);
    if ( !v4 )
    {
      QNetworkAccessManager::clearConnectionCache(*((QNetworkAccessManager **)this + 30));
      QSslConfiguration::setLocalCertificate(
        (vpnSession *)((char *)this + 112),
        (const QSslCertificate *)(*((_QWORD *)this + 23) + 16LL));
      certificateStoragesThread::globalInstance((vpnSession *)((char *)this + 112));
      if ( !(unsigned __int8)certificateStoragesThread::isCSPBasedStorage((vpnSession *)((char *)this + 112)) )
      {
        v10 = *((_QWORD *)this + 23);
        if ( *(_BYTE *)(v10 + 136) )
          QSslKey::QSslKey((QSslKey *)v17, (const QSslKey *)(v10 + 192));
        else
          QSslKey::QSslKey((QSslKey *)v17);
        QSslConfiguration::setPrivateKey((vpnSession *)((char *)this + 112), (const QSslKey *)v17);
        QSslKey::~QSslKey((QSslKey *)v17);
      }
    }
  }
  else
  {
    QSslConfiguration::localCertificate((QSslConfiguration *)v17);
    isNull = QSslCertificate::isNull((QSslCertificate *)v17);
    QSslCertificate::~QSslCertificate((QSslCertificate *)v17);
    if ( !isNull )
    {
      QNetworkAccessManager::clearConnectionCache(*((QNetworkAccessManager **)this + 30));
      v17[0] = QArrayData::shared_null;
      QSslCertificate::QSslCertificate(&v16, v17, 0);
      QSslConfiguration::setLocalCertificate((vpnSession *)((char *)this + 112), (const QSslCertificate *)&v16);
      QSslCertificate::~QSslCertificate((QSslCertificate *)&v16);
      QByteArray::~QByteArray(v17);
    }
  }
  QNetworkRequest::setSslConfiguration((QNetworkRequest *)&v13, (vpnSession *)((char *)this + 112));
  if ( *(_DWORD *)(*((_QWORD *)this + 15) + 4LL) )
  {
    v14 = (QtPrivate::RefCount *)QArrayData::shared_null;
    QByteArray::append((QByteArray *)&v14, "username=");
    v16 = QArrayData::shared_null;
    v17[0] = QArrayData::shared_null;
    QUrl::toPercentEncoding(
      (QUrl *)v15,
      (vpnSession *)((char *)this + 120),
      (const QByteArray *)v17,
      (const QByteArray *)&v16);
    QByteArray::append((QByteArray *)&v14, (const QByteArray *)v15);
    QByteArray::~QByteArray(v15);
    QByteArray::~QByteArray(v17);
    QByteArray::~QByteArray(&v16);
    if ( *((_DWORD **)this + 16) != QArrayData::shared_null )
    {
      QByteArray::append((QByteArray *)&v14, "&password=");
      v16 = QArrayData::shared_null;
      v17[0] = QArrayData::shared_null;
      QUrl::toPercentEncoding(
        (QUrl *)v15,
        (vpnSession *)((char *)this + 128),
        (const QByteArray *)v17,
        (const QByteArray *)&v16);
      QByteArray::append((QByteArray *)&v14, (const QByteArray *)v15);
      QByteArray::~QByteArray(v15);
      QByteArray::~QByteArray(v17);
      QByteArray::~QByteArray(&v16);
    }
    if ( *((_DWORD **)this + 17) != QArrayData::shared_null )
    {
      QByteArray::append((QByteArray *)&v14, "&otppin=");
      v16 = QArrayData::shared_null;
      v17[0] = QArrayData::shared_null;
      QUrl::toPercentEncoding(
        (QUrl *)v15,
        (vpnSession *)((char *)this + 136),
        (const QByteArray *)v17,
        (const QByteArray *)&v16);
      QByteArray::append((QByteArray *)&v14, (const QByteArray *)v15);
      QByteArray::~QByteArray(v15);
      QByteArray::~QByteArray(v17);
      QByteArray::~QByteArray(&v16);
    }
    if ( *((_DWORD **)this + 18) != QArrayData::shared_null )
    {
      QByteArray::append((QByteArray *)&v14, "&otp=");
      v16 = QArrayData::shared_null;
      v17[0] = QArrayData::shared_null;
      QUrl::toPercentEncoding(
        (QUrl *)v15,
        (vpnSession *)((char *)this + 144),
        (const QByteArray *)v17,
        (const QByteArray *)&v16);
      QByteArray::append((QByteArray *)&v14, (const QByteArray *)v15);
      QByteArray::~QByteArray(v15);
      QByteArray::~QByteArray(v17);
      QByteArray::~QByteArray(&v16);
    }
    QVariant::QVariant((QVariant *)v17, "application/x-www-form-urlencoded");
    QNetworkRequest::setHeader(&v13, 0, v17);
    QVariant::~QVariant((QVariant *)v17);
    v5 = QNetworkAccessManager::post(
           *((QNetworkAccessManager **)this + 30),
           (const QNetworkRequest *)&v13,
           (const QByteArray *)&v14);
    *((_QWORD *)this + 31) = v5;
    if ( v5 )
    {
      v17[0] = v14;
      QtPrivate::RefCount::ref(v14);
      vpnSession::printRequest((__int64)this, *((QNetworkReply **)this + 31), (__int64)v17);
      QByteArray::~QByteArray(v17);
    }
    QByteArray::~QByteArray(&v14);
  }
  else
  {
    v9 = (QNetworkReply *)QNetworkAccessManager::get(
                            *((QNetworkAccessManager **)this + 30),
                            (const QNetworkRequest *)&v13);
    *((_QWORD *)this + 31) = v9;
    if ( !v9 )
      goto LABEL_17;
    v17[0] = QArrayData::shared_null;
    vpnSession::printRequest((__int64)this, v9, (__int64)v17);
    QByteArray::~QByteArray(v17);
  }
  if ( *((_QWORD *)this + 31) )
  {
    v6 = (QTimer *)operator new(0x20u);
    QTimer::QTimer(v6, *((QObject **)this + 31));
    QTimer::setInterval(v6, *((_DWORD *)this + 54));
    *((_BYTE *)v6 + 28) |= 1u;
    QObject::connect(&v16, v6, "2timeout()", this, "1onHttpTransactionTimeout()", 0);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v16);
    QTimer::start(v6);
    QObject::connect(v17, this, "2destroyed(QObject*)", *((_QWORD *)this + 31), "1deleteLater()", 0);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)v17);
    LODWORD(v16) = 0;
    v7 = *((QObject **)this + 31);
    v8 = QMetaTypeIdQObject<vpnSession::transactionType,16>::qt_metatype_id();
    QVariant::QVariant((QVariant *)v17, v8, &v16, 0);
    QObject::setProperty(v7, "transactionType", (const QVariant *)v17);
    QVariant::~QVariant((QVariant *)v17);
    (*(void (__fastcall **)(_QWORD, __int64))(**((_QWORD **)this + 31) + 224LL))(*((_QWORD *)this + 31), 0x100000);
    _InterlockedExchange((volatile __int32 *)this + 6, 2);
    vpnSession::stateUpdated(this);
  }
LABEL_17:
  QNetworkRequest::~QNetworkRequest((QNetworkRequest *)&v13);
}
