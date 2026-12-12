// EA 0x4c0be8 _ZN5QListIN10vpnSession15vpnSessionErrorEE6appendERKS1_.cold
void __fastcall __noreturn QList<vpnSession::vpnSessionError>::append(
        void *a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7)
{
  __int64 v7; // rbx
  void *v8; // rdi

  _cxa_begin_catch(a1);
  while ( a7 != v7 )
  {
    v8 = *(void **)(v7 - 8);
    if ( v8 )
      operator delete(v8);
    v7 -= 8;
  }
  _cxa_rethrow();
}
