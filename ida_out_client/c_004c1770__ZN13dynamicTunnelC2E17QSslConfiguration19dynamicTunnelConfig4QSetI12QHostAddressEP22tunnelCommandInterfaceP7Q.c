// EA 0x4c1770 _ZN13dynamicTunnelC2E17QSslConfiguration19dynamicTunnelConfig4QSetI12QHostAddressEP22tunnelCommandInterfaceP7QObject.cold
void __fastcall __noreturn dynamicTunnel::dynamicTunnel()
{
  struct _Unwind_Exception *v0; // rbx
  __int64 v1; // rbp
  void *v2; // r12
  QJsonObject *v3; // r15
  void *v4; // rdi
  __int64 v5; // r14

  operator delete(v2);
  QReadWriteLock::unlock((QReadWriteLock *)(*(_QWORD *)(v1 - 160) & 0xFFFFFFFFFFFFFFFELL));
  v4 = *(void **)(*(_QWORD *)(v1 - 152) + 336LL);
  if ( v4 )
    QSharedPointer<certificateRevocationList>::deref(v4);
  v5 = *(_QWORD *)(v1 - 152);
  QList<QTimer *>::~QList(v5 + 280, 32);
  QList<QByteArray>::~QList((void *)(v5 + 232));
  QList<QByteArray>::~QList(*(void **)(v1 - 200));
  QHash<QHostAddress,QHashDummyValue>::~QHash(*(_QWORD *)(v1 - 184));
  QString::~QString((void *)(*(_QWORD *)(v1 - 152) + 184LL));
  QList<QString>::~QList(*(_QWORD *)(v1 - 192));
  QHostAddress::~QHostAddress(*(QHostAddress **)(v1 - 168));
  QJsonObject::~QJsonObject(v3);
  QJsonObject::~QJsonObject(*(QJsonObject **)(v1 - 176));
  tunnel::~tunnel(*(tunnel **)(v1 - 152));
  _Unwind_Resume(v0);
}
