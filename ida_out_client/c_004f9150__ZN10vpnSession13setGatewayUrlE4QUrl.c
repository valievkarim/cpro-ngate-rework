// EA 0x4f9150 _ZN10vpnSession13setGatewayUrlE4QUrl
__int64 __fastcall vpnSession::setGatewayUrl(__int64 a1)
{
  __int64 v1; // rbp
  __int64 v2; // rax
  _QWORD v4[4]; // [rsp+18h] [rbp-20h] BYREF

  v1 = a1 + 16;
  if ( (a1 & 1) == 0 )
  {
    v1 |= 1uLL;
    QReadWriteLock::lockForWrite((QReadWriteLock *)((a1 + 16) & 0xFFFFFFFFFFFFFFFELL));
  }
  QUrl::operator=(a1 + 88);
  QHostAddress::QHostAddress((QHostAddress *)v4);
  v2 = *(_QWORD *)(a1 + 96);
  *(_QWORD *)(a1 + 96) = v4[0];
  v4[0] = v2;
  QHostAddress::~QHostAddress((QHostAddress *)v4);
  return QReadWriteLock::unlock((QReadWriteLock *)(v1 & 0xFFFFFFFFFFFFFFFELL));
}
