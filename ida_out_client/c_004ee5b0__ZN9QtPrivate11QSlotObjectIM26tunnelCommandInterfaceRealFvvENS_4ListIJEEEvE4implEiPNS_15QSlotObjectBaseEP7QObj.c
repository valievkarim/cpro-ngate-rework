// EA 0x4ee5b0 _ZN9QtPrivate11QSlotObjectIM26tunnelCommandInterfaceRealFvvENS_4ListIJEEEvE4implEiPNS_15QSlotObjectBaseEP7QObjectPPvPb
void __fastcall QtPrivate::QSlotObject<void (tunnelCommandInterfaceReal::*)(void),QtPrivate::List<>,void>::impl(
        int a1,
        _QWORD *a2,
        __int64 a3,
        _QWORD *a4,
        bool *a5)
{
  bool v5; // al
  char *v6; // rax
  _QWORD *v7; // rdx
  _QWORD *v8; // rdi

  switch ( a1 )
  {
    case 1:
      v6 = (char *)a2[2];
      v7 = (_QWORD *)(a2[3] + a3);
      v8 = v7;
      if ( ((unsigned __int8)v6 & 1) != 0 )
      {
        v7 = (_QWORD *)*v7;
        v6 = *(char **)&v6[(_QWORD)v7 - 1];
      }
      ((void (__fastcall *)(_QWORD *, _QWORD *, _QWORD *, _QWORD *, bool *, _QWORD *))v6)(v8, a2, v7, a4, a5, a2);
      break;
    case 2:
      v5 = 0;
      if ( *a4 == a2[2] )
        v5 = *a4 == 0 || a4[1] == a2[3];
      *a5 = v5;
      break;
    case 0:
      if ( a2 )
        operator delete(a2);
      break;
  }
}
