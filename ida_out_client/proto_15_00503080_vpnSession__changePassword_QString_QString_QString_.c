// EA 0x503080 vpnSession::changePassword(QString,QString,QString)
void __fastcall vpnSession::changePassword(__int64 a1, const QString *a2, const QString *a3, const QString *a4)
{
  QtPrivate::RefCount *v7; // rdx
  volatile signed __int32 *v8; // rdi
  signed __int32 v9; // et0
  QtPrivate::RefCount *v10; // rdx
  volatile signed __int32 *v11; // rdi
  signed __int32 v12; // et0
  QtPrivate::RefCount *v13; // rdx
  volatile signed __int32 *v14; // rdi
  signed __int32 v15; // et0
  __int64 v16; // rax
  QTimer *v17; // r14
  QObject *v18; // r14
  int v19; // eax
  QtPrivate::RefCount *v20; // [rsp+50h] [rbp-E8h] BYREF
  _BYTE v21[8]; // [rsp+58h] [rbp-E0h] BYREF
  _BYTE v22[8]; // [rsp+60h] [rbp-D8h] BYREF
  _DWORD *v23; // [rsp+68h] [rbp-D0h] BYREF
  _DWORD *v24; // [rsp+70h] [rbp-C8h] BYREF
  QtPrivate::RefCount *v25; // [rsp+78h] [rbp-C0h] BYREF
  QtPrivate::RefCount *v26; // [rsp+80h] [rbp-B8h] BYREF
  _BYTE v27[8]; // [rsp+88h] [rbp-B0h] BYREF
  _DWORD *v28; // [rsp+90h] [rbp-A8h] BYREF
  _DWORD *v29; // [rsp+98h] [rbp-A0h] BYREF
  QtPrivate::RefCount *v30; // [rsp+A0h] [rbp-98h] BYREF
  QtPrivate::RefCount *v31; // [rsp+A8h] [rbp-90h] BYREF
  _BYTE v32[8]; // [rsp+B0h] [rbp-88h] BYREF
  _DWORD *v33; // [rsp+B8h] [rbp-80h] BYREF
  _DWORD *v34; // [rsp+C0h] [rbp-78h] BYREF
  QtPrivate::RefCount *v35; // [rsp+C8h] [rbp-70h] BYREF
  QtPrivate::RefCount *v36; // [rsp+D0h] [rbp-68h] BYREF
  _BYTE v37[8]; // [rsp+D8h] [rbp-60h] BYREF
  _DWORD *v38; // [rsp+E0h] [rbp-58h] BYREF
  _DWORD *v39; // [rsp+E8h] [rbp-50h] BYREF
  volatile signed __int32 *v40[9]; // [rsp+F0h] [rbp-48h] BYREF

  v40[0] = (volatile signed __int32 *)QString::fromAscii_helper(
                                        (QString *)"/ng_change_password",
                                        (const char *)0x13,
                                        (int)a3);
  createRequestWithReplacedHostname(v21, a1 + 88, v40, a1 + 96);
  QString::~QString(v40);
  QNetworkRequest::setSslConfiguration((QNetworkRequest *)v21, (const QSslConfiguration *)(a1 + 112));
  v23 = QArrayData::shared_null;
  v24 = QArrayData::shared_null;
  QUrl::toPercentEncoding((QUrl *)v22, a4, (const QByteArray *)&v24, (const QByteArray *)&v23);
  v28 = QArrayData::shared_null;
  v29 = QArrayData::shared_null;
  QUrl::toPercentEncoding((QUrl *)v27, a4, (const QByteArray *)&v29, (const QByteArray *)&v28);
  v33 = QArrayData::shared_null;
  v34 = QArrayData::shared_null;
  QUrl::toPercentEncoding((QUrl *)v32, a3, (const QByteArray *)&v34, (const QByteArray *)&v33);
  v38 = QArrayData::shared_null;
  v39 = QArrayData::shared_null;
  QUrl::toPercentEncoding((QUrl *)v37, a2, (const QByteArray *)&v39, (const QByteArray *)&v38);
  QByteArray::QByteArray((QByteArray *)v40, "username=", -1);
  v36 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)v40, (const QByteArray *)v37);
  QtPrivate::RefCount::ref(v36);
  QByteArray::~QByteArray(v40);
  v40[0] = (volatile signed __int32 *)v36;
  if ( (unsigned int)(*(_DWORD *)v36 + 1) > 1 )
    _InterlockedAdd((volatile signed __int32 *)v36, 1u);
  v7 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)v40, "&oldpassword=");
  v35 = v7;
  if ( (unsigned int)(*(_DWORD *)v7 + 1) > 1 )
    _InterlockedAdd((volatile signed __int32 *)v7, 1u);
  v8 = v40[0];
  if ( !*v40[0] || *v40[0] != -1 && (v9 = _InterlockedSub(v40[0], 1u), v8 = v40[0], !v9) )
    QArrayData::deallocate(v8, 1, 8);
  v40[0] = (volatile signed __int32 *)v35;
  QtPrivate::RefCount::ref(v35);
  v31 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)v40, (const QByteArray *)v32);
  QtPrivate::RefCount::ref(v31);
  QByteArray::~QByteArray(v40);
  v40[0] = (volatile signed __int32 *)v31;
  if ( (unsigned int)(*(_DWORD *)v31 + 1) > 1 )
    _InterlockedAdd((volatile signed __int32 *)v31, 1u);
  v10 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)v40, "&newpassword=");
  v30 = v10;
  if ( (unsigned int)(*(_DWORD *)v10 + 1) > 1 )
    _InterlockedAdd((volatile signed __int32 *)v10, 1u);
  v11 = v40[0];
  if ( !*v40[0] || *v40[0] != -1 && (v12 = _InterlockedSub(v40[0], 1u), v11 = v40[0], !v12) )
    QArrayData::deallocate(v11, 1, 8);
  v40[0] = (volatile signed __int32 *)v30;
  QtPrivate::RefCount::ref(v30);
  v26 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)v40, (const QByteArray *)v27);
  QtPrivate::RefCount::ref(v26);
  QByteArray::~QByteArray(v40);
  v40[0] = (volatile signed __int32 *)v26;
  if ( (unsigned int)(*(_DWORD *)v26 + 1) > 1 )
    _InterlockedAdd((volatile signed __int32 *)v26, 1u);
  v13 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)v40, "&newpasswordconfirmation=");
  v25 = v13;
  if ( (unsigned int)(*(_DWORD *)v13 + 1) > 1 )
    _InterlockedAdd((volatile signed __int32 *)v13, 1u);
  v14 = v40[0];
  if ( !*v40[0] || *v40[0] != -1 && (v15 = _InterlockedSub(v40[0], 1u), v14 = v40[0], !v15) )
    QArrayData::deallocate(v14, 1, 8);
  v40[0] = (volatile signed __int32 *)v25;
  QtPrivate::RefCount::ref(v25);
  v20 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)v40, (const QByteArray *)v22);
  QtPrivate::RefCount::ref(v20);
  QByteArray::~QByteArray(v40);
  QByteArray::~QByteArray(&v25);
  QByteArray::~QByteArray(&v26);
  QByteArray::~QByteArray(&v30);
  QByteArray::~QByteArray(&v31);
  QByteArray::~QByteArray(&v35);
  QByteArray::~QByteArray(&v36);
  QByteArray::~QByteArray(v37);
  QByteArray::~QByteArray(&v39);
  QByteArray::~QByteArray(&v38);
  QByteArray::~QByteArray(v32);
  QByteArray::~QByteArray(&v34);
  QByteArray::~QByteArray(&v33);
  QByteArray::~QByteArray(v27);
  QByteArray::~QByteArray(&v29);
  QByteArray::~QByteArray(&v28);
  QByteArray::~QByteArray(v22);
  QByteArray::~QByteArray(&v24);
  QByteArray::~QByteArray(&v23);
  QVariant::QVariant((QVariant *)v40, "application/x-www-form-urlencoded");
  QNetworkRequest::setHeader(v21, 0, v40);
  QVariant::~QVariant((QVariant *)v40);
  v16 = QNetworkAccessManager::post(
          *(QNetworkAccessManager **)(a1 + 240),
          (const QNetworkRequest *)v21,
          (const QByteArray *)&v20);
  *(_QWORD *)(a1 + 248) = v16;
  if ( v16 )
  {
    v40[0] = (volatile signed __int32 *)v20;
    QtPrivate::RefCount::ref(v20);
    vpnSession::printRequest(a1, *(QNetworkReply **)(a1 + 248), (__int64)v40);
    QByteArray::~QByteArray(v40);
    if ( *(_QWORD *)(a1 + 248) )
    {
      v17 = (QTimer *)operator new(0x20u);
      QTimer::QTimer(v17, *(QObject **)(a1 + 248));
      QTimer::setInterval(v17, *(_DWORD *)(a1 + 216));
      *((_BYTE *)v17 + 28) |= 1u;
      QObject::connect(&v39, v17, "2timeout()", a1, "1onHttpTransactionTimeout()", 0);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v39);
      QTimer::start(v17);
      QObject::connect(v40, a1, "2destroyed(QObject*)", *(_QWORD *)(a1 + 248), "1deleteLater()", 0);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)v40);
      v18 = *(QObject **)(a1 + 248);
      LODWORD(v39) = 4;
      v19 = QMetaTypeIdQObject<vpnSession::transactionType,16>::qt_metatype_id();
      QVariant::QVariant((QVariant *)v40, v19, &v39, 0);
      QObject::setProperty(v18, "transactionType", (const QVariant *)v40);
      QVariant::~QVariant((QVariant *)v40);
      (*(void (__fastcall **)(_QWORD, __int64))(**(_QWORD **)(a1 + 248) + 224LL))(*(_QWORD *)(a1 + 248), 0x100000);
      _InterlockedExchange((volatile __int32 *)(a1 + 24), 15);
      vpnSession::stateUpdated((vpnSession *)a1);
    }
  }
  QByteArray::~QByteArray(&v20);
  QNetworkRequest::~QNetworkRequest((QNetworkRequest *)v21);
}
