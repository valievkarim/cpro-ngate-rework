// EA 0x4cecd0 _ZN24commandInterfaceInstance17handleSocketErrorEN12QLocalSocket16LocalSocketErrorE
void __fastcall commandInterfaceInstance::handleSocketError(__int64 a1, unsigned int a2)
{
  int v3; // edx
  __int64 v4; // rax
  __int64 v5; // rax
  volatile signed __int32 *v6; // rdi
  signed __int32 v7; // et0
  volatile signed __int32 *v8; // rdi
  int v9; // eax
  signed __int32 v10; // et0
  _BYTE v11[8]; // [rsp+10h] [rbp-80h] BYREF
  __int64 v12; // [rsp+18h] [rbp-78h] BYREF
  __int64 v13; // [rsp+20h] [rbp-70h] BYREF
  volatile signed __int32 *v14; // [rsp+28h] [rbp-68h] BYREF
  _QWORD v15[12]; // [rsp+30h] [rbp-60h] BYREF

  if ( a2 != 1 )
  {
    v15[4] = "default";
    v15[1] = 2;
    v15[2] = 0;
    v15[3] = 0;
    QMessageLogger::debug((QMessageLogger *)&v13);
    v4 = v13;
    if ( *(int *)(v13 + 40) > 1 )
      *(_DWORD *)(v13 + 72) |= 1u;
    *(_BYTE *)(v4 + 32) = 0;
    v15[0] = QString::fromAscii_helper((QString *)"  Ix%1 ", (const char *)7, v3);
    QString::arg(&v14, v15, a1, 16, 16, 48);
    QDebug::putString((QDebug *)&v13, (const QChar *)((char *)v14 + *((_QWORD *)v14 + 2)), *((unsigned int *)v14 + 1));
    if ( *(_BYTE *)(v13 + 32) )
      QTextStream::operator<<(v13, 32);
    v5 = *(_QWORD *)QDebug::operator<<(&v13, "Error on command interface local socket (pipe) (");
    ++*(_DWORD *)(v5 + 24);
    v12 = v5;
    operator<<(v11, &v12, a2);
    QDebug::operator<<(v11, ")");
    QDebug::~QDebug((QDebug *)v11);
    QDebug::~QDebug((QDebug *)&v12);
    v6 = v14;
    if ( *v14 && (*v14 == -1 || (v7 = _InterlockedSub(v14, 1u), v6 = v14, v7)) )
    {
      v8 = (volatile signed __int32 *)v15[0];
      v9 = *(_DWORD *)v15[0];
      if ( *(_DWORD *)v15[0] )
      {
LABEL_10:
        if ( v9 == -1 )
          goto LABEL_12;
        v10 = _InterlockedSub(v8, 1u);
        v8 = (volatile signed __int32 *)v15[0];
        if ( v10 )
          goto LABEL_12;
      }
    }
    else
    {
      QArrayData::deallocate(v6, 2, 8);
      v8 = (volatile signed __int32 *)v15[0];
      v9 = *(_DWORD *)v15[0];
      if ( *(_DWORD *)v15[0] )
        goto LABEL_10;
    }
    QArrayData::deallocate(v8, 2, 8);
LABEL_12:
    QDebug::~QDebug((QDebug *)&v13);
    QLocalSocket::disconnectFromServer(*(QLocalSocket **)(a1 + 16));
  }
}
