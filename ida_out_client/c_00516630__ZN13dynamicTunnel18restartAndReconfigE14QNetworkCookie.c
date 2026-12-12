// EA 0x516630 _ZN13dynamicTunnel18restartAndReconfigE14QNetworkCookie
void __fastcall dynamicTunnel::restartAndReconfig(__int64 a1, const QNetworkCookie *a2)
{
  int v3; // edx
  __int64 v4; // rax
  volatile signed __int32 *v5; // rdi
  signed __int32 v6; // et0
  __int64 v7; // [rsp+8h] [rbp-70h] BYREF
  __int64 v8; // [rsp+10h] [rbp-68h] BYREF
  volatile signed __int32 *v9; // [rsp+18h] [rbp-60h] BYREF
  _QWORD v10[11]; // [rsp+20h] [rbp-58h] BYREF

  v10[3] = "default";
  v10[0] = 2;
  v10[1] = 0;
  v10[2] = 0;
  QMessageLogger::debug((QMessageLogger *)&v7);
  v4 = v7;
  if ( *(int *)(v7 + 40) > 1 )
    *(_DWORD *)(v7 + 72) |= 1u;
  *(_BYTE *)(v4 + 32) = 0;
  v9 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v3);
  QString::arg(&v8, &v9, a1, 16, 16, 48);
  QDebug::putString((QDebug *)&v7, (const QChar *)(*(_QWORD *)(v8 + 16) + v8), *(unsigned int *)(v8 + 4));
  if ( *(_BYTE *)(v7 + 32) )
    QTextStream::operator<<(v7, 32);
  QDebug::operator<<(&v7, "Planning tunnel reconfiguration after restart");
  QString::~QString(&v8);
  v5 = v9;
  if ( !*v9 || *v9 != -1 && (v6 = _InterlockedSub(v9, 1u), v5 = v9, !v6) )
    QArrayData::deallocate(v5, 2, 8);
  QDebug::~QDebug((QDebug *)&v7);
  QNetworkCookie::QNetworkCookie((QNetworkCookie *)v10, a2);
  dynamicTunnel::restart(a1, (__int64)v10);
  QNetworkCookie::~QNetworkCookie((QNetworkCookie *)v10);
}
