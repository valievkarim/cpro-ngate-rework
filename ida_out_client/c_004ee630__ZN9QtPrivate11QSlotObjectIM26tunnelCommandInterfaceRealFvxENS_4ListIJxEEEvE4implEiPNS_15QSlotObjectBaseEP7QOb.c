// EA 0x4ee630 _ZN9QtPrivate11QSlotObjectIM26tunnelCommandInterfaceRealFvxENS_4ListIJxEEEvE4implEiPNS_15QSlotObjectBaseEP7QObjectPPvPb
void __fastcall QtPrivate::QSlotObject<void (tunnelCommandInterfaceReal::*)(long long),QtPrivate::List<long long>,void>::impl(
        int a1,
        _QWORD *a2,
        __int64 a3,
        __int64 a4,
        bool *a5)
{
  bool v5; // al
  char *v6; // rax
  _QWORD *v7; // rdx

  switch ( a1 )
  {
    case 1:
      v6 = (char *)a2[2];
      v7 = (_QWORD *)(a2[3] + a3);
      if ( ((unsigned __int8)v6 & 1) != 0 )
        v6 = *(char **)&v6[*v7 - 1];
      ((void (__fastcall *)(_QWORD *, _QWORD))v6)(v7, **(_QWORD **)(a4 + 8));
      break;
    case 2:
      v5 = 0;
      if ( *(_QWORD *)a4 == a2[2] )
        v5 = *(_QWORD *)a4 == 0 || *(_QWORD *)(a4 + 8) == a2[3];
      *a5 = v5;
      break;
    case 0:
      if ( a2 )
        operator delete(a2);
      break;
  }
}
