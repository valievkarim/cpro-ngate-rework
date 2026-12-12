// EA 0x50eaa0 dynamicTunnel::dynamicTunnel(QSslConfiguration,dynamicTunnelConfig,QSet<QHostAddress>,tunnelCommandInterface *,QObject *)
// Alternative name is '_ZN13dynamicTunnelC2E17QSslConfiguration19dynamicTunnelConfig4QSetI12QHostAddressEP22tunnelCommandInterfaceP7QObject'
__int64 __fastcall dynamicTunnel::dynamicTunnel(
        __int64 a1,
        const QSslConfiguration *a2,
        const QJsonObject *a3,
        __int64 *a4,
        __int64 a5,
        __int64 a6)
{
  __int64 v11; // rdi
  __int64 v12; // rdi
  __m128i v13; // xmm0
  QTimer *v14; // r12
  QTimer *v15; // r12
  __int64 v16; // rax
  int v17; // edx
  __int64 v18; // rax
  __int64 v19; // r14
  __int64 v20; // rax
  __int64 v22; // rbx
  __int64 v23; // [rsp+30h] [rbp-A0h]
  _BYTE v25[8]; // [rsp+48h] [rbp-88h] BYREF
  _BYTE v26[8]; // [rsp+50h] [rbp-80h] BYREF
  __int64 v27; // [rsp+58h] [rbp-78h] BYREF
  _QWORD v28[2]; // [rsp+60h] [rbp-70h] BYREF
  _QWORD v29[2]; // [rsp+70h] [rbp-60h] BYREF
  __int64 v30; // [rsp+80h] [rbp-50h] BYREF
  __int64 v31; // [rsp+88h] [rbp-48h]
  __int64 v32; // [rsp+90h] [rbp-40h]
  char *v33; // [rsp+98h] [rbp-38h]

  QSslConfiguration::QSslConfiguration((QSslConfiguration *)&v30, a2);
  tunnel::tunnel(a1, &v30, a3, a6);
  QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v30);
  *(_QWORD *)a1 = &off_DD7420;
  QJsonObject::QJsonObject((QJsonObject *)(a1 + 128), a3);
  QJsonObject::QJsonObject((QJsonObject *)(a1 + 144));
  QHostAddress::QHostAddress((QHostAddress *)(a1 + 160));
  *(__m128 *)(a1 + 176) = _mm_loadh_ps((const double *)&QArrayData::shared_null);
  v11 = *a4;
  *(_QWORD *)(a1 + 192) = *a4;
  QtPrivate::RefCount::ref((QtPrivate::RefCount *)(v11 + 16));
  v12 = *(_QWORD *)(a1 + 192);
  if ( (*(_BYTE *)(v12 + 40) & 1) == 0 && *(_DWORD *)(v12 + 16) > 1u )
  {
    v22 = QHashData::detach_helper(
            v12,
            QHash<QHostAddress,QHashDummyValue>::duplicateNode,
            QHash<QHostAddress,QHashDummyValue>::deleteNode2,
            24,
            8);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)(*(_QWORD *)(a1 + 192) + 16LL)) )
      QHashData::free_helper(*(void **)(a1 + 192));
    *(_QWORD *)(a1 + 192) = v22;
  }
  v13 = _mm_loadl_epi64((const __m128i *)&QListData::shared_null);
  *(_QWORD *)(a1 + 200) = 0;
  *(__m128i *)(a1 + 224) = _mm_unpacklo_epi64(v13, v13);
  *(_QWORD *)(a1 + 208) = a5;
  *(_QWORD *)(a1 + 280) = QListData::shared_null;
  v23 = a1 + 16;
  *(_OWORD *)(a1 + 328) = 0;
  if ( (a1 & 1) == 0 )
  {
    QReadWriteLock::lockForWrite((QReadWriteLock *)((a1 + 16) & 0xFFFFFFFFFFFFFFFELL));
    v23 = (a1 + 16) | 1;
  }
  *(_WORD *)(a1 + 220) = 0;
  *(_DWORD *)(a1 + 168) = -1;
  *(_DWORD *)(a1 + 216) = 0;
  _InterlockedExchange((volatile __int32 *)(a1 + 40), 0);
  *(_QWORD *)(a1 + 64) = 0;
  *(_DWORD *)(a1 + 244) = 150000;
  *(_OWORD *)(a1 + 48) = 0;
  v14 = (QTimer *)operator new(0x20u);
  QTimer::QTimer(v14, (QObject *)a1);
  *((_BYTE *)v14 + 28) |= 1u;
  *(_QWORD *)(a1 + 256) = v14;
  QObject::connect(v25, v14, "2timeout()", a1, "1onWsConnectionTimeoutTriggered()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v25);
  *(_DWORD *)(a1 + 264) = 0;
  *(_QWORD *)(a1 + 296) = 0;
  *(_QWORD *)(a1 + 248) = 0xEA60000061A8LL;
  v15 = (QTimer *)operator new(0x20u);
  QTimer::QTimer(v15, (QObject *)a1);
  *(_QWORD *)(a1 + 272) = v15;
  v28[1] = 0;
  v28[0] = QTimer::timeout;
  v16 = operator new(0x18u);
  *(_DWORD *)v16 = 1;
  *(_QWORD *)(v16 + 16) = a1;
  *(_QWORD *)(v16 + 8) = &QtPrivate::QFunctorSlotObject<dynamicTunnel::dynamicTunnel(QSslConfiguration,dynamicTunnelConfig,QSet<QHostAddress>,tunnelCommandInterface *,QObject *)::{lambda(void)#1},0,QtPrivate::List<>,void>::impl;
  QObject::connectImpl(v26, v15, v28, a1, 0, v16, 0, 0, &QTimer::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v26);
  v30 = 2;
  v31 = 0;
  v32 = 0;
  v33 = "default";
  QMessageLogger::debug((QMessageLogger *)&v27);
  v18 = v27;
  if ( *(int *)(v27 + 40) > 1 )
    *(_DWORD *)(v27 + 72) |= 1u;
  *(_BYTE *)(v18 + 32) = 0;
  v29[0] = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v17);
  QString::arg(v28, v29, a1, 16, 16, 48);
  QDebug::putString(
    (QDebug *)&v27,
    (const QChar *)(*(_QWORD *)(v28[0] + 16LL) + v28[0]),
    *(unsigned int *)(v28[0] + 4LL));
  if ( *(_BYTE *)(v27 + 32) )
    QTextStream::operator<<(v27, 32);
  QDebug::operator<<(&v27, "Created new dynamic tunnel");
  QString::~QString(v28);
  QString::~QString(v29);
  QDebug::~QDebug((QDebug *)&v27);
  v29[1] = 0;
  v31 = 0;
  v19 = *(_QWORD *)(a1 + 208);
  v29[0] = tunnelCommandInterface::tunnelServiceLinkDown;
  v30 = (__int64)dynamicTunnel::onCmdInterfaceDisconnected;
  v20 = operator new(0x20u);
  *(_DWORD *)v20 = 1;
  *(_QWORD *)(v20 + 8) = QtPrivate::QSlotObject<void (dynamicTunnel::*)(void),QtPrivate::List<>,void>::impl;
  *(_QWORD *)(v20 + 16) = v30;
  *(_QWORD *)(v20 + 24) = v31;
  QObject::connectImpl(&v27, v19, v29, a1, &v30, v20, 0, 0, &tunnelCommandInterface::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v27);
  return QReadWriteLock::unlock((QReadWriteLock *)(v23 & 0xFFFFFFFFFFFFFFFELL));
}
