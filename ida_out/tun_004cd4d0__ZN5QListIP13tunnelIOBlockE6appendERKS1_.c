// EA 0x4cd4d0 _ZN5QListIP13tunnelIOBlockE6appendERKS1_
__int64 __fastcall QList<tunnelIOBlock *>::append(QListData *a1, _QWORD *a2)
{
  __int64 v4; // rax
  __int64 v5; // rdx
  char *v6; // r13
  __int64 v7; // rax
  __int64 v8; // rdx
  volatile signed __int32 *v9; // r12
  __int64 v10; // rax
  __int64 v11; // rcx
  __int64 v12; // rdi
  __int64 v13; // rsi
  __int64 v14; // rcx
  __int64 v15; // rcx
  char *v16; // rsi
  char *v17; // rdi
  volatile signed __int32 v18; // eax
  __int64 result; // rax
  __int64 v20; // rbx
  int v21[11]; // [rsp+Ch] [rbp-2Ch] BYREF

  v4 = *(_QWORD *)a1;
  if ( **(_DWORD **)a1 > 1u )
  {
    v5 = *(int *)(v4 + 8);
    v21[0] = 0x7FFFFFFF;
    v6 = (char *)(v4 + 8 * v5 + 16);
    v7 = QListData::detach_grow(a1, v21, 1);
    v8 = v21[0];
    v9 = (volatile signed __int32 *)v7;
    v10 = *(_QWORD *)a1;
    v11 = *(int *)(*(_QWORD *)a1 + 8LL);
    v12 = *(_QWORD *)a1 + 16LL;
    v13 = 8 * v11;
    v14 = v21[0] + v11;
    if ( v6 != (char *)(v12 + v13) && 8 * v14 - v13 > 0 )
    {
      memcpy((void *)(v12 + v13), v6, 8 * v14 - v13);
      v10 = *(_QWORD *)a1;
      v8 = v21[0];
      v12 = *(_QWORD *)a1 + 16LL;
      v14 = v21[0] + (__int64)*(int *)(*(_QWORD *)a1 + 8LL);
    }
    v15 = 8 * v14 + 8;
    v16 = &v6[8 * v8];
    v17 = (char *)(v15 + v12);
    if ( v16 == v17 || 8LL * *(int *)(v10 + 12) - v15 <= 0 )
    {
      v18 = *v9;
      if ( *v9 )
      {
LABEL_8:
        if ( v18 == -1 || _InterlockedSub(v9, 1u) )
          goto LABEL_11;
      }
    }
    else
    {
      memcpy(v17, v16, 8LL * *(int *)(v10 + 12) - v15);
      v18 = *v9;
      if ( *v9 )
        goto LABEL_8;
    }
    QListData::dispose((void *)v9);
LABEL_11:
    result = v21[0] + (__int64)*(int *)(*(_QWORD *)a1 + 8LL);
    *(_QWORD *)(*(_QWORD *)a1 + 8 * result + 16) = *a2;
    return result;
  }
  v20 = *a2;
  result = QListData::append(a1);
  *(_QWORD *)result = v20;
  return result;
}
