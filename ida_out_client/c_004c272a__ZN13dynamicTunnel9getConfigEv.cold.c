// EA 0x4c272a _ZN13dynamicTunnel9getConfigEv.cold
void __fastcall __noreturn dynamicTunnel::getConfig(dynamicTunnel *this)
{
  __int64 v1; // rbp
  struct _Unwind_Exception *v2; // r12

  QReadWriteLock::unlock((QReadWriteLock *)(v1 & 0xFFFFFFFFFFFFFFFELL));
  _Unwind_Resume(v2);
}
