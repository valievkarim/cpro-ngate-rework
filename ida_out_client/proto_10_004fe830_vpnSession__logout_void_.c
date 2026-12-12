// EA 0x4fe830 vpnSession::logout(void)
void __fastcall vpnSession::logout(vpnSession *this, __int64 a2, int a3)
{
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
  _DWORD *v19; // rax
  __int64 v20; // rax
  const QNetworkCookie *v21; // r13
  QNetworkCookie *v22; // rbx
  char v23; // al
  QNetworkCookie *v24; // r13
  __int64 v25; // rbx
  int v26; // [rsp+0h] [rbp-B8h]
  QNetworkCookie *v27; // [rsp+0h] [rbp-B8h]
  char *v28; // [rsp+18h] [rbp-A0h]
  int *v29; // [rsp+20h] [rbp-98h]
  void *ptr; // [rsp+38h] [rbp-80h] BYREF
  _BYTE v31[8]; // [rsp+40h] [rbp-78h] BYREF
  _DWORD *v32; // [rsp+48h] [rbp-70h] BYREF
  volatile signed __int32 *v33; // [rsp+50h] [rbp-68h] BYREF
  int v34; // [rsp+58h] [rbp-60h] BYREF
  _QWORD v35[11]; // [rsp+60h] [rbp-58h] BYREF

  v35[0] = QString::fromAscii_helper((QString *)"/ng_tunnel_logout", (const char *)0x11, a3);
  createRequestWithReplacedHostname(v31, (char *)this + 88, v35, (char *)this + 96);
  QString::~QString(v35);
  QNetworkRequest::setSslConfiguration((QNetworkRequest *)v31, (vpnSession *)((char *)this + 112));
  QNetworkRequest::header((QVariant *)v35);
  QtPrivate::QVariantValueHelper<QList<QNetworkCookie>>::metaType(&ptr, v35);
  QVariant::~QVariant((QVariant *)v35);
  v28 = (char *)this + 256;
  QNetworkCookie::value((QNetworkCookie *)&v32);
  v4 = v32[1];
  QByteArray::~QByteArray(&v32);
  if ( !v4 )
  {
    v35[0] = 2;
    v35[1] = 0;
    v35[2] = 0;
    v35[3] = "default";
    QMessageLogger::critical((QMessageLogger *)&v32);
    v19 = v32;
    if ( (int)v32[10] > 1 )
      v32[18] |= 1u;
    *((_BYTE *)v19 + 32) = 0;
    QString::QString((QString *)&v34, "  Vx%1 ");
    QString::arg(&v33, &v34, this, 16, 16, 48);
    v20 = QDebug::operator<<(&v32, &v33);
    QDebug::operator<<(v20, "No authentication cookie present in vpn session logout");
    QString::~QString(&v33);
    QString::~QString(&v34);
    QDebug::~QDebug((QDebug *)&v32);
    goto LABEL_14;
  }
  v5 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
  if ( v5 <= 0 )
  {
    v7 = 0;
    goto LABEL_12;
  }
  v6 = 0;
  v7 = 0;
  while ( 1 )
  {
    v12 = v6;
    QNetworkCookie::name((QNetworkCookie *)&v33);
    v13 = qstrcmp((const QByteArray *)&v33, "nginxauth");
    v9 = v33;
    if ( !*v33 )
      break;
    if ( *v33 != -1 )
    {
      v8 = _InterlockedSub(v33, 1u);
      v9 = v33;
      if ( !v8 )
        break;
    }
    v10 = ptr;
    v11 = (char *)ptr;
    if ( !v13 )
      goto LABEL_10;
LABEL_7:
    v7 = ++v6;
    v5 = v10[3] - v10[2];
    if ( v6 >= v5 )
      goto LABEL_12;
  }
  v26 = v13;
  QArrayData::deallocate(v9, 1, 8);
  v10 = ptr;
  v11 = (char *)ptr;
  if ( v26 )
    goto LABEL_7;
LABEL_10:
  if ( *v10 > 1u )
  {
    v21 = (const QNetworkCookie *)&v10[2 * v10[2] + 4];
    v29 = (int *)QListData::detach((QListData *)&ptr, v10[1]);
    v27 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 3) + 16);
    if ( v27 != (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16) )
    {
      v22 = (QNetworkCookie *)((char *)ptr + 8 * *((int *)ptr + 2) + 16);
      do
      {
        QNetworkCookie::QNetworkCookie(v22, v21);
        v22 = (QNetworkCookie *)((char *)v22 + 8);
        v21 = (const QNetworkCookie *)((char *)v21 + 8);
      }
      while ( v27 != v22 );
    }
    v23 = QtPrivate::RefCount::deref((QtPrivate::RefCount *)v29);
    v11 = (char *)ptr;
    if ( !v23 )
    {
      v24 = (QNetworkCookie *)&v29[2 * v29[3] + 4];
      v25 = (__int64)&v29[2 * v29[2] + 4];
      while ( (QNetworkCookie *)v25 != v24 )
      {
        v24 = (QNetworkCookie *)((char *)v24 - 8);
        QNetworkCookie::~QNetworkCookie(v24);
      }
      QListData::dispose(v29);
      v11 = (char *)ptr;
    }
  }
  QNetworkCookie::operator=(&v11[8 * *((int *)v11 + 2) + 16 + 8 * v12], v28);
  v5 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
LABEL_12:
  if ( v7 == v5 )
    QList<QNetworkCookie>::append((QListData *)&ptr);
LABEL_14:
  v14 = QMetaTypeId<QList<QNetworkCookie>>::qt_metatype_id();
  QVariant::QVariant((QVariant *)v35, v14, &ptr, 0);
  QNetworkRequest::setHeader(v31, 4, v35);
  QVariant::~QVariant((QVariant *)v35);
  QNetworkAccessManager::clearConnectionCache(*((QNetworkAccessManager **)this + 30));
  v15 = (QNetworkReply *)QNetworkAccessManager::get(
                           *((QNetworkAccessManager **)this + 30),
                           (const QNetworkRequest *)v31);
  *((_QWORD *)this + 31) = v15;
  if ( v15 )
  {
    v35[0] = QArrayData::shared_null;
    vpnSession::printRequest((__int64)this, v15, (__int64)v35);
    QByteArray::~QByteArray(v35);
    v16 = (QTimer *)operator new(0x20u);
    QTimer::QTimer(v16, *((QObject **)this + 31));
    QTimer::setInterval(v16, *((_DWORD *)this + 54));
    *((_BYTE *)v16 + 28) |= 1u;
    QObject::connect(&v34, v16, "2timeout()", this, "1onHttpTransactionTimeout()", 0);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v34);
    QTimer::start(v16);
    QObject::connect(v35, this, "2destroyed(QObject*)", *((_QWORD *)this + 31), "1deleteLater()", 0);
    QMetaObject::Connection::~Connection((QMetaObject::Connection *)v35);
    v34 = 2;
    v17 = *((QObject **)this + 31);
    v18 = QMetaTypeIdQObject<vpnSession::transactionType,16>::qt_metatype_id();
    QVariant::QVariant((QVariant *)v35, v18, &v34, 0);
    QObject::setProperty(v17, "transactionType", (const QVariant *)v35);
    QVariant::~QVariant((QVariant *)v35);
    (*(void (__fastcall **)(_QWORD, __int64))(**((_QWORD **)this + 31) + 224LL))(*((_QWORD *)this + 31), 0x100000);
    _InterlockedExchange((volatile __int32 *)this + 6, 11);
    vpnSession::stateUpdated(this);
  }
  QList<QNetworkCookie>::~QList(&ptr);
  QNetworkRequest::~QNetworkRequest((QNetworkRequest *)v31);
}
