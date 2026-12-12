// EA 0x4f9e00 _ZN10vpnSessionC1EP22tunnelCommandInterfaceP7QObject
// Alternative name is '_ZN10vpnSessionC2EP22tunnelCommandInterfaceP7QObject'
void __fastcall vpnSession::vpnSession(vpnSession *this, tunnelCommandInterface *a2, QObject *a3)
{
  __m128i v3; // xmm0
  QNetworkAccessManager *v4; // r14
  int *v5; // rbx
  void *v6; // rdi
  QTimer *v7; // r14
  QTimer *v8; // r14
  __int64 v9; // rbx
  __int64 v10; // rax
  int v11; // edx
  __int64 v12; // rax
  __int64 v13; // rax
  __int64 v14; // rax
  __int64 v15; // rbx
  __int64 v16; // r14
  void *v17; // rdi
  char *v18; // r14
  char *v19; // rbx
  void *v20; // rdi
  int *v21; // [rsp+8h] [rbp-E8h]
  unsigned __int64 v22; // [rsp+48h] [rbp-A8h]
  _BYTE v24[8]; // [rsp+68h] [rbp-88h] BYREF
  _BYTE v25[8]; // [rsp+70h] [rbp-80h] BYREF
  _BYTE v26[8]; // [rsp+78h] [rbp-78h] BYREF
  __int64 v27; // [rsp+80h] [rbp-70h] BYREF
  _BYTE v28[8]; // [rsp+88h] [rbp-68h] BYREF
  _QWORD v29[2]; // [rsp+90h] [rbp-60h] BYREF
  __int64 v30; // [rsp+A0h] [rbp-50h] BYREF
  __int64 v31; // [rsp+A8h] [rbp-48h]
  __int64 v32; // [rsp+B0h] [rbp-40h]
  char *v33; // [rsp+B8h] [rbp-38h]

  QObject::QObject(this, a3);
  *(_QWORD *)this = &off_DD72E0;
  QReadWriteLock::QReadWriteLock((char *)this + 16, 0);
  *((_QWORD *)this + 8) = a2;
  *((_QWORD *)this + 9) = &QListData::shared_null;
  *((_QWORD *)this + 10) = &QArrayData::shared_null;
  QUrl::QUrl((vpnSession *)((char *)this + 88));
  QHostAddress::QHostAddress((vpnSession *)((char *)this + 96));
  QSslConfiguration::QSslConfiguration((vpnSession *)((char *)this + 112));
  *((_QWORD *)this + 22) = &QArrayData::shared_null;
  v3 = _mm_unpacklo_epi64(
         (__m128i)(unsigned __int64)&QArrayData::shared_null,
         (__m128i)(unsigned __int64)&QArrayData::shared_null);
  *(__m128i *)((char *)this + 120) = v3;
  *((_QWORD *)this + 23) = 0;
  *((_QWORD *)this + 24) = 0;
  *((_QWORD *)this + 26) = &QListData::shared_null;
  *((_QWORD *)this + 30) = 0;
  *(__m128i *)((char *)this + 136) = v3;
  *((__m128i *)this + 10) = v3;
  v29[0] = &QArrayData::shared_null;
  v30 = (__int64)&QArrayData::shared_null;
  QNetworkCookie::QNetworkCookie((vpnSession *)((char *)this + 256), (const QByteArray *)&v30, (const QByteArray *)v29);
  QByteArray::~QByteArray(&v30);
  QByteArray::~QByteArray(v29);
  *((_QWORD *)this + 33) = &QArrayData::shared_null;
  QJsonDocument::QJsonDocument((vpnSession *)((char *)this + 272));
  QJsonObject::QJsonObject((vpnSession *)((char *)this + 280));
  QJsonArray::QJsonArray((vpnSession *)((char *)this + 296));
  QJsonArray::QJsonArray((vpnSession *)((char *)this + 312));
  *((_QWORD *)this + 41) = QMapDataBase::shared_null;
  *((_QWORD *)this + 42) = 0;
  *((_QWORD *)this + 43) = 0;
  *((_QWORD *)this + 44) = &QListData::shared_null;
  *((_QWORD *)this + 45) = &QListData::shared_null;
  *((_QWORD *)this + 46) = &QListData::shared_null;
  *((_QWORD *)this + 48) = 0;
  v22 = (unsigned __int64)this + 16;
  if ( (((_BYTE)this + 16) & 1) == 0 )
  {
    QReadWriteLock::lockForWrite((QReadWriteLock *)(((unsigned __int64)this + 16) & 0xFFFFFFFFFFFFFFFELL));
    v22 = ((unsigned __int64)this + 16) | 1;
  }
  _InterlockedExchange((volatile __int32 *)this + 6, 0);
  *((_WORD *)this + 110) = 5;
  *((_BYTE *)this + 56) = 0;
  *((_QWORD *)this + 6) = 0;
  *((_DWORD *)this + 26) = -1;
  *((_DWORD *)this + 39) = 0;
  *((_DWORD *)this + 54) = 150000;
  *((_QWORD *)this + 28) = 0x61A800001388LL;
  *((_DWORD *)this + 58) = 60000;
  *((_WORD *)this + 118) = 0;
  *((_BYTE *)this + 239) = 0;
  *((_OWORD *)this + 2) = 0;
  v4 = (QNetworkAccessManager *)operator new(0x10u);
  QNetworkAccessManager::QNetworkAccessManager(v4, this);
  *((_QWORD *)this + 30) = v4;
  QObject::connect(
    v24,
    v4,
    "2sslErrors(QNetworkReply*,QList<QSslError>)",
    this,
    "1onHttpTransactionSslErrors(QNetworkReply*,QList<QSslError>)",
    0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v24);
  QObject::connect(
    v25,
    *((_QWORD *)this + 30),
    "2encrypted(QNetworkReply*)",
    this,
    "1onHttpTransactionEncrypted(QNetworkReply*)",
    0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v25);
  QObject::connect(
    v26,
    *((_QWORD *)this + 30),
    "2finished(QNetworkReply*)",
    this,
    "1onHttpTransactionFinished(QNetworkReply*)",
    0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v26);
  *((_BYTE *)this + 108) = 0;
  *((_QWORD *)this + 31) = 0;
  v5 = *((int **)this + 46);
  *((_QWORD *)this + 46) = &QListData::shared_null;
  if ( (unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v5) )
  {
    if ( (unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)&QListData::shared_null) )
      goto LABEL_5;
    goto LABEL_17;
  }
  v14 = (__int64)&v5[2 * v5[2] + 4];
  if ( &v5[2 * v5[3] + 4] != (int *)v14 )
  {
    v21 = v5;
    v15 = (__int64)&v5[2 * v5[3] + 4];
    v16 = v14;
    do
    {
      v17 = *(void **)(v15 - 8);
      v15 -= 8;
      if ( v17 )
        operator delete(v17);
    }
    while ( v16 != v15 );
    v5 = v21;
  }
  QListData::dispose(v5);
  if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)&QListData::shared_null) )
  {
LABEL_17:
    v18 = (char *)&unk_B19670 + 8 * unk_B1966C;
    v19 = (char *)&unk_B19670 + 8 * unk_B19668;
    while ( v19 != v18 )
    {
      v20 = *((void **)v18 - 1);
      v18 -= 8;
      if ( v20 )
        operator delete(v20);
    }
    QListData::dispose(&QListData::shared_null);
  }
LABEL_5:
  v6 = *((void **)this + 43);
  *((_BYTE *)this + 376) = 0;
  *((_BYTE *)this + 200) = 0;
  *((_OWORD *)this + 21) = 0;
  if ( v6 )
    QSharedPointer<certificateRevocationList>::deref(v6);
  v7 = (QTimer *)operator new(0x20u);
  QTimer::QTimer(v7, this);
  *((_BYTE *)v7 + 28) |= 1u;
  *((_QWORD *)this + 49) = v7;
  QObject::connect(&v27, v7, "2timeout()", this, "1onReconnectTunnels()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v27);
  v8 = (QTimer *)operator new(0x20u);
  QTimer::QTimer(v8, this);
  *((_QWORD *)this + 50) = v8;
  QTimer::setInterval(v8, 500);
  *(_BYTE *)(*((_QWORD *)this + 50) + 28LL) &= ~1u;
  QTimer::start(*((QTimer **)this + 50));
  v29[1] = 0;
  v9 = *((_QWORD *)this + 50);
  v29[0] = QTimer::timeout;
  v31 = 0;
  v30 = (__int64)vpnSession::onStatsUpdate;
  v10 = operator new(0x20u);
  *(_DWORD *)v10 = 1;
  *(_QWORD *)(v10 + 8) = &QtPrivate::QSlotObject<void (vpnSession::*)(void),QtPrivate::List<>,void>::impl;
  *(_QWORD *)(v10 + 16) = v30;
  *(_QWORD *)(v10 + 24) = v31;
  QObject::connectImpl(v28, v9, v29, this, &v30, v10, 0, 0, &QTimer::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v28);
  v30 = 2;
  v31 = 0;
  v32 = 0;
  v33 = "default";
  QMessageLogger::debug((QMessageLogger *)&v27);
  v12 = v27;
  if ( *(int *)(v27 + 40) > 1 )
    *(_DWORD *)(v27 + 72) |= 1u;
  *(_BYTE *)(v12 + 32) = 0;
  v29[0] = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v11);
  QString::arg(v28, v29, this, 16, 16, 48);
  v13 = QDebug::operator<<(&v27, v28);
  QDebug::operator<<(v13, "New VPN session created.");
  QString::~QString(v28);
  QString::~QString(v29);
  QDebug::~QDebug((QDebug *)&v27);
  QReadWriteLock::unlock((QReadWriteLock *)(v22 & 0xFFFFFFFFFFFFFFFELL));
}
