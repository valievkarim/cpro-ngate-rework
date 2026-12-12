// EA 0x4c273e _ZN13dynamicTunnel16getDynamicConfigEv.cold
void __fastcall __noreturn dynamicTunnel::getDynamicConfig(dynamicTunnel *this)
{
  __int64 v1; // rbp
  struct _Unwind_Exception *v2; // r12

  QReadWriteLock::unlock((QReadWriteLock *)(v1 & 0xFFFFFFFFFFFFFFFELL));
  _Unwind_Resume(v2);
}
