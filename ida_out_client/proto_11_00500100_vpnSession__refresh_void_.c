// EA 0x500100 vpnSession::refresh(void)
void __fastcall vpnSession::refresh(vpnSession *this)
{
  int *v2; // r14
  int v3; // edx
  int v4; // ebx
  int v5; // ecx
  unsigned __int16 v6; // bx
  int v7; // r14d
  signed __int32 v8; // et0
  volatile signed __int32 *v9; // rdi
  _DWORD *v10; // rdx
  char *v11; // rcx
  __int64 v12; // r15
  int v13; // eax
  int v14; // eax
  QNetworkReply *v15; // rax
  QTimer *v16; // r13
  QObject *v17; // r13
  int v18; // eax
  __int64 v19; // rbx
  __int64 v20; // r12
  void *v21; // rdi
  char *v22; // rbx
  char *v23; // r12
  void *v24; // rdi
  _DWORD *v25; // rax
  __int64 v26; // rax
  __int64 v27; // rdx
  const QNetworkCookie *v28; // r13
  QNetworkCookie *v29; // rbx
  char v30; // al
  QNetworkCookie *v31; // r13
  __int64 v32; // rbx
  int v33; // [rsp+0h] [rbp-B8h]
  QNetworkCookie *v34; // [rsp+0h] [rbp-B8h]
  int *v35; // [rsp+20h] [rbp-98h]
  void *ptr; // [rsp+38h] [rbp-80h] BYREF
  _BYTE v37[8]; // [rsp+40h] [rbp-78h] BYREF
  _DWORD *v38; // [rsp+48h] [rbp-70h] BYREF
  volatile signed __int32 *v39; // [rsp+50h] [rbp-68h] BYREF
  __int64 v40; // [rsp+58h] [rbp-60h] BYREF
  _QWORD v41[11]; // [rsp+60h] [rbp-58h] BYREF

  v2 = *((int **)this + 46);
  *((_QWORD *)this + 46) = QListData::shared_null;
  if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v2) )
  {
    v19 = (__int64)&v2[2 * v2[3] + 4];
    v20 = (__int64)&v2[2 * v2[2] + 4];
    while ( v20 != v19 )
    {
      v21 = *(void **)(v19 - 8);
      v19 -= 8;
      if ( v21 )
        operator delete(v21);
    }
    QListData::dispose(v2);
    if ( (unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)QListData::shared_null) )
      goto LABEL_3;
    goto LABEL_26;
  }
  if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)QListData::shared_null) )
  {
LABEL_26:
    v22 = (char *)&unk_B19670 + 8 * unk_B1966C;
    v23 = (char *)&unk_B19670 + 8 * unk_B19668;
    while ( v23 != v22 )
    {
      v24 = *((void **)v22 - 1);
      v22 -= 8;
      if ( v24 )
        operator delete(v24);
    }
    QListData::dispose(QListData::shared_null);
  }
LABEL_3:
  certificateStoragesThread::globalInstance((certificateStoragesThread *)QListData::shared_null);
  if ( (unsigned __int8)certificateStoragesThread::isCSPBasedStorage((certificateStoragesThread *)QListData::shared_null) )
  {
    v41[0] = QListData::shared_null;
    v27 = QSslConfiguration::msspiIssuerList;
    QSslConfiguration::msspiIssuerList = QListData::shared_null;
    v40 = v27;
    QList<QByteArray>::~QList(&v40);
    QList<QByteArray>::~QList(v41);
  }
  v41[0] = QString::fromAscii_helper((QString *)"/ng_refresh_tunnel_session", (const char *)0x1A, v3);
  createRequestWithReplacedHostname(v37, (char *)this + 88, v41, (char *)this + 96);
  QString::~QString(v41);
  QNetworkAccessManager::clearConnectionCache(*((QNetworkAccessManager **)this + 30));
  QNetworkRequest::setSslConfiguration((QNetworkRequest *)v37, (vpnSession *)((char *)this + 112));
  QNetworkRequest::header((QVariant *)v41);
  QtPrivate::QVariantValueHelper<QList<QNetworkCookie>>::metaType(&ptr, v41);
  QVariant::~QVariant((QVariant *)v41);
  QNetworkCookie::value((QNetworkCookie *)&v38);
  v4 = v38[1];
  QByteArray::~QByteArray(&v38);
  if ( !v4 )
  {
    v41[0] = 2;
    v41[1] = 0;
    v41[2] = 0;
    v41[3] = "default";
    QMessageLogger::critical((QMessageLogger *)&v38);
    v25 = v38;
    if ( (int)v38[10] > 1 )
      v38[18] |= 1u;
    *((_BYTE *)v25 + 32) = 0;
    QString::QString((QString *)&v40, "  Vx%1 ");
    QString::arg(&v39, &v40, this, 16, 16, 48);
    v26 = QDebug::operator<<(&v38, &v39);
    QDebug::operator<<(v26, "No authentication cookie present in vpn session refresh");
    QString::~QString(&v39);
    QString::~QString(&v40);
    QDebug::~QDebug((QDebug *)&v38);
    goto LABEL_18;
  }
  v5 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
  if ( v5 <= 0 )
  {
    v7 = 0;
    goto LABEL_16;
  }
  v6 = 0;
  v7 = 0;
  while ( 1 )
  {
    v12 = v6;
    QNetworkCookie::name((QNetworkCookie *)&v39);
    v13 = qstrcmp((const QByteArray *)&v39, "nginxauth");
    v9 = v39;
    if ( !*v39 )
      break;
    if ( *v39 != -1 )
    {
      v8 = _InterlockedSub(v39, 1u);
      v9 = v39;
      if ( !v8 )
        break;
    }
    v10 = ptr;
    v11 = (char *)ptr;
    if ( !v13 )
      goto LABEL_14;
LABEL_11:
    v7 = ++v6;
    v5 = v10[3] - v10[2];
    if ( v6 >= v5 )
      goto LABEL_16;
  }
  v33 = v13;
  QArrayData::deallocate(v9, 1, 8);
  v10 = ptr;
  v11 = (char *)ptr;
  if ( v33 )
    goto LABEL_11;
LABEL_14:
  if ( *v10 > 1u )
  {
    v28 = (const QNetworkCookie *)&v10[2 * v10[2] + 4];
    v35 = (int *)QListData::detach((QListData *)&ptr, v10[1]);
    v34 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 3) + 16);
    if ( v34 != (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16) )
    {
      v29 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16);
      do
      {
        QNetworkCookie::QNetworkCookie(v29, v28);
        v29 = (QNetworkCookie *)((char *)v29 + 8);
        v28 = (const QNetworkCookie *)((char *)v28 + 8);
      }
      while ( v34 != v29 );
    }
    v30 = QtPrivate::RefCount::deref((QtPrivate::RefCount *)v35);
    v11 = (char *)ptr;
    if ( !v30 )
    {
      v31 = (QNetworkCookie *)&v35[2 * v35[3] + 4];
      v32 = (__int64)&v35[2 * v35[2] + 4];
      while ( (QNetworkCookie *)v32 != v31 )
      {
        v31 = (QNetworkCookie *)((char *)v31 - 8);
        QNetworkCookie::~QNetworkCookie(v31);
      }
      QListData::dispose(v35);
      v11 = (char *)ptr;
    }
  }
  QNetworkCookie::operator=(&v11[8 * *((int *)v11 + 2) + 16 + 8 * v12], (char *)this + 256);
  v5 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
LABEL_16:
  if ( v7 == v5 )
    QList<QNetworkCookie>::append((QListData *)&ptr);
LABEL_18:
  v14 = QMetaTypeId<QList<QNetworkCookie>>::qt_metatype_id();
  QVariant::QVariant((QVariant *)v41, v14, &ptr, 0);
  QNetworkRequest::setHeader(v37, 4, v41);
  QVariant::~QVariant((QVariant *)v41);
  v15 = (QNetworkReply *)QNetworkAccessManager::get(
                           *((QNetworkAccessManager **)this + 30),
                           (const QNetworkRequest *)v37);
  *((_QWORD *)this + 31) = v15;
  if ( v15 )
  {
    v41[0] = QArrayData::shared_null;
    vpnSession::printRequest((__int64)this, v15, (__int64)v41);
    QByteArray::~QByteArray(v41);
    v16 = (QTimer *)operator new(0x20u);
    QTimer::QTimer(v16, *((QObject **)this + 31));
    QTimer::setInterval(v16, *((_DWORD *)this + 54));
    *((_BYTE *)v16 + 28) |= 1u;
    QObject::connect(&v40, v16, "2timeout()", this, "1onHttpTransactionTimeout()", 0);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v40);
    QTimer::start(v16);
    QObject::connect(v41, this, "2destroyed(QObject*)", *((_QWORD *)this + 31), "1deleteLater()", 0);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)v41);
    LODWORD(v40) = 3;
    v17 = *((QObject **)this + 31);
    v18 = QMetaTypeIdQObject<vpnSession::transactionType,16>::qt_metatype_id();
    QVariant::QVariant((QVariant *)v41, v18, &v40, 0);
    QObject::setProperty(v17, "transactionType", (const QVariant *)v41);
    QVariant::~QVariant((QVariant *)v41);
    (*(void (__fastcall **)(_QWORD, __int64))(**((_QWORD **)this + 31) + 224LL))(*((_QWORD *)this + 31), 0x100000);
    _InterlockedExchange((volatile __int32 *)this + 6, 13);
    vpnSession::stateUpdated(this);
  }
  QList<QNetworkCookie>::~QList(&ptr);
  QNetworkRequest::~QNetworkRequest((QNetworkRequest *)v37);
}
