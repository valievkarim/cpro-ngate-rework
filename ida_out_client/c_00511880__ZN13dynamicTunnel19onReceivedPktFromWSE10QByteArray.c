// EA 0x511880 _ZN13dynamicTunnel19onReceivedPktFromWSE10QByteArray
__int64 __fastcall dynamicTunnel::onReceivedPktFromWS(__int64 a1, __int64 a2)
{
  __int64 result; // rax
  __int64 v4; // rdi
  int v5; // edx
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 v8; // [rsp+8h] [rbp-80h]
  __int64 v9; // [rsp+10h] [rbp-78h] BYREF
  _BYTE v10[8]; // [rsp+18h] [rbp-70h] BYREF
  __int64 v11; // [rsp+20h] [rbp-68h] BYREF
  _BYTE v12[8]; // [rsp+28h] [rbp-60h] BYREF
  __int64 v13; // [rsp+30h] [rbp-58h]
  __int64 v14; // [rsp+38h] [rbp-50h]
  __int64 v15; // [rsp+40h] [rbp-48h]
  char *v16; // [rsp+48h] [rbp-40h]

  if ( *(_BYTE *)(Logger::globalInstance((Logger *)a1) + 48) )
  {
    v13 = 2;
    v16 = "default";
    v14 = 0;
    v15 = 0;
    QMessageLogger::debug((QMessageLogger *)&v9);
    v6 = v9;
    if ( *(int *)(v9 + 40) > 1 )
      *(_DWORD *)(v9 + 72) |= 1u;
    *(_BYTE *)(v6 + 32) = 0;
    v11 = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v5);
    QString::arg(v10, &v11, a1, 16, 16, 48);
    v7 = QDebug::operator<<(&v9, v10);
    v8 = QDebug::operator<<(v7, "Received packet from WebSocket connection:\n");
    hexDump((QByteArray *)v12);
    QDebug::operator<<(v8, v12);
    QString::~QString(v12);
    QString::~QString(v10);
    QString::~QString(&v11);
    QDebug::~QDebug((QDebug *)&v9);
  }
  result = *(unsigned int *)(a1 + 216);
  if ( (unsigned int)result <= 1 )
  {
    *(_QWORD *)(a1 + 48) += *(int *)(*(_QWORD *)a2 + 4LL);
    return QList<QByteArray>::append(a1 + 232);
  }
  else if ( (_DWORD)result == 2 )
  {
    v4 = *(_QWORD *)(a1 + 208);
    *(_QWORD *)(a1 + 48) += *(int *)(*(_QWORD *)a2 + 4LL);
    return (*(__int64 (__fastcall **)(__int64, __int64))(*(_QWORD *)v4 + 104LL))(v4, a2);
  }
  return result;
}
