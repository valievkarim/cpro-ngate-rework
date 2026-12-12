// EA 0x514c40 _ZN13dynamicTunnel5startEv
void __fastcall dynamicTunnel::start(dynamicTunnel *this)
{
  _DWORD *v2; // rax
  __int64 v3; // rax
  QObject *v4; // r15
  __int64 v5; // r15
  __int64 v6; // rax
  __int64 v7; // r15
  __int64 v8; // rax
  __int64 v9; // r15
  __int64 v10; // rax
  __int64 v11; // r15
  __int64 v12; // rax
  __int64 v13; // r15
  __int64 v14; // rax
  int v15; // edx
  int v16; // ebx
  int v17; // edx
  __int64 v18; // rbx
  int v19; // eax
  char *v20; // rax
  QWebSocket *v21; // rbx
  int v22; // ebx
  __int64 (__fastcall **v23)(); // rdi
  int v24; // ebx
  _BOOL4 v25; // r13d
  void **v26; // r8
  int *v27; // rbp
  signed __int32 v28; // et0
  QNetworkProxy *v29; // r12
  __int64 v30; // rbx
  _DWORD *v31; // rax
  __int64 v32; // rax
  _DWORD *v33; // rax
  __int64 v34; // rax
  QNetworkCookie *v35; // r15
  __int64 v36; // rdx
  QNetworkCookie *v37; // rbx
  __int64 v38; // r15
  int v39; // [rsp+8h] [rbp-100h]
  int v40; // [rsp+10h] [rbp-F8h]
  const QNetworkCookie *v41; // [rsp+10h] [rbp-F8h]
  __int64 v42; // [rsp+10h] [rbp-F8h]
  volatile __int32 *v43; // [rsp+30h] [rbp-D8h]
  QNetworkCookie *v44; // [rsp+48h] [rbp-C0h]
  int *v45; // [rsp+50h] [rbp-B8h]
  void *v46; // [rsp+68h] [rbp-A0h] BYREF
  _BYTE v47[8]; // [rsp+70h] [rbp-98h] BYREF
  void *ptr; // [rsp+78h] [rbp-90h] BYREF
  _BYTE v49[8]; // [rsp+80h] [rbp-88h] BYREF
  _BYTE v50[8]; // [rsp+88h] [rbp-80h] BYREF
  _DWORD *v51; // [rsp+90h] [rbp-78h] BYREF
  _DWORD *v52; // [rsp+98h] [rbp-70h] BYREF
  __int64 (__fastcall *v53)(); // [rsp+A0h] [rbp-68h] BYREF
  __int64 v54; // [rsp+A8h] [rbp-60h]
  __int64 v55; // [rsp+B0h] [rbp-58h] BYREF
  __int64 v56; // [rsp+B8h] [rbp-50h]
  __int64 v57; // [rsp+C0h] [rbp-48h]
  char *v58; // [rsp+C8h] [rbp-40h]

  v58 = "default";
  v55 = 2;
  v56 = 0;
  v57 = 0;
  QMessageLogger::debug((QMessageLogger *)&v51);
  v2 = v51;
  if ( (int)v51[10] > 1 )
    v51[18] |= 1u;
  *((_BYTE *)v2 + 32) = 0;
  QString::QString((QString *)&v53, " DTx%1 ");
  QString::arg(&v52, &v53, this, 16, 16, 48);
  v3 = QDebug::operator<<(&v51, &v52);
  QDebug::operator<<(v3, "Starting dynamic tunnel");
  QString::~QString(&v52);
  QString::~QString(&v53);
  QDebug::~QDebug((QDebug *)&v51);
  *((_BYTE *)this + 320) = 0;
  v43 = (volatile __int32 *)((char *)this + 40);
  if ( *((_DWORD *)this + 10) <= 1u )
  {
    v55 = (__int64)QArrayData::shared_null;
    v4 = (QObject *)operator new(0x10u);
    QWebSocket::QWebSocket(v4);
    *((_QWORD *)this + 25) = v4;
    QString::~QString(&v55);
    v54 = 0;
    v56 = 0;
    v5 = *((_QWORD *)this + 25);
    v53 = QWebSocket::error;
    v55 = (__int64)dynamicTunnel::onWsConnectionError;
    v6 = operator new(0x20u);
    *(_DWORD *)v6 = 1;
    *(_QWORD *)(v6 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(QAbstractSocket::SocketError),QtPrivate::List<QAbstractSocket::SocketError>,void>::impl;
    *(_QWORD *)(v6 + 16) = v55;
    *(_QWORD *)(v6 + 24) = v56;
    QObject::connectImpl(&v52, v5, &v53, this, &v55, v6, 0, 0, &QWebSocket::staticMetaObject);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v52);
    v7 = *((_QWORD *)this + 25);
    v54 = 0;
    v53 = (__int64 (__fastcall *)())QWebSocket::connected;
    v56 = 0;
    v55 = (__int64)dynamicTunnel::onWsConnected;
    v8 = operator new(0x20u);
    *(_DWORD *)v8 = 1;
    *(_QWORD *)(v8 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(void),QtPrivate::List<>,void>::impl;
    *(_QWORD *)(v8 + 16) = v55;
    *(_QWORD *)(v8 + 24) = v56;
    QObject::connectImpl(&v52, v7, &v53, this, &v55, v8, 0, 0, &QWebSocket::staticMetaObject);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v52);
    v9 = *((_QWORD *)this + 25);
    v54 = 0;
    v53 = QWebSocket::sslErrors;
    v56 = 0;
    v55 = (__int64)dynamicTunnel::onWsSslErrors;
    v10 = operator new(0x20u);
    *(_DWORD *)v10 = 1;
    *(_QWORD *)(v10 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(QList<QSslError> const&),QtPrivate::List<QList<QSslError> const&>,void>::impl;
    *(_QWORD *)(v10 + 16) = v55;
    *(_QWORD *)(v10 + 24) = v56;
    QObject::connectImpl(&v52, v9, &v53, this, &v55, v10, 0, 0, &QWebSocket::staticMetaObject);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v52);
    v11 = *((_QWORD *)this + 25);
    v54 = 0;
    v53 = (__int64 (__fastcall *)())QWebSocket::binaryMessageReceived;
    v56 = 0;
    v55 = (__int64)dynamicTunnel::onReceivedPktFromWS;
    v12 = operator new(0x20u);
    *(_DWORD *)v12 = 1;
    *(_QWORD *)(v12 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(QByteArray),QtPrivate::List<QByteArray const&>,void>::impl;
    *(_QWORD *)(v12 + 16) = v55;
    *(_QWORD *)(v12 + 24) = v56;
    QObject::connectImpl(&v52, v11, &v53, this, &v55, v12, 0, 0, &QWebSocket::staticMetaObject);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v52);
    v54 = 0;
    v56 = 0;
    v13 = *((_QWORD *)this + 25);
    v53 = (__int64 (__fastcall *)())QWebSocket::pong;
    v55 = (__int64)dynamicTunnel::onReceivedPongFromWS;
    v14 = operator new(0x20u);
    *(_DWORD *)v14 = 1;
    *(_QWORD *)(v14 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(unsigned long long,QByteArray const&),QtPrivate::List<unsigned long long,QByteArray const&>,void>::impl;
    *(_QWORD *)(v14 + 16) = v55;
    *(_QWORD *)(v14 + 24) = v56;
    QObject::connectImpl(&v52, v13, &v53, this, &v55, v14, 0, 0, &QWebSocket::staticMetaObject);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v52);
    tunnelConfig::getTunnelRemoteURI((tunnelConfig *)&v55, (__int64)this + 128, v15);
    QUrl::QUrl(v50, &v55, 0);
    QString::~QString(&v55);
    v55 = (__int64)QArrayData::shared_null;
    createRequestWithReplacedHostname(v49, v50, &v55, (char *)this + 160);
    QString::~QString(&v55);
    QNetworkRequest::header((QVariant *)&v55);
    QtPrivate::QVariantValueHelper<QList<QNetworkCookie>>::metaType(&ptr, &v55);
    QVariant::~QVariant((QVariant *)&v55);
    QNetworkCookie::value((QNetworkCookie *)&v51);
    v16 = v51[1];
    QByteArray::~QByteArray(&v51);
    if ( v16 )
    {
      v17 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
      if ( v17 <= 0 )
      {
        v39 = 0;
      }
      else
      {
        v18 = 0;
        while ( 1 )
        {
          v39 = v18;
          QNetworkCookie::name((QNetworkCookie *)&v55);
          v40 = qstrcmp((const QByteArray *)&v55, "nginxauth");
          QByteArray::~QByteArray(&v55);
          if ( !v40 )
            break;
          v39 = ++v18;
          v17 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
          if ( v17 <= (int)v18 )
            goto LABEL_11;
        }
        if ( *(_DWORD *)ptr > 1u )
        {
          v41 = (const QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16);
          v45 = (int *)QListData::detach((QListData *)&ptr, *((_DWORD *)ptr + 1));
          v44 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 3) + 16);
          if ( v44 != (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16) )
          {
            v35 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16);
            do
            {
              QNetworkCookie::QNetworkCookie(v35, v41);
              v41 = (const QNetworkCookie *)((char *)v41 + 8);
              v35 = (QNetworkCookie *)((char *)v35 + 8);
            }
            while ( v44 != v35 );
          }
          if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v45) )
          {
            v36 = v45[2];
            if ( &v45[2 * v45[3] + 4] != &v45[2 * v36 + 4] )
            {
              v42 = v18;
              v37 = (QNetworkCookie *)&v45[2 * v45[3] + 4];
              v38 = (__int64)&v45[2 * v36 + 4];
              do
              {
                v37 = (QNetworkCookie *)((char *)v37 - 8);
                QNetworkCookie::~QNetworkCookie(v37);
              }
              while ( (QNetworkCookie *)v38 != v37 );
              v18 = v42;
            }
            QListData::dispose(v45);
          }
        }
        QNetworkCookie::operator=((char *)ptr + 8 * *((int *)ptr + 2) + 8 * v18 + 16, (char *)this + 112);
        v17 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
      }
LABEL_11:
      if ( v39 == v17 )
        QList<QNetworkCookie>::append((QListData *)&ptr);
    }
    else
    {
      v55 = 2;
      v56 = 0;
      v57 = 0;
      v58 = "default";
      QMessageLogger::critical((QMessageLogger *)&v51);
      v33 = v51;
      if ( (int)v51[10] > 1 )
        v51[18] |= 1u;
      *((_BYTE *)v33 + 32) = 0;
      QString::QString((QString *)&v53, " DTx%1 ");
      QString::arg(&v52, &v53, this, 16, 16, 48);
      v34 = QDebug::operator<<(&v51, &v52);
      QDebug::operator<<(v34, "No authentication cookie present in dynamic tunnel operation");
      QString::~QString(&v52);
      QString::~QString(&v53);
      QDebug::~QDebug((QDebug *)&v51);
    }
    v19 = QMetaTypeId<QList<QNetworkCookie>>::qt_metatype_id();
    QVariant::QVariant((QVariant *)&v55, v19, &ptr, 0);
    QNetworkRequest::setHeader(v49, 4, &v55);
    QVariant::~QVariant((QVariant *)&v55);
    QNetworkRequest::url((QNetworkRequest *)&v55);
    QNetworkProxyQuery::QNetworkProxyQuery(v47, &v55, 101);
    QUrl::~QUrl((QUrl *)&v55);
    QNetworkProxyFactory::proxyForQuery((QNetworkProxyFactory *)&v46, (const QNetworkProxyQuery *)v47);
    v20 = (char *)v46;
    v21 = *((QWebSocket **)this + 25);
    if ( *((_DWORD *)v46 + 3) == *((_DWORD *)v46 + 2) )
    {
      v52 = QArrayData::shared_null;
      v53 = (__int64 (__fastcall *)())QArrayData::shared_null;
      v55 = (__int64)QArrayData::shared_null;
      QNetworkProxy::QNetworkProxy(&v51, 2, &v55, 0, &v53, &v52);
      QWebSocket::setProxy(v21, (const QNetworkProxy *)&v51);
      QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v51);
      QString::~QString(&v55);
      QString::~QString(&v53);
      QString::~QString(&v52);
    }
    else
    {
      if ( *(_DWORD *)v46 > 1u )
      {
        QList<QNetworkProxy>::detach_helper(&v46, *((unsigned int *)v46 + 1));
        v20 = (char *)v46;
      }
      QWebSocket::setProxy(v21, (const QNetworkProxy *)&v20[8 * *((int *)v20 + 2) + 16]);
    }
    QWebSocket::proxy((QWebSocket *)&v55);
    v22 = QNetworkProxy::type((QNetworkProxy *)&v55);
    QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v55);
    if ( v22 )
    {
      if ( v22 == 2 )
      {
        v25 = 0;
LABEL_21:
        QNetworkRequest::QNetworkRequest((QNetworkRequest *)&v55, (const QNetworkRequest *)v49);
        dynamicTunnel::printWsPeerRequest((__int64)this, (const QByteArray *)&v55, v25);
        QNetworkRequest::~QNetworkRequest((QNetworkRequest *)&v55);
        QWebSocket::setSslConfiguration(*((QWebSocket **)this + 25), (dynamicTunnel *)((char *)this + 104));
        QWebSocket::open(*((QWebSocket **)this + 25), (const QNetworkRequest *)v49);
        QTimer::setInterval(*((QTimer **)this + 32), *((_DWORD *)this + 61));
        QTimer::start(*((QTimer **)this + 32));
        ++*((_QWORD *)this + 8);
        _InterlockedExchange(v43, 2);
        QMetaObject::activate(this, (QObject *)&tunnel::staticMetaObject, nullptr, 0, v26);
        v27 = (int *)v46;
        if ( !*(_DWORD *)v46
          || *(_DWORD *)v46 != -1 && (v28 = _InterlockedSub((volatile signed __int32 *)v46, 1u), v27 = (int *)v46, !v28) )
        {
          v29 = (QNetworkProxy *)&v27[2 * v27[3] + 4];
          v30 = (__int64)&v27[2 * v27[2] + 4];
          while ( (QNetworkProxy *)v30 != v29 )
          {
            v29 = (QNetworkProxy *)((char *)v29 - 8);
            QNetworkProxy::~QNetworkProxy(v29);
          }
          QListData::dispose(v27);
        }
        QNetworkProxyQuery::~QNetworkProxyQuery((QNetworkProxyQuery *)v47);
        QList<QNetworkCookie>::~QList(&ptr);
        QNetworkRequest::~QNetworkRequest((QNetworkRequest *)v49);
        QUrl::~QUrl((QUrl *)v50);
        return;
      }
      QWebSocket::proxy((QWebSocket *)&v55);
      QNetworkProxy::hostName((QNetworkProxy *)&v53);
      v23 = &v53;
      v24 = *((_DWORD *)v53 + 1);
    }
    else
    {
      QNetworkProxy::applicationProxy((QNetworkProxy *)&v55);
      QNetworkProxy::hostName((QNetworkProxy *)&v52);
      v23 = (__int64 (__fastcall **)())&v52;
      v24 = v52[1];
    }
    QString::~QString(v23);
    QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v55);
    v25 = v24 != 0;
    goto LABEL_21;
  }
  v55 = 2;
  v58 = "default";
  v56 = 0;
  v57 = 0;
  QMessageLogger::critical((QMessageLogger *)&v51);
  v31 = v51;
  if ( (int)v51[10] > 1 )
    v51[18] |= 1u;
  *((_BYTE *)v31 + 32) = 0;
  QString::QString((QString *)&v53, " DTx%1 ");
  QString::arg(&v52, &v53, this, 16, 16, 48);
  v32 = QDebug::operator<<(&v51, &v52);
  QDebug::operator<<(v32, "Dynamic tunnel not in closed state while start requested");
  QString::~QString(&v52);
  QString::~QString(&v53);
  QDebug::~QDebug((QDebug *)&v51);
  (*(void (__fastcall **)(dynamicTunnel *))(*(_QWORD *)this + 136LL))(this);
}
