// EA 0x4cd950 _ZN24commandInterfaceInstance16handleDisconnectEv
__int64 __fastcall commandInterfaceInstance::handleDisconnect(commandInterfaceInstance *this)
{
  int v2; // edx
  __int64 v3; // rax
  __int64 v4; // r15
  volatile signed __int32 *v5; // rdi
  signed __int32 v6; // et0
  __int64 v7; // rdi
  volatile signed __int32 *v8; // rdi
  volatile signed __int32 v9; // eax
  signed __int32 v10; // et0
  volatile signed __int32 *v11; // rdi
  volatile signed __int32 v12; // eax
  signed __int32 v13; // et0
  __int64 v15; // [rsp+0h] [rbp-78h] BYREF
  __int64 v16; // [rsp+8h] [rbp-70h] BYREF
  volatile signed __int32 *v17; // [rsp+10h] [rbp-68h] BYREF
  volatile signed __int32 *v18[12]; // [rsp+18h] [rbp-60h] BYREF

  v18[4] = (volatile signed __int32 *)"default";
  v18[1] = (volatile signed __int32 *)2;
  v18[2] = nullptr;
  v18[3] = nullptr;
  QMessageLogger::debug((QMessageLogger *)&v15);
  v3 = v15;
  if ( *(int *)(v15 + 40) > 1 )
    *(_DWORD *)(v15 + 72) |= 1u;
  *(_BYTE *)(v3 + 32) = 0;
  v17 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"  Ix%1 ", (const char *)7, v2);
  QString::arg(&v16, &v17, this, 16, 16, 48);
  QDebug::putString((QDebug *)&v15, (const QChar *)(*(_QWORD *)(v16 + 16) + v16), *(unsigned int *)(v16 + 4));
  v4 = v15;
  if ( *(_BYTE *)(v15 + 32) )
  {
    QTextStream::operator<<(v15, 32);
    v4 = v15;
  }
  QString::fromUtf8_helper((QString *)v18, " Peer closed interface connection", 33);
  QTextStream::operator<<(v4, v18);
  v5 = v18[0];
  if ( *v18[0] && (*v18[0] == -1 || (v6 = _InterlockedSub(v18[0], 1u), v5 = v18[0], v6)) )
  {
    v7 = v15;
    if ( !*(_BYTE *)(v15 + 32) )
      goto LABEL_9;
  }
  else
  {
    QArrayData::deallocate(v5, 2, 8);
    v7 = v15;
    if ( !*(_BYTE *)(v15 + 32) )
    {
LABEL_9:
      v8 = (volatile signed __int32 *)v16;
      v9 = *(_DWORD *)v16;
      if ( !*(_DWORD *)v16 )
        goto LABEL_18;
      goto LABEL_10;
    }
  }
  QTextStream::operator<<(v7, 32);
  v8 = (volatile signed __int32 *)v16;
  v9 = *(_DWORD *)v16;
  if ( !*(_DWORD *)v16 )
    goto LABEL_18;
LABEL_10:
  if ( v9 != -1 )
  {
    v10 = _InterlockedSub(v8, 1u);
    v8 = (volatile signed __int32 *)v16;
    if ( !v10 )
    {
LABEL_18:
      QArrayData::deallocate(v8, 2, 8);
      v11 = v17;
      v12 = *v17;
      if ( *v17 )
        goto LABEL_13;
LABEL_19:
      QArrayData::deallocate(v11, 2, 8);
      goto LABEL_15;
    }
  }
  v11 = v17;
  v12 = *v17;
  if ( !*v17 )
    goto LABEL_19;
LABEL_13:
  if ( v12 != -1 )
  {
    v13 = _InterlockedSub(v11, 1u);
    v11 = v17;
    if ( !v13 )
      goto LABEL_19;
  }
LABEL_15:
  QDebug::~QDebug((QDebug *)&v15);
  return QObject::deleteLater(this);
}
