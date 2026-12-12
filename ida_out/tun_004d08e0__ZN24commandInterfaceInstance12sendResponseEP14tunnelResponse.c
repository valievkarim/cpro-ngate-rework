// EA 0x4d08e0 _ZN24commandInterfaceInstance12sendResponseEP14tunnelResponse
void __fastcall commandInterfaceInstance::sendResponse(commandInterfaceInstance *this, tunnelResponse *a2)
{
  QListData *v3; // rdi
  __int64 v5; // rax
  __int64 v6; // rdx
  char *v7; // r13
  __int64 v8; // rax
  __int64 v9; // rdx
  volatile signed __int32 *v10; // r12
  __int64 v11; // rax
  __int64 v12; // rcx
  __int64 v13; // rdi
  __int64 v14; // rsi
  __int64 v15; // rcx
  __int64 v16; // rcx
  char *v17; // rsi
  char *v18; // rdi
  volatile signed __int32 v19; // eax
  int v20[11]; // [rsp+Ch] [rbp-2Ch] BYREF

  v3 = (commandInterfaceInstance *)((char *)this + 72);
  v5 = *(_QWORD *)v3;
  if ( **(_DWORD **)v3 <= 1u )
  {
    *(_QWORD *)QListData::append(v3) = a2;
    goto LABEL_12;
  }
  v6 = *(int *)(v5 + 8);
  v20[0] = 0x7FFFFFFF;
  v7 = (char *)(v5 + 8 * v6 + 16);
  v8 = QListData::detach_grow(v3, v20, 1);
  v9 = v20[0];
  v10 = (volatile signed __int32 *)v8;
  v11 = *((_QWORD *)this + 9);
  v12 = *(int *)(v11 + 8);
  v13 = v11 + 16;
  v14 = 8 * v12;
  v15 = v20[0] + v12;
  if ( v7 != (char *)(v11 + 16 + v14) && 8 * v15 - v14 > 0 )
  {
    memcpy((void *)(v11 + 16 + v14), v7, 8 * v15 - v14);
    v11 = *((_QWORD *)this + 9);
    v9 = v20[0];
    v13 = v11 + 16;
    v15 = v20[0] + (__int64)*(int *)(v11 + 8);
  }
  v16 = 8 * v15 + 8;
  v17 = &v7[8 * v9];
  v18 = (char *)(v16 + v13);
  if ( v17 == v18 || 8LL * *(int *)(v11 + 12) - v16 <= 0 )
  {
    v19 = *v10;
    if ( *v10 )
    {
LABEL_8:
      if ( v19 == -1 || _InterlockedSub(v10, 1u) )
        goto LABEL_11;
    }
  }
  else
  {
    memcpy(v18, v17, 8LL * *(int *)(v11 + 12) - v16);
    v19 = *v10;
    if ( *v10 )
      goto LABEL_8;
  }
  QListData::dispose((void *)v10);
LABEL_11:
  *(_QWORD *)(*((_QWORD *)this + 9) + 8 * (v20[0] + (__int64)*(int *)(*((_QWORD *)this + 9) + 8LL)) + 16) = a2;
LABEL_12:
  commandInterfaceInstance::handleWrite(this, 0);
}
