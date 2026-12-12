// EA 0x4e4550 _ZN14tunnelResponseC1ENS_12ResponseTypeE
// Alternative name is '_ZN14tunnelResponseC2ENS_12ResponseTypeE'
void (__fastcall **__fastcall tunnelResponse::tunnelResponse(__int64 a1, char a2))(tunnelResponse *__hidden this)
{
  *(_BYTE *)(a1 + 8) = 1;
  *(_BYTE *)(a1 + 9) = a2;
  *(_QWORD *)(a1 + 16) = &QMapDataBase::shared_null;
  *(_QWORD *)a1 = off_CBCB40;
  return off_CBCB40;
}
