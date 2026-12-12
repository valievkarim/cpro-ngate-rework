// EA 0x4e4580 _ZN13tunnelCommandC1ENS_11CommandTypeE
// Alternative name is '_ZN13tunnelCommandC2ENS_11CommandTypeE'
void (__fastcall **__fastcall tunnelCommand::tunnelCommand(__int64 a1, char a2))(tunnelCommand *__hidden this)
{
  *(_BYTE *)(a1 + 8) = 0;
  *(_BYTE *)(a1 + 9) = a2;
  *(_QWORD *)(a1 + 16) = &QMapDataBase::shared_null;
  *(_QWORD *)a1 = off_CBC9E8;
  return off_CBC9E8;
}
