// EA 0x4bf1bc _ZN10vpnSessionC2EP22tunnelCommandInterfaceP7QObject.cold
void __fastcall __noreturn vpnSession::vpnSession(vpnSession *this, tunnelCommandInterface *a2, QObject *a3)
{
  struct _Unwind_Exception *v3; // rbx
  __int64 v4; // rbp
  void *v5; // r14
  __int64 v6; // rsi
  __int64 v7; // r14
  __int64 v8; // r13
  __int64 v9; // r14
  __int64 v10; // r12
  __int64 v11; // r15
  __int64 v12; // r14
  void *v13; // rdi
  volatile signed __int32 *v14; // rdi
  __int64 v15; // r14
  void *v16; // rdi
  __int64 v17; // r14
  __int64 v18; // r14
  void *v19; // rdi

  v6 = 32;
  operator delete(v5);
  QReadWriteLock::unlock((QReadWriteLock *)(*(_QWORD *)(v4 - 168) & 0xFFFFFFFFFFFFFFFELL));
  v7 = *(_QWORD *)(v4 - 152);
  QMutex::~QMutex((QMutex *)(v7 + 384));
  v8 = *(_QWORD *)(v7 + 368);
  if ( *(_DWORD *)v8 )
  {
    if ( *(_DWORD *)v8 == -1 || _InterlockedSub((volatile signed __int32 *)v8, 1u) )
      goto LABEL_5;
    v8 = *(_QWORD *)(*(_QWORD *)(v4 - 152) + 368LL);
  }
  v9 = v8 + 16 + 8LL * *(int *)(v8 + 12);
  v10 = v8 + 16 + 8LL * *(int *)(v8 + 8);
  v11 = *(_QWORD *)(v4 - 152);
  while ( v10 != v9 )
  {
    v19 = *(void **)(v9 - 8);
    v9 -= 8;
    if ( v19 )
    {
      v6 = 4;
      operator delete(v19);
    }
  }
  *(_QWORD *)(v4 - 152) = v11;
  QListData::dispose((void *)v8);
LABEL_5:
  v12 = *(_QWORD *)(v4 - 152);
  QList<QByteArray>::~QList((void *)(v12 + 360));
  QList<QSslCertificate>::~QList(v12 + 352, v6);
  v13 = *(void **)(v12 + 344);
  if ( v13 )
    QSharedPointer<certificateRevocationList>::deref(v13);
  v14 = *(volatile signed __int32 **)(*(_QWORD *)(v4 - 152) + 328LL);
  if ( *v14 )
  {
    if ( *v14 == -1 || _InterlockedSub(v14, 1u) )
      goto LABEL_9;
    v14 = *(volatile signed __int32 **)(*(_QWORD *)(v4 - 152) + 328LL);
  }
  QMapData<QString,dynamicTunnel *>::destroy((QMapDataBase *)v14);
LABEL_9:
  gatewayConfig::~gatewayConfig(*(gatewayConfig **)(v4 - 176));
  QString::~QString((void *)(*(_QWORD *)(v4 - 152) + 264LL));
  QNetworkCookie::~QNetworkCookie(*(QNetworkCookie **)(v4 - 208));
  v15 = *(_QWORD *)(v4 - 152);
  QList<QByteArray>::~QList((void *)(v15 + 208));
  v16 = *(void **)(v15 + 192);
  if ( v16 )
    QSharedPointer<certificateRevocationList>::deref(v16);
  v17 = *(_QWORD *)(v4 - 152);
  QString::~QString((void *)(v17 + 176));
  QString::~QString((void *)(v17 + 168));
  QString::~QString(*(void **)(v4 - 216));
  QString::~QString((void *)(v17 + 144));
  QString::~QString((void *)(v17 + 136));
  QString::~QString((void *)(v17 + 128));
  QString::~QString(*(void **)(v4 - 224));
  QSslConfiguration::~QSslConfiguration(*(QSslConfiguration **)(v4 - 200));
  QHostAddress::~QHostAddress(*(QHostAddress **)(v4 - 192));
  QUrl::~QUrl(*(QUrl **)(v4 - 184));
  v18 = *(_QWORD *)(v4 - 152);
  QString::~QString((void *)(v18 + 80));
  QList<QString>::~QList(v18 + 72);
  QReadWriteLock::~QReadWriteLock(*(QReadWriteLock **)(v4 - 160));
  QObject::~QObject(*(QObject **)(v4 - 152));
  _Unwind_Resume(v3);
}
