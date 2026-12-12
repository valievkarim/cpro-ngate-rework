// EA 0x4fed70 _ZN10vpnSession14destroyTunnelsEv
void __fastcall vpnSession::destroyTunnels(vpnSession *this)
{
  void **v1; // r8
  volatile __int32 *v2; // rdx
  char *v3; // rax
  char *v4; // rdx
  char *v5; // rdi
  __int64 v6; // rax
  char *v7; // rax
  void *v8; // rdi
  signed __int32 v9; // et0
  void *v10; // rdi
  signed __int32 v11; // et0
  char *v12; // rsi
  __int64 v13; // rcx
  unsigned int v14; // eax
  void *ptr; // [rsp+8h] [rbp-40h] BYREF
  void *v16; // [rsp+10h] [rbp-38h] BYREF
  char *v17; // [rsp+18h] [rbp-30h]
  char *v18; // [rsp+20h] [rbp-28h]
  int v19; // [rsp+28h] [rbp-20h]

  v16 = &QArrayData::shared_null;
  ptr = &QListData::shared_null;
  qt_qFindChildren_helper(this, &v16, &dynamicTunnel::staticMetaObject, &ptr, 1);
  QString::~QString(&v16);
  v2 = (volatile __int32 *)((char *)this + 24);
  if ( *((_DWORD *)ptr + 2) == *((_DWORD *)ptr + 3) )
  {
    v14 = *((_DWORD *)this + 6);
    if ( v14 > 9 )
    {
      if ( v14 - 12 > 2 )
        goto LABEL_11;
    }
    else if ( v14 <= 7 )
    {
      goto LABEL_11;
    }
    vpnSession::logout(this, (__int64)&v16, (int)v2);
    goto LABEL_11;
  }
  _InterlockedExchange(v2, 10);
  QMetaObject::activate(this, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)5, 0, v1);
  v3 = (char *)ptr;
  v16 = ptr;
  if ( *(_DWORD *)ptr )
  {
    if ( *(_DWORD *)ptr != -1 )
    {
      _InterlockedAdd((volatile signed __int32 *)ptr, 1u);
      v3 = (char *)v16;
      v4 = (char *)v16 + 16;
      v5 = (char *)v16 + 8 * *((int *)v16 + 2) + 16;
      goto LABEL_5;
    }
LABEL_18:
    v4 = v3 + 16;
    v5 = &v3[8 * *((int *)v3 + 2) + 16];
    goto LABEL_5;
  }
  QListData::detach((QListData *)&v16, *((_DWORD *)ptr + 1));
  v12 = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
  v3 = (char *)v16;
  v4 = (char *)v16 + 16;
  v13 = 8LL * *((int *)v16 + 2);
  v5 = (char *)v16 + v13 + 16;
  if ( v12 != v5 && 8LL * *((int *)v16 + 3) - v13 > 0 )
  {
    memcpy(v5, v12, 8LL * *((int *)v16 + 3) - v13);
    v3 = (char *)v16;
    goto LABEL_18;
  }
LABEL_5:
  v17 = v5;
  v6 = *((int *)v3 + 3);
  v19 = 1;
  v7 = &v4[8 * v6];
  v18 = v7;
  while ( v5 != v7 )
  {
    (*(void (__fastcall **)(_QWORD))(**(_QWORD **)v5 + 136LL))(*(_QWORD *)v5);
    v19 = 1;
    v7 = v18;
    v5 = v17 + 8;
    v17 += 8;
  }
  v8 = v16;
  if ( !*(_DWORD *)v16
    || *(_DWORD *)v16 != -1 && (v9 = _InterlockedSub((volatile signed __int32 *)v16, 1u), v8 = v16, !v9) )
  {
    QListData::dispose(v8);
  }
LABEL_11:
  v10 = ptr;
  if ( !*(_DWORD *)ptr
    || *(_DWORD *)ptr != -1 && (v11 = _InterlockedSub((volatile signed __int32 *)ptr, 1u), v10 = ptr, !v11) )
  {
    QListData::dispose(v10);
  }
}
