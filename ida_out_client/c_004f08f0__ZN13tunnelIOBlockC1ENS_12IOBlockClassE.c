// EA 0x4f08f0 _ZN13tunnelIOBlockC1ENS_12IOBlockClassE
// Alternative name is '_ZN13tunnelIOBlockC2ENS_12IOBlockClassE'
void *__fastcall tunnelIOBlock::tunnelIOBlock(__int64 a1, char a2)
{
  *(_BYTE *)(a1 + 8) = a2;
  *(_QWORD *)a1 = off_DD7178;
  *(_QWORD *)(a1 + 16) = &QMapDataBase::shared_null;
  return &QMapDataBase::shared_null;
}
