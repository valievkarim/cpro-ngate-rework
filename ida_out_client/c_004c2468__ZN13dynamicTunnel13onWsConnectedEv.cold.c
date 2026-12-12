// EA 0x4c2468 _ZN13dynamicTunnel13onWsConnectedEv.cold
void __fastcall __noreturn dynamicTunnel::onWsConnected(dynamicTunnel *this)
{
  struct _Unwind_Exception *v1; // rbx
  __int64 v2; // rbp
  QVariant *v3; // r15

  QString::~QString(*(void **)(v2 - 176));
  QVariant::~QVariant(v3);
  QList<QSslSocket *>::~QList(*(_QWORD *)(v2 - 192));
  _Unwind_Resume(v1);
}
