// EA 0x5010d0 _ZN10vpnSession9getTunnelEi
__int64 __fastcall vpnSession::getTunnel(vpnSession *this, int a2)
{
  volatile signed __int32 *v2; // rax
  __int64 v3; // r12
  char *v5; // r12
  QtPrivate::RefCount *v6; // r13
  __int64 v7; // rax
  char *v8; // rdi
  signed __int64 v9; // rdx
  char v10; // r8
  void *ptr; // [rsp+0h] [rbp+0h] BYREF
  _QWORD vars8[6]; // [rsp+8h] [rbp+8h] BYREF

  vars8[0] = &QArrayData::shared_null;
  ptr = &QListData::shared_null;
  qt_qFindChildren_helper(this, vars8, &tunnel::staticMetaObject, &ptr, 1);
  QString::~QString(vars8);
  v2 = (volatile signed __int32 *)ptr;
  if ( a2 >= *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2) )
  {
    v3 = 0;
  }
  else
  {
    if ( *(_DWORD *)ptr > 1u )
    {
      v5 = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
      v6 = (QtPrivate::RefCount *)QListData::detach((QListData *)&ptr, *((_DWORD *)ptr + 1));
      v7 = 8LL * *((int *)ptr + 2);
      v8 = (char *)ptr + v7 + 16;
      if ( v5 != v8 )
      {
        v9 = 8LL * *((int *)ptr + 3) - v7;
        if ( v9 > 0 )
          memcpy(v8, v5, v9);
      }
      v10 = QtPrivate::RefCount::deref(v6);
      v2 = (volatile signed __int32 *)ptr;
      if ( !v10 )
      {
        QListData::dispose(v6);
        v2 = (volatile signed __int32 *)ptr;
      }
    }
    v3 = *(_QWORD *)&v2[2 * *((int *)v2 + 2) + 4 + 2 * (__int64)a2];
  }
  if ( *v2 && (*v2 == -1 || _InterlockedSub(v2, 1u)) )
    return v3;
  QListData::dispose(ptr);
  return v3;
}
