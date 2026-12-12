// EA 0x4db4a0 _ZN9tunDevice17handleWriteNotifyEv
void __fastcall tunDevice::handleWriteNotify(tunDevice *this)
{
  QListData *v1; // rbp
  _DWORD *v2; // rax
  volatile signed __int32 **v3; // r14
  volatile signed __int32 v4; // edx
  volatile signed __int32 *v5; // rax
  __int64 v6; // rdx
  int v7; // eax
  unsigned int v8; // r14d
  _DWORD *v9; // rax
  __int64 *v10; // rax
  _DWORD *v11; // rax
  int *v12; // rbx
  __int64 v13; // rax
  __int64 v14; // r12
  char *v15; // rax
  __int64 v16; // rax
  __int64 v17; // rax
  _QWORD *v18; // r15
  _QWORD *v19; // r15
  __int64 v20; // [rsp+8h] [rbp-60h] BYREF
  __int64 v21; // [rsp+10h] [rbp-58h]
  __int64 v22; // [rsp+18h] [rbp-50h]
  __int64 v23; // [rsp+20h] [rbp-48h]
  char *v24; // [rsp+28h] [rbp-40h]

  v1 = (tunDevice *)((char *)this + 80);
  while ( 1 )
  {
    v9 = *((_DWORD **)this + 10);
    if ( v9[2] == v9[3] )
    {
      QSocketNotifier::setEnabled(*((QSocketNotifier **)this + 15), 0);
      return;
    }
    if ( *v9 > 1u )
    {
      QList<QByteArray>::detach_helper(v1, (unsigned int)v9[1]);
      v9 = *((_DWORD **)this + 10);
    }
    v10 = (__int64 *)&v9[2 * v9[2] + 4];
    v21 = *v10;
    *v10 = (__int64)&QArrayData::shared_null;
    v11 = *((_DWORD **)this + 10);
    if ( *v11 > 1u )
      QList<QByteArray>::detach_helper(v1, (unsigned int)v11[1]);
    v2 = *((_DWORD **)this + 10);
    v3 = (volatile signed __int32 **)&v2[2 * v2[2] + 4];
    if ( *v2 > 1u )
    {
      QList<QByteArray>::detach_helper(v1, (unsigned int)v2[1]);
      v3 = (volatile signed __int32 **)(*((_QWORD *)this + 10) + 8LL * *(int *)(*((_QWORD *)this + 10) + 8LL) + 16);
    }
    v4 = **v3;
    if ( !v4 || v4 != -1 && !_InterlockedSub(*v3, 1u) )
      QArrayData::deallocate(*v3, 1, 8);
    QListData::erase(v1, (void **)v3);
    v6 = v21;
    v21 = *((_QWORD *)this + 272);
    v5 = (volatile signed __int32 *)v21;
    *((_QWORD *)this + 272) = v6;
    if ( !*v5 || *v5 != -1 && !_InterlockedSub(v5, 1u) )
      QArrayData::deallocate(v21, 1, 8);
    v7 = write(
           *((_DWORD *)this + 24),
           (const void *)(*(_QWORD *)(*((_QWORD *)this + 272) + 16LL) + *((_QWORD *)this + 272)),
           *(unsigned int *)(*((_QWORD *)this + 272) + 4LL));
    v8 = v7;
    if ( v7 < 0 )
      break;
    if ( v7 != *(_DWORD *)(*((_QWORD *)this + 272) + 4LL) )
    {
      v21 = 2;
      v22 = 0;
      v23 = 0;
      v24 = "default";
      QMessageLogger::debug((QMessageLogger *)&v20);
      v17 = v20;
      if ( *(int *)(v20 + 40) > 1 )
        *(_DWORD *)(v20 + 72) |= 1u;
      *(_BYTE *)(v17 + 32) = 0;
      v18 = (_QWORD *)QDebug::operator<<(&v20, "Write of ");
      QTextStream::operator<<(*v18, *(unsigned int *)(*((_QWORD *)this + 272) + 4LL));
      if ( *(_BYTE *)(*v18 + 32LL) )
        QTextStream::operator<<(*v18, 32);
      v19 = (_QWORD *)QDebug::operator<<(v18, " bytes to TUN device failed, written only ");
      QTextStream::operator<<(*v19, v8);
      if ( *(_BYTE *)(*v19 + 32LL) )
        QTextStream::operator<<(*v19, 32);
      QDebug::operator<<(v19, " bytes from buffer");
      QDebug::~QDebug((QDebug *)&v20);
    }
  }
  v12 = __errno_location();
  if ( *v12 != 11 )
  {
    v21 = 2;
    v24 = "default";
    v22 = 0;
    v23 = 0;
    QMessageLogger::debug((QMessageLogger *)&v20);
    v13 = v20;
    if ( *(int *)(v20 + 40) > 1 )
      *(_DWORD *)(v20 + 72) |= 1u;
    *(_BYTE *)(v13 + 32) = 0;
    v14 = QDebug::operator<<(&v20, "Error write to TUN device (");
    v15 = strerror(*v12);
    v16 = QDebug::operator<<(v14, v15);
    QDebug::operator<<(v16, ")");
    QDebug::~QDebug((QDebug *)&v20);
  }
}
