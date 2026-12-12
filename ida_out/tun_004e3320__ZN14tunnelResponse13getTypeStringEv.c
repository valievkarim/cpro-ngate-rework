// EA 0x4e3320 _ZN14tunnelResponse13getTypeStringEv
tunnelResponse *__fastcall tunnelResponse::getTypeString(tunnelResponse *this, __int64 a2, int a3)
{
  char v3; // al

  v3 = *(_BYTE *)(a2 + 9);
  if ( v3 == 1 )
  {
    *(_QWORD *)this = QString::fromAscii_helper((QString *)"Ok\n", (const char *)3, a3);
    return this;
  }
  else if ( v3 == 2 )
  {
    *(_QWORD *)this = QString::fromAscii_helper((QString *)"Failed\n", (const char *)7, a3);
    return this;
  }
  else
  {
    if ( v3 )
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"ErrorType\n", (const char *)0xA, a3);
    else
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"Unknown\n", (const char *)8, a3);
    return this;
  }
}
