// EA 0x4daf60 _ZN9tunDevice10readPacketER10QByteArray
__int64 __fastcall tunDevice::readPacket(tunDevice *this, volatile signed __int32 **a2)
{
  _DWORD *v2; // rdx
  int v3; // eax
  int v4; // ecx
  volatile signed __int32 **v5; // rax
  _DWORD *v6; // rax
  _DWORD *v7; // rax
  void **v8; // r12
  volatile signed __int32 *v9; // rax
  int v10; // edx
  volatile signed __int32 *v11; // rax
  volatile signed __int32 *v12; // rdx
  volatile signed __int32 *v14; // [rsp+0h] [rbp-30h]
  volatile signed __int32 *v15; // [rsp+0h] [rbp-30h]

  v2 = *((_DWORD **)this + 11);
  v3 = v2[3];
  v4 = v2[2];
  if ( v3 == v4 )
    return 0;
  if ( v3 - v4 == 1024 )
  {
    QSocketNotifier::setEnabled(*((QSocketNotifier **)this + 14), 1);
    v2 = *((_DWORD **)this + 11);
  }
  if ( *v2 > 1u )
    QList<QByteArray>::detach_helper((char *)this + 88, *(unsigned int *)(*((_QWORD *)this + 11) + 4LL));
  v5 = (volatile signed __int32 **)(*((_QWORD *)this + 11) + 8LL * *(int *)(*((_QWORD *)this + 11) + 8LL) + 16);
  v14 = *v5;
  *v5 = (volatile signed __int32 *)&QArrayData::shared_null;
  v6 = *((_DWORD **)this + 11);
  if ( *v6 > 1u )
    QList<QByteArray>::detach_helper((char *)this + 88, (unsigned int)v6[1]);
  v7 = *((_DWORD **)this + 11);
  v8 = (void **)&v7[2 * v7[2] + 4];
  if ( *v7 > 1u )
  {
    QList<QByteArray>::detach_helper((char *)this + 88, (unsigned int)v7[1]);
    v8 = (void **)(*((_QWORD *)this + 11) + 8LL * *(int *)(*((_QWORD *)this + 11) + 8LL) + 16);
    v9 = (volatile signed __int32 *)*v8;
    v10 = *(_DWORD *)*v8;
    if ( v10 )
      goto LABEL_10;
LABEL_17:
    QArrayData::deallocate(*v8, 1, 8);
    goto LABEL_12;
  }
  v9 = (volatile signed __int32 *)*v8;
  v10 = *(_DWORD *)*v8;
  if ( !v10 )
    goto LABEL_17;
LABEL_10:
  if ( v10 != -1 && !_InterlockedSub(v9, 1u) )
    goto LABEL_17;
LABEL_12:
  QListData::erase((tunDevice *)((char *)this + 88), v8);
  v12 = v14;
  v15 = *a2;
  v11 = *a2;
  *a2 = v12;
  if ( *v11 && (*v11 == -1 || _InterlockedSub(v11, 1u)) )
    return 1;
  QArrayData::deallocate(v15, 1, 8);
  return 1;
}
