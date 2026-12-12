// EA 0x4e33b0 _ZN12tunnelPacket13getTypeStringEv
tunnelPacket *__fastcall tunnelPacket::getTypeString(tunnelPacket *this, __int64 a2, int a3)
{
  char v3; // al

  v3 = *(_BYTE *)(a2 + 9);
  if ( v3 )
  {
    if ( v3 == 1 )
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"NetPacket", (const char *)9, a3);
    else
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"ErrorType", (const char *)9, a3);
    return this;
  }
  else
  {
    *(_QWORD *)this = QString::fromAscii_helper((QString *)"Unknown", (const char *)7, a3);
    return this;
  }
}
