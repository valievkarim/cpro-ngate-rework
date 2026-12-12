// EA 0x4bf692 _ZN10vpnSession14refreshTunnelsE10QByteArray.cold
void __fastcall __noreturn vpnSession::refreshTunnels(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        QJsonObject *a8,
        void *a9,
        gatewayConfig *a10,
        __int64 a11,
        __int64 a12,
        __int64 a13,
        __int64 a14,
        __int64 a15,
        __int64 a16,
        char a17)
{
  struct _Unwind_Exception *v17; // rbx
  void *retaddr; // [rsp+0h] [rbp+0h]

  QString::~QString(retaddr);
  QHash<QString,QHashDummyValue>::~QHash(&a17);
  QString::~QString(a9);
  QJsonObject::~QJsonObject(a8);
  gatewayConfig::~gatewayConfig(a10);
  _Unwind_Resume(v17);
}
