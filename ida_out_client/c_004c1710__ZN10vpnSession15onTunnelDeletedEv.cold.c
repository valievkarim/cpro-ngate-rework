// EA 0x4c1710 _ZN10vpnSession15onTunnelDeletedEv.cold
void __fastcall __noreturn vpnSession::onTunnelDeleted(vpnSession *this)
{
  __int64 v1; // rbx
  struct _Unwind_Exception *v2; // rbp
  QDebug *v3; // r13
  void *v4; // r14
  void *v5; // r15

  QString::~QString(v4);
  QString::~QString(v5);
  QDebug::~QDebug(v3);
  QList<tunnel *>::~QList(v1);
  _Unwind_Resume(v2);
}
