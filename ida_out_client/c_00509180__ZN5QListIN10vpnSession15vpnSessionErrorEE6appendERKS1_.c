// EA 0x509180 _ZN5QListIN10vpnSession15vpnSessionErrorEE6appendERKS1_
_DWORD *__fastcall QList<vpnSession::vpnSessionError>::append(QListData *a1, _DWORD *a2)
{
  __int64 v4; // rax
  __int64 v5; // rdx
  _DWORD **v6; // rbp
  __int64 v7; // rax
  __int64 v8; // rdx
  __int64 v9; // rsi
  int *v10; // r15
  __int64 v11; // rax
  __int64 v12; // rcx
  __int64 v13; // rbx
  __int64 v14; // rax
  __int64 v15; // r13
  _DWORD *v16; // rax
  _DWORD *v17; // rdx
  __int64 v18; // rax
  __int64 v19; // r13
  _DWORD **v20; // rbp
  __int64 v21; // rbx
  _DWORD *v22; // rax
  _DWORD *v23; // rdx
  _QWORD *v24; // rbx
  _DWORD *result; // rax
  __int64 v26; // rbx
  __int64 v27; // rbp
  void *v28; // rdi
  _DWORD **v29; // [rsp+0h] [rbp-58h]
  int v30[15]; // [rsp+1Ch] [rbp-3Ch] BYREF

  v4 = *(_QWORD *)a1;
  if ( **(_DWORD **)a1 <= 1u )
  {
    v24 = (_QWORD *)QListData::append(a1);
    result = (_DWORD *)operator new(4u);
  }
  else
  {
    v5 = *(int *)(v4 + 8);
    v30[0] = 0x7FFFFFFF;
    v6 = (_DWORD **)(v4 + 8 * v5 + 16);
    v29 = v6;
    v7 = QListData::detach_grow(a1, v30, 1);
    v8 = *(_QWORD *)a1;
    v9 = v30[0];
    v10 = (int *)v7;
    v11 = *(int *)(*(_QWORD *)a1 + 8LL);
    v12 = *(_QWORD *)a1 + 16LL;
    v13 = v12 + 8 * v11;
    v14 = v30[0] + v11;
    v15 = v12 + 8 * v14;
    if ( v13 != v15 )
    {
      do
      {
        v16 = (_DWORD *)operator new(4u);
        v17 = *v6;
        v13 += 8;
        ++v6;
        *v16 = *v17;
        *(_QWORD *)(v13 - 8) = v16;
      }
      while ( v15 != v13 );
      v8 = *(_QWORD *)a1;
      v9 = v30[0];
      v12 = *(_QWORD *)a1 + 16LL;
      v14 = v30[0] + (__int64)*(int *)(*(_QWORD *)a1 + 8LL);
    }
    v18 = v12 + 8 * v14 + 8;
    v19 = v12 + 8LL * *(int *)(v8 + 12);
    v20 = &v29[v9];
    if ( v19 != v18 )
    {
      v21 = v18;
      do
      {
        v22 = (_DWORD *)operator new(4u);
        v23 = *v20;
        v21 += 8;
        ++v20;
        *v22 = *v23;
        *(_QWORD *)(v21 - 8) = v22;
      }
      while ( v19 != v21 );
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v10) )
    {
      v26 = (__int64)&v10[2 * v10[3] + 4];
      v27 = (__int64)&v10[2 * v10[2] + 4];
      while ( v27 != v26 )
      {
        v28 = *(void **)(v26 - 8);
        v26 -= 8;
        if ( v28 )
          operator delete(v28);
      }
      QListData::dispose(v10);
    }
    v24 = (_QWORD *)(*(_QWORD *)a1 + 8 * (v30[0] + (__int64)*(int *)(*(_QWORD *)a1 + 8LL)) + 16);
    result = (_DWORD *)operator new(4u);
  }
  *result = *a2;
  *v24 = result;
  return result;
}
