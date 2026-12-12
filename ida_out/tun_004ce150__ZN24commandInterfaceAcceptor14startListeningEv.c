// EA 0x4ce150 _ZN24commandInterfaceAcceptor14startListeningEv
__int64 __fastcall commandInterfaceAcceptor::startListening(commandInterfaceAcceptor *this, __int64 a2, int a3)
{
  volatile signed __int32 *v4; // rdi
  signed __int32 v5; // et0
  QLocalServer *v6; // rbp
  int v7; // edx
  unsigned int v8; // eax
  volatile signed __int32 *v9; // rdi
  unsigned int v10; // r12d
  signed __int32 v11; // et0
  __int64 v13; // rax
  unsigned int v14; // eax
  _BYTE v15[8]; // [rsp+8h] [rbp-60h] BYREF
  __int64 v16; // [rsp+10h] [rbp-58h] BYREF
  _BYTE v17[8]; // [rsp+18h] [rbp-50h] BYREF
  volatile signed __int32 *v18[9]; // [rsp+20h] [rbp-48h] BYREF

  v18[0] = (volatile signed __int32 *)QString::fromAscii_helper(
                                        (QString *)"/tmp/ngatetuncmdint",
                                        (const char *)0x13,
                                        a3);
  QLocalServer::removeServer((QLocalServer *)v18, (const QString *)0x13);
  v4 = v18[0];
  if ( !*v18[0] || *v18[0] != -1 && (v5 = _InterlockedSub(v18[0], 1u), v4 = v18[0], !v5) )
    QArrayData::deallocate(v4, 2, 8);
  v6 = (commandInterfaceAcceptor *)((char *)this + 16);
  QLocalServer::setSocketOptions(v6, 7);
  v18[0] = (volatile signed __int32 *)QString::fromAscii_helper(
                                        (QString *)"/tmp/ngatetuncmdint",
                                        (const char *)0x13,
                                        v7);
  v8 = QLocalServer::listen(v6, (const QString *)v18);
  v9 = v18[0];
  v10 = v8;
  if ( !*v18[0] || *v18[0] != -1 && (v11 = _InterlockedSub(v18[0], 1u), v9 = v18[0], !v11) )
    QArrayData::deallocate(v9, 2, 8);
  v18[0] = (volatile signed __int32 *)2;
  v18[1] = nullptr;
  v18[2] = nullptr;
  v18[3] = (volatile signed __int32 *)"default";
  QMessageLogger::debug((QMessageLogger *)v17);
  if ( (_BYTE)v10 )
  {
    QDebug::operator<<(v17, "Started listener for command interface connections");
  }
  else
  {
    v13 = *(_QWORD *)QDebug::operator<<(v17, "Unable to start listener for command interface connections (");
    ++*(_DWORD *)(v13 + 24);
    v16 = v13;
    v14 = QLocalServer::serverError(v6);
    operator<<(v15, &v16, v14);
    QDebug::operator<<(v15, ")");
    QDebug::~QDebug((QDebug *)v15);
    QDebug::~QDebug((QDebug *)&v16);
  }
  QDebug::~QDebug((QDebug *)v17);
  return v10;
}
