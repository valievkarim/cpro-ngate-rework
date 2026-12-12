// EA 0x51a150 dynamicTunnelConfig::operator==(dynamicTunnelConfig const&)const
__int64 __fastcall dynamicTunnelConfig::operator==(__int64 a1, __int64 a2)
{
  return (unsigned int)QJsonObject::operator!=(a1, a2) ^ 1;
}
