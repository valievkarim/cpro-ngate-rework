// EA 0x4f8c70 _ZN12tunnelPacketC1ENS_10PacketTypeE
// Alternative name is '_ZN12tunnelPacketC2ENS_10PacketTypeE'
void (__fastcall **__fastcall tunnelPacket::tunnelPacket(__int64 a1, char a2))(tunnelPacket *__hidden this)
{
  *(_BYTE *)(a1 + 8) = 2;
  *(_BYTE *)(a1 + 9) = a2;
  *(_QWORD *)(a1 + 16) = QMapDataBase::shared_null;
  *(_QWORD *)a1 = off_DD71A0;
  return off_DD71A0;
}
