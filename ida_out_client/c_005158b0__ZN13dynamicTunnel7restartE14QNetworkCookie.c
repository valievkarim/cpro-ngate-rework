// EA 0x5158b0 _ZN13dynamicTunnel7restartE14QNetworkCookie
void __fastcall dynamicTunnel::restart(__int64 a1, __int64 a2)
{
  _DWORD *v3; // rax
  __int64 v4; // rax
  QWebSocket *v5; // rdi
  int v6; // eax
  const char *v7; // r8
  QObject *v8; // rdi
  QObject *v9; // rbx
  __int64 v10; // rsi
  __int64 v11; // rax
  __int64 v12; // rsi
  __int64 v13; // rax
  __int64 v14; // rsi
  __int64 v15; // rax
  __int64 v16; // rsi
  __int64 v17; // rax
  __int64 v18; // rsi
  __int64 v19; // rax
  int v20; // edx
  int v21; // ecx
  __int64 v22; // rbx
  signed __int32 v23; // et0
  __int64 v24; // rdi
  _DWORD *v25; // rdx
  char *v26; // rcx
  int v27; // r14d
  int v28; // eax
  int v29; // eax
  char *v30; // rax
  QWebSocket *v31; // rbx
  int v32; // ebx
  __int64 (__fastcall **v33)(); // rdi
  int v34; // ebx
  _BOOL4 v35; // r13d
  void **v36; // r8
  int *v37; // rbp
  signed __int32 v38; // et0
  QNetworkProxy *v39; // r12
  __int64 v40; // rbx
  _DWORD *v41; // rax
  __int64 v42; // rax
  __int64 v43; // rsi
  __int64 v44; // rax
  __int64 v45; // rsi
  __int64 v46; // rax
  __int64 v47; // rbx
  QNetworkCookie *v48; // r14
  char v49; // al
  __int64 v50; // rdx
  QNetworkCookie *v51; // rbx
  __int64 v52; // r14
  int v53; // [rsp+0h] [rbp-F8h]
  int v55; // [rsp+10h] [rbp-E8h]
  const QNetworkCookie *v56; // [rsp+10h] [rbp-E8h]
  __int64 v57; // [rsp+10h] [rbp-E8h]
  QNetworkCookie *v58; // [rsp+38h] [rbp-C0h]
  int *v59; // [rsp+40h] [rbp-B8h]
  void *v60; // [rsp+58h] [rbp-A0h] BYREF
  _BYTE v61[8]; // [rsp+60h] [rbp-98h] BYREF
  void *ptr; // [rsp+68h] [rbp-90h] BYREF
  _BYTE v63[8]; // [rsp+70h] [rbp-88h] BYREF
  _BYTE v64[8]; // [rsp+78h] [rbp-80h] BYREF
  _DWORD *v65; // [rsp+80h] [rbp-78h] BYREF
  _DWORD *v66; // [rsp+88h] [rbp-70h] BYREF
  __int64 (__fastcall *v67)(); // [rsp+90h] [rbp-68h] BYREF
  __int64 v68; // [rsp+98h] [rbp-60h]
  __int64 v69; // [rsp+A0h] [rbp-58h] BYREF
  __int64 v70; // [rsp+A8h] [rbp-50h]
  __int64 v71; // [rsp+B0h] [rbp-48h]
  char *v72; // [rsp+B8h] [rbp-40h]

  v69 = 2;
  v70 = 0;
  v71 = 0;
  v72 = "default";
  QMessageLogger::debug((QMessageLogger *)&v65);
  v3 = v65;
  if ( (int)v65[10] > 1 )
    v65[18] |= 1u;
  *((_BYTE *)v3 + 32) = 0;
  QString::QString((QString *)&v67, " DTx%1 ");
  QString::arg(&v66, &v67, a1, 16, 16, 48);
  v4 = QDebug::operator<<(&v65, &v66);
  QDebug::operator<<(v4, "Restarting dynamic tunnel");
  QString::~QString(&v66);
  QString::~QString(&v67);
  QDebug::~QDebug((QDebug *)&v65);
  v5 = *(QWebSocket **)(a1 + 200);
  *(_BYTE *)(a1 + 320) = 0;
  if ( v5 )
  {
    v6 = QWebSocket::state(v5);
    v8 = *(QObject **)(a1 + 200);
    if ( v6 == 3 )
    {
      QObject::disconnect(v8, nullptr, nullptr, nullptr, v7);
      v43 = *(_QWORD *)(a1 + 200);
      v68 = 0;
      v69 = (__int64)QObject::deleteLater;
      v67 = (__int64 (__fastcall *)())QWebSocket::disconnected;
      v70 = 0;
      v44 = operator new(0x20u);
      *(_DWORD *)v44 = 1;
      *(_QWORD *)(v44 + 8) = &QtPrivate::QSlotObject<void (QObject::*)(void),QtPrivate::List<>,void>::impl;
      *(_QWORD *)(v44 + 16) = v69;
      *(_QWORD *)(v44 + 24) = v70;
      QObject::connectImpl(&v66, v43, &v67, v43, &v69, v44, 0, 0, &QWebSocket::staticMetaObject);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v66);
      v45 = *(_QWORD *)(a1 + 200);
      v69 = (__int64)QObject::deleteLater;
      v67 = QWebSocket::error;
      v68 = 0;
      v70 = 0;
      v46 = operator new(0x20u);
      *(_DWORD *)v46 = 1;
      *(_QWORD *)(v46 + 8) = &QtPrivate::QSlotObject<void (QObject::*)(void),QtPrivate::List<>,void>::impl;
      *(_QWORD *)(v46 + 16) = v69;
      *(_QWORD *)(v46 + 24) = v70;
      QObject::connectImpl(&v66, v45, &v67, v45, &v69, v46, 0, 0, &QWebSocket::staticMetaObject);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v66);
      v47 = *(_QWORD *)(a1 + 200);
      QString::QString((QString *)&v69, "Tunnel restart");
      QWebSocket::close(v47, 1000, &v69);
      QString::~QString(&v69);
      *(_QWORD *)(a1 + 200) = 0;
    }
    else
    {
      if ( v8 )
        (*(void (__fastcall **)(QObject *))(*(_QWORD *)v8 + 32LL))(v8);
      *(_QWORD *)(a1 + 200) = 0;
    }
  }
  v69 = (__int64)QArrayData::shared_null;
  v9 = (QObject *)operator new(0x10u);
  QWebSocket::QWebSocket(v9);
  *(_QWORD *)(a1 + 200) = v9;
  QString::~QString(&v69);
  v10 = *(_QWORD *)(a1 + 200);
  v68 = 0;
  v67 = QWebSocket::error;
  v69 = (__int64)dynamicTunnel::onWsConnectionError;
  v70 = 0;
  v11 = operator new(0x20u);
  *(_DWORD *)v11 = 1;
  *(_QWORD *)(v11 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(QAbstractSocket::SocketError),QtPrivate::List<QAbstractSocket::SocketError>,void>::impl;
  *(_QWORD *)(v11 + 16) = v69;
  *(_QWORD *)(v11 + 24) = v70;
  QObject::connectImpl(&v66, v10, &v67, a1, &v69, v11, 0, 0, &QWebSocket::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v66);
  v12 = *(_QWORD *)(a1 + 200);
  v68 = 0;
  v67 = (__int64 (__fastcall *)())QWebSocket::connected;
  v69 = (__int64)dynamicTunnel::onWsConnected;
  v70 = 0;
  v13 = operator new(0x20u);
  *(_DWORD *)v13 = 1;
  *(_QWORD *)(v13 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(void),QtPrivate::List<>,void>::impl;
  *(_QWORD *)(v13 + 16) = v69;
  *(_QWORD *)(v13 + 24) = v70;
  QObject::connectImpl(&v66, v12, &v67, a1, &v69, v13, 0, 0, &QWebSocket::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v66);
  v14 = *(_QWORD *)(a1 + 200);
  v68 = 0;
  v67 = QWebSocket::sslErrors;
  v69 = (__int64)dynamicTunnel::onWsSslErrors;
  v70 = 0;
  v15 = operator new(0x20u);
  *(_DWORD *)v15 = 1;
  *(_QWORD *)(v15 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(QList<QSslError> const&),QtPrivate::List<QList<QSslError> const&>,void>::impl;
  *(_QWORD *)(v15 + 16) = v69;
  *(_QWORD *)(v15 + 24) = v70;
  QObject::connectImpl(&v66, v14, &v67, a1, &v69, v15, 0, 0, &QWebSocket::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v66);
  v16 = *(_QWORD *)(a1 + 200);
  v68 = 0;
  v67 = (__int64 (__fastcall *)())QWebSocket::binaryMessageReceived;
  v69 = (__int64)dynamicTunnel::onReceivedPktFromWS;
  v70 = 0;
  v17 = operator new(0x20u);
  *(_DWORD *)v17 = 1;
  *(_QWORD *)(v17 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(QByteArray),QtPrivate::List<QByteArray const&>,void>::impl;
  *(_QWORD *)(v17 + 16) = v69;
  *(_QWORD *)(v17 + 24) = v70;
  QObject::connectImpl(&v66, v16, &v67, a1, &v69, v17, 0, 0, &QWebSocket::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v66);
  v18 = *(_QWORD *)(a1 + 200);
  v68 = 0;
  v67 = (__int64 (__fastcall *)())QWebSocket::pong;
  v69 = (__int64)dynamicTunnel::onReceivedPongFromWS;
  v70 = 0;
  v19 = operator new(0x20u);
  *(_DWORD *)v19 = 1;
  *(_QWORD *)(v19 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(unsigned long long,QByteArray const&),QtPrivate::List<unsigned long long,QByteArray const&>,void>::impl;
  *(_QWORD *)(v19 + 16) = v69;
  *(_QWORD *)(v19 + 24) = v70;
  QObject::connectImpl(&v66, v18, &v67, a1, &v69, v19, 0, 0, &QWebSocket::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v66);
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)&v69, a1 + 128, v20);
  QUrl::QUrl(v64, &v69, 0);
  QString::~QString(&v69);
  v69 = (__int64)QArrayData::shared_null;
  createRequestWithReplacedHostname(v63, v64, &v69, a1 + 160);
  QString::~QString(&v69);
  QNetworkCookie::operator=(a1 + 112, a2);
  QNetworkRequest::header((QVariant *)&v69);
  QtPrivate::QVariantValueHelper<QList<QNetworkCookie>>::metaType(&ptr, &v69);
  QVariant::~QVariant((QVariant *)&v69);
  QNetworkCookie::value((QNetworkCookie *)&v65);
  LODWORD(v9) = v65[1];
  QByteArray::~QByteArray(&v65);
  if ( !(_DWORD)v9 )
  {
    v69 = 2;
    v70 = 0;
    v71 = 0;
    v72 = "default";
    QMessageLogger::critical((QMessageLogger *)&v65);
    v41 = v65;
    if ( (int)v65[10] > 1 )
      v65[18] |= 1u;
    *((_BYTE *)v41 + 32) = 0;
    QString::QString((QString *)&v67, " DTx%1 ");
    QString::arg(&v66, &v67, a1, 16, 16, 48);
    v42 = QDebug::operator<<(&v65, &v66);
    QDebug::operator<<(v42, "No authentication cookie present in dynamic tunnel operation");
    QString::~QString(&v66);
    QString::~QString(&v67);
    QDebug::~QDebug((QDebug *)&v65);
    goto LABEL_21;
  }
  v21 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
  if ( v21 <= 0 )
  {
    v53 = 0;
    goto LABEL_19;
  }
  v22 = 0;
  while ( 1 )
  {
    v53 = v22;
    v27 = v22;
    QNetworkCookie::name((QNetworkCookie *)&v69);
    v28 = qstrcmp((const QByteArray *)&v69, "nginxauth");
    v24 = v69;
    if ( !*(_DWORD *)v69 )
      break;
    if ( *(_DWORD *)v69 != -1 )
    {
      v23 = _InterlockedSub((volatile signed __int32 *)v69, 1u);
      v24 = v69;
      if ( !v23 )
        break;
    }
    v25 = ptr;
    v26 = (char *)ptr;
    if ( !v28 )
      goto LABEL_17;
LABEL_14:
    ++v22;
    v53 = v27 + 1;
    v21 = v25[3] - v25[2];
    if ( v21 <= (int)v22 )
      goto LABEL_19;
  }
  v55 = v28;
  QArrayData::deallocate(v24, 1, 8);
  v25 = ptr;
  v26 = (char *)ptr;
  if ( v55 )
    goto LABEL_14;
LABEL_17:
  if ( *v25 > 1u )
  {
    v56 = (const QNetworkCookie *)&v25[2 * v25[2] + 4];
    v59 = (int *)QListData::detach((QListData *)&ptr, v25[1]);
    v58 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 3) + 16);
    if ( v58 != (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16) )
    {
      v48 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16);
      do
      {
        QNetworkCookie::QNetworkCookie(v48, v56);
        v56 = (const QNetworkCookie *)((char *)v56 + 8);
        v48 = (QNetworkCookie *)((char *)v48 + 8);
      }
      while ( v58 != v48 );
    }
    v49 = QtPrivate::RefCount::deref((QtPrivate::RefCount *)v59);
    v26 = (char *)ptr;
    if ( !v49 )
    {
      v50 = v59[2];
      if ( &v59[2 * v59[3] + 4] != &v59[2 * v50 + 4] )
      {
        v57 = v22;
        v51 = (QNetworkCookie *)&v59[2 * v59[3] + 4];
        v52 = (__int64)&v59[2 * v50 + 4];
        do
        {
          v51 = (QNetworkCookie *)((char *)v51 - 8);
          QNetworkCookie::~QNetworkCookie(v51);
        }
        while ( (QNetworkCookie *)v52 != v51 );
        v22 = v57;
      }
      QListData::dispose(v59);
      v26 = (char *)ptr;
    }
  }
  QNetworkCookie::operator=(&v26[8 * *((int *)v26 + 2) + 16 + 8 * v22], a1 + 112);
  v21 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
LABEL_19:
  if ( v53 == v21 )
    QList<QNetworkCookie>::append((QListData *)&ptr);
LABEL_21:
  v29 = QMetaTypeId<QList<QNetworkCookie>>::qt_metatype_id();
  QVariant::QVariant((QVariant *)&v69, v29, &ptr, 0);
  QNetworkRequest::setHeader(v63, 4, &v69);
  QVariant::~QVariant((QVariant *)&v69);
  QNetworkRequest::url((QNetworkRequest *)&v69);
  QNetworkProxyQuery::QNetworkProxyQuery(v61, &v69, 101);
  QUrl::~QUrl((QUrl *)&v69);
  QNetworkProxyFactory::proxyForQuery((QNetworkProxyFactory *)&v60, (const QNetworkProxyQuery *)v61);
  v30 = (char *)v60;
  v31 = *(QWebSocket **)(a1 + 200);
  if ( *((_DWORD *)v60 + 3) == *((_DWORD *)v60 + 2) )
  {
    v66 = QArrayData::shared_null;
    v67 = (__int64 (__fastcall *)())QArrayData::shared_null;
    v69 = (__int64)QArrayData::shared_null;
    QNetworkProxy::QNetworkProxy(&v65, 2, &v69, 0, &v67, &v66);
    QWebSocket::setProxy(v31, (const QNetworkProxy *)&v65);
    QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v65);
    QString::~QString(&v69);
    QString::~QString(&v67);
    QString::~QString(&v66);
  }
  else
  {
    if ( *(_DWORD *)v60 > 1u )
    {
      QList<QNetworkProxy>::detach_helper(&v60, *((unsigned int *)v60 + 1));
      v30 = (char *)v60;
    }
    QWebSocket::setProxy(v31, (const QNetworkProxy *)&v30[8 * *((int *)v30 + 2) + 16]);
  }
  QWebSocket::proxy((QWebSocket *)&v69);
  v32 = QNetworkProxy::type((QNetworkProxy *)&v69);
  QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v69);
  if ( v32 )
  {
    if ( v32 != 2 )
    {
      QWebSocket::proxy((QWebSocket *)&v69);
      QNetworkProxy::hostName((QNetworkProxy *)&v67);
      v33 = &v67;
      v34 = *((_DWORD *)v67 + 1);
      goto LABEL_28;
    }
    v35 = 0;
  }
  else
  {
    QNetworkProxy::applicationProxy((QNetworkProxy *)&v69);
    QNetworkProxy::hostName((QNetworkProxy *)&v66);
    v33 = (__int64 (__fastcall **)())&v66;
    v34 = v66[1];
LABEL_28:
    QString::~QString(v33);
    QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v69);
    v35 = v34 != 0;
  }
  QNetworkRequest::QNetworkRequest((QNetworkRequest *)&v69, (const QNetworkRequest *)v63);
  dynamicTunnel::printWsPeerRequest(a1, (const QByteArray *)&v69, v35);
  QNetworkRequest::~QNetworkRequest((QNetworkRequest *)&v69);
  QWebSocket::setSslConfiguration(*(QWebSocket **)(a1 + 200), (const QSslConfiguration *)(a1 + 104));
  QWebSocket::open(*(QWebSocket **)(a1 + 200), (const QNetworkRequest *)v63);
  QTimer::setInterval(*(QTimer **)(a1 + 256), *(_DWORD *)(a1 + 244));
  QTimer::start(*(QTimer **)(a1 + 256));
  ++*(_QWORD *)(a1 + 64);
  _InterlockedExchange((volatile __int32 *)(a1 + 40), 6);
  QMetaObject::activate((QMetaObject *)a1, (QObject *)&tunnel::staticMetaObject, nullptr, 0, v36);
  v37 = (int *)v60;
  if ( !*(_DWORD *)v60
    || *(_DWORD *)v60 != -1 && (v38 = _InterlockedSub((volatile signed __int32 *)v60, 1u), v37 = (int *)v60, !v38) )
  {
    v39 = (QNetworkProxy *)&v37[2 * v37[3] + 4];
    v40 = (__int64)&v37[2 * v37[2] + 4];
    while ( (QNetworkProxy *)v40 != v39 )
    {
      v39 = (QNetworkProxy *)((char *)v39 - 8);
      QNetworkProxy::~QNetworkProxy(v39);
    }
    QListData::dispose(v37);
  }
  QNetworkProxyQuery::~QNetworkProxyQuery((QNetworkProxyQuery *)v61);
  QList<QNetworkCookie>::~QList(&ptr);
  QNetworkRequest::~QNetworkRequest((QNetworkRequest *)v63);
  QUrl::~QUrl((QUrl *)v64);
}
