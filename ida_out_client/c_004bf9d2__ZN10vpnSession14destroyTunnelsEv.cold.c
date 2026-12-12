// EA 0x4bf9d2 _ZN10vpnSession14destroyTunnelsEv.cold
void __fastcall __noreturn vpnSession::destroyTunnels(vpnSession *this)
{
  __int64 v1; // rbp
  __int64 v2; // r12
  struct _Unwind_Exception *v3; // r13

  QList<dynamicTunnel *>::~QList(v1);
  QList<dynamicTunnel *>::~QList(v2);
  _Unwind_Resume(v3);
}
