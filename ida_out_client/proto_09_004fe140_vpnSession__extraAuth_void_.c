// EA 0x4fe140 vpnSession::extraAuth(void)
void __fastcall vpnSession::extraAuth(vpnSession *this)
{
  int v2; // ebx
  int v3; // ecx
  unsigned __int16 v4; // bx
  signed __int32 v5; // et0
  volatile signed __int32 *v6; // rdi
  _DWORD *v7; // rdx
  char *v8; // rcx
  __int64 v9; // r14
  int v10; // eax
  int v11; // eax
  __int64 v12; // rax
  QTimer *v13; // r13
  QObject *v14; // r13
  int v15; // eax
  QNetworkReply *v16; // rax
  _DWORD *v17; // rcx
  _DWORD *v18; // rax
  __int64 v19; // rax
  const QNetworkCookie *v20; // r13
  QNetworkCookie *v21; // rbx
  char v22; // al
  QNetworkCookie *v23; // r13
  __int64 v24; // rbx
  int v25; // [rsp+Ch] [rbp-BCh]
  int v26; // [rsp+10h] [rbp-B8h]
  QNetworkCookie *v27; // [rsp+10h] [rbp-B8h]
  char *v28; // [rsp+28h] [rbp-A0h]
  int *v29; // [rsp+30h] [rbp-98h]
  void *ptr; // [rsp+40h] [rbp-88h] BYREF
  _BYTE v31[8]; // [rsp+48h] [rbp-80h] BYREF
  QtPrivate::RefCount *v32; // [rsp+50h] [rbp-78h] BYREF
  _DWORD *v33; // [rsp+58h] [rbp-70h] BYREF
  volatile signed __int32 *v34; // [rsp+60h] [rbp-68h] BYREF
  _DWORD *v35; // [rsp+68h] [rbp-60h] BYREF
  QtPrivate::RefCount *v36[11]; // [rsp+70h] [rbp-58h] BYREF

  certificateStoragesThread::globalInstance(this);
  if ( (unsigned __int8)certificateStoragesThread::isCSPBasedStorage(this) )
  {
    v17 = (_DWORD *)QSslConfiguration::msspiIssuerList;
    QSslConfiguration::msspiIssuerList = QListData::shared_null;
    v36[0] = (QtPrivate::RefCount *)QListData::shared_null;
    v35 = v17;
    QList<QByteArray>::~QList(&v35);
    QList<QByteArray>::~QList(v36);
  }
  v36[0] = *((QtPrivate::RefCount **)this + 21);
  QtPrivate::RefCount::ref(v36[0]);
  createRequestWithReplacedHostname(v31, (char *)this + 88, v36, (char *)this + 96);
  QString::~QString(v36);
  QNetworkRequest::setSslConfiguration((QNetworkRequest *)v31, (vpnSession *)((char *)this + 112));
  QNetworkRequest::header((QVariant *)v36);
  QtPrivate::QVariantValueHelper<QList<QNetworkCookie>>::metaType(&ptr, v36);
  QVariant::~QVariant((QVariant *)v36);
  v28 = (char *)this + 256;
  QNetworkCookie::value((QNetworkCookie *)&v33);
  v2 = v33[1];
  QByteArray::~QByteArray(&v33);
  if ( !v2 )
  {
    v36[0] = (QtPrivate::RefCount *)2;
    v36[1] = nullptr;
    v36[2] = nullptr;
    v36[3] = (QtPrivate::RefCount *)"default";
    QMessageLogger::critical((QMessageLogger *)&v33);
    v18 = v33;
    if ( (int)v33[10] > 1 )
      v33[18] |= 1u;
    *((_BYTE *)v18 + 32) = 0;
    QString::QString((QString *)&v35, "  Vx%1 ");
    QString::arg(&v34, &v35, this, 16, 16, 48);
    v19 = QDebug::operator<<(&v33, &v34);
    QDebug::operator<<(v19, "No authentication cookie present in vpn session extra authentication");
    QString::~QString(&v34);
    QString::~QString(&v35);
    QDebug::~QDebug((QDebug *)&v33);
    goto LABEL_16;
  }
  v3 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
  if ( v3 <= 0 )
  {
    v25 = 0;
    goto LABEL_14;
  }
  v25 = 0;
  v4 = 0;
  while ( 1 )
  {
    v9 = v4;
    QNetworkCookie::name((QNetworkCookie *)&v34);
    v10 = qstrcmp((const QByteArray *)&v34, "nginxauth");
    v6 = v34;
    if ( !*v34 )
      break;
    if ( *v34 != -1 )
    {
      v5 = _InterlockedSub(v34, 1u);
      v6 = v34;
      if ( !v5 )
        break;
    }
    v7 = ptr;
    v8 = (char *)ptr;
    if ( !v10 )
      goto LABEL_12;
LABEL_9:
    ++v4;
    v3 = v7[3] - v7[2];
    v25 = v4;
    if ( v4 >= v3 )
      goto LABEL_14;
  }
  v26 = v10;
  QArrayData::deallocate(v6, 1, 8);
  v7 = ptr;
  v8 = (char *)ptr;
  if ( v26 )
    goto LABEL_9;
LABEL_12:
  if ( *v7 > 1u )
  {
    v20 = (const QNetworkCookie *)&v7[2 * v7[2] + 4];
    v29 = (int *)QListData::detach((QListData *)&ptr, v7[1]);
    v27 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 3) + 16);
    if ( v27 != (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16) )
    {
      v21 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16);
      do
      {
        QNetworkCookie::QNetworkCookie(v21, v20);
        v21 = (QNetworkCookie *)((char *)v21 + 8);
        v20 = (const QNetworkCookie *)((char *)v20 + 8);
      }
      while ( v27 != v21 );
    }
    v22 = QtPrivate::RefCount::deref((QtPrivate::RefCount *)v29);
    v8 = (char *)ptr;
    if ( !v22 )
    {
      v23 = (QNetworkCookie *)&v29[2 * v29[3] + 4];
      v24 = (__int64)&v29[2 * v29[2] + 4];
      while ( (QNetworkCookie *)v24 != v23 )
      {
        v23 = (QNetworkCookie *)((char *)v23 - 8);
        QNetworkCookie::~QNetworkCookie(v23);
      }
      QListData::dispose(v29);
      v8 = (char *)ptr;
    }
  }
  QNetworkCookie::operator=(&v8[8 * *((int *)v8 + 2) + 16 + 8 * v9], v28);
  v3 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
LABEL_14:
  if ( v25 == v3 )
    QList<QNetworkCookie>::append((QListData *)&ptr);
LABEL_16:
  v11 = QMetaTypeId<QList<QNetworkCookie>>::qt_metatype_id();
  QVariant::QVariant((QVariant *)v36, v11, &ptr, 0);
  QNetworkRequest::setHeader(v31, 4, v36);
  QVariant::~QVariant((QVariant *)v36);
  if ( *(_DWORD *)(*((_QWORD *)this + 22) + 4LL) )
  {
    v34 = QArrayData::shared_null;
    v35 = QArrayData::shared_null;
    QUrl::toPercentEncoding(
      (QUrl *)&v33,
      (vpnSession *)((char *)this + 176),
      (const QByteArray *)&v35,
      (const QByteArray *)&v34);
    QByteArray::QByteArray((QByteArray *)v36, "password=", -1);
    v32 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)v36, (const QByteArray *)&v33);
    QtPrivate::RefCount::ref(v32);
    QByteArray::~QByteArray(v36);
    QByteArray::~QByteArray(&v33);
    QByteArray::~QByteArray(&v35);
    QByteArray::~QByteArray(&v34);
    QVariant::QVariant((QVariant *)v36, "application/x-www-form-urlencoded");
    QNetworkRequest::setHeader(v31, 0, v36);
    QVariant::~QVariant((QVariant *)v36);
    v12 = QNetworkAccessManager::post(
            *((QNetworkAccessManager **)this + 30),
            (const QNetworkRequest *)v31,
            (const QByteArray *)&v32);
    *((_QWORD *)this + 31) = v12;
    if ( v12 )
    {
      v36[0] = v32;
      QtPrivate::RefCount::ref(v32);
      vpnSession::printRequest((__int64)this, *((QNetworkReply **)this + 31), (__int64)v36);
      QByteArray::~QByteArray(v36);
    }
    QByteArray::~QByteArray(&v32);
LABEL_20:
    if ( *((_QWORD *)this + 31) )
    {
      v13 = (QTimer *)operator new(0x20u);
      QTimer::QTimer(v13, *((QObject **)this + 31));
      QTimer::setInterval(v13, *((_DWORD *)this + 54));
      *((_BYTE *)v13 + 28) |= 1u;
      QObject::connect(&v35, v13, "2timeout()", this, "1onHttpTransactionTimeout()", 0);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v35);
      QTimer::start(v13);
      QObject::connect(v36, this, "2destroyed(QObject*)", *((_QWORD *)this + 31), "1deleteLater()", 0);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)v36);
      LODWORD(v35) = 1;
      v14 = *((QObject **)this + 31);
      v15 = QMetaTypeIdQObject<vpnSession::transactionType,16>::qt_metatype_id();
      QVariant::QVariant((QVariant *)v36, v15, &v35, 0);
      QObject::setProperty(v14, "transactionType", (const QVariant *)v36);
      QVariant::~QVariant((QVariant *)v36);
      (*(void (__fastcall **)(_QWORD, __int64))(**((_QWORD **)this + 31) + 224LL))(*((_QWORD *)this + 31), 0x100000);
      _InterlockedExchange((volatile __int32 *)this + 6, 7);
      vpnSession::stateUpdated(this);
    }
  }
  else
  {
    v16 = (QNetworkReply *)QNetworkAccessManager::get(
                             *((QNetworkAccessManager **)this + 30),
                             (const QNetworkRequest *)v31);
    *((_QWORD *)this + 31) = v16;
    if ( v16 )
    {
      v36[0] = (QtPrivate::RefCount *)QArrayData::shared_null;
      vpnSession::printRequest((__int64)this, v16, (__int64)v36);
      QByteArray::~QByteArray(v36);
      goto LABEL_20;
    }
  }
  QList<QNetworkCookie>::~QList(&ptr);
  QNetworkRequest::~QNetworkRequest((QNetworkRequest *)v31);
}
