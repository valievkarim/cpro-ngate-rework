// EA 0x4f9090 _ZN12tunnelConfig18getTunnelRemoteURIEv
tunnelConfig *__fastcall tunnelConfig::getTunnelRemoteURI(tunnelConfig *this, __int64 a2, int a3)
{
  volatile signed __int32 *v4; // rdx
  volatile signed __int32 *v5; // rdi
  signed __int32 v6; // et0
  volatile signed __int32 *v8[3]; // [rsp+8h] [rbp-50h] BYREF
  _BYTE v9[56]; // [rsp+20h] [rbp-38h] BYREF

  v8[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"RemoteURI", (const char *)9, a3);
  v8[1] = (volatile signed __int32 *)QJsonObject::operator[](a2, v8);
  v8[2] = v4;
  QJsonValueRef::toValue((QJsonValueRef *)v9);
  QJsonValue::toString(this);
  QJsonValue::~QJsonValue((QJsonValue *)v9);
  v5 = v8[0];
  if ( *v8[0] )
  {
    if ( *v8[0] == -1 )
      return this;
    v6 = _InterlockedSub(v8[0], 1u);
    v5 = v8[0];
    if ( v6 )
      return this;
  }
  QArrayData::deallocate(v5, 2, 8);
  return this;
}
