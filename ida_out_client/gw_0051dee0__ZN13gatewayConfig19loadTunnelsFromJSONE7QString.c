// EA 0x51dee0 _ZN13gatewayConfig19loadTunnelsFromJSONE7QString
// bad sp value at call has been detected, the output may be wrong!
__int64 __fastcall gatewayConfig::loadTunnelsFromJSON(gatewayConfig *a1, const QString *a2)
{
  unsigned int v2; // eax
  volatile signed __int32 *v3; // rdi
  unsigned int v4; // r12d
  signed __int32 v5; // et0
  _BYTE _0[16]; // [rsp+0h] [rbp+0h] BYREF
  volatile signed __int32 *vars10[7]; // [rsp+10h] [rbp+10h] BYREF

  QFile::QFile((QFile *)_0, a2);
  if ( !(unsigned __int8)QFile::open((QFile *)_0) )
    return gatewayConfig::loadTunnelsFromJSON(_0, 1);
  QIODevice::readAll((QIODevice *)vars10);
  v2 = gatewayConfig::parseFromJSon(a1, (QByteArray *)vars10);
  v3 = vars10[0];
  v4 = v2;
  if ( !*vars10[0] || *vars10[0] != -1 && (v5 = _InterlockedSub(vars10[0], 1u), v3 = vars10[0], !v5) )
    QArrayData::deallocate(v3, 1, 8);
  QFile::~QFile((QFile *)_0);
  return v4;
}
