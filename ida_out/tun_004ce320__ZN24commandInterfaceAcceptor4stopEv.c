// EA 0x4ce320 _ZN24commandInterfaceAcceptor4stopEv
void __fastcall commandInterfaceAcceptor::stop(commandInterfaceAcceptor *this)
{
  void **v2; // r8
  volatile signed __int32 *v3; // rdi
  signed __int32 v4; // et0
  int *v5; // rax
  char *v6; // rdx
  char *v7; // rdi
  __int64 v8; // rax
  char *v9; // rax
  signed __int32 v10; // et0
  volatile signed __int32 *v11; // rdi
  __int64 v12; // rdi
  QObject *v13; // r13
  __int64 v14; // r14
  char *v15; // rsi
  __int64 v16; // rcx
  void *v17; // rdi
  int v18; // eax
  void *v19; // rdi
  signed __int32 v20; // et0
  signed __int32 v21; // et0
  void *ptr; // [rsp+18h] [rbp-90h] BYREF
  __int64 v23; // [rsp+20h] [rbp-88h] BYREF
  volatile signed __int32 *v24; // [rsp+28h] [rbp-80h] BYREF
  void *v25; // [rsp+30h] [rbp-78h] BYREF
  char *v26; // [rsp+38h] [rbp-70h]
  char *v27; // [rsp+40h] [rbp-68h]
  int v28; // [rsp+48h] [rbp-60h]
  volatile signed __int32 *v29[11]; // [rsp+50h] [rbp-58h] BYREF

  *((_BYTE *)this + 32) = 1;
  v29[0] = (volatile signed __int32 *)&QArrayData::shared_null;
  ptr = &QListData::shared_null;
  qt_qFindChildren_helper(this, v29, &commandInterfaceInstance::staticMetaObject, &ptr, 1);
  v3 = v29[0];
  if ( *v29[0] )
  {
    if ( *v29[0] == -1 || (v4 = _InterlockedSub(v29[0], 1u), v3 = v29[0], v4) )
    {
      v5 = (int *)ptr;
      if ( *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2) > 0 )
        goto LABEL_5;
LABEL_21:
      QMetaObject::activate(this, (QObject *)&commandInterfaceAcceptor::staticMetaObject, nullptr, 0, v2);
      v17 = ptr;
      v18 = *(_DWORD *)ptr;
      if ( *(_DWORD *)ptr )
        goto LABEL_27;
      goto LABEL_22;
    }
  }
  QArrayData::deallocate(v3, 2, 8);
  v5 = (int *)ptr;
  if ( *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2) <= 0 )
    goto LABEL_21;
LABEL_5:
  v25 = v5;
  if ( *v5 )
  {
    if ( *v5 != -1 )
    {
      _InterlockedAdd(v5, 1u);
      v5 = (int *)v25;
      v6 = (char *)v25 + 16;
      v7 = (char *)v25 + 8 * *((int *)v25 + 2) + 16;
      goto LABEL_8;
    }
  }
  else
  {
    QListData::detach((QListData *)&v25, v5[1]);
    v15 = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
    v5 = (int *)v25;
    v6 = (char *)v25 + 16;
    v16 = 8LL * *((int *)v25 + 2);
    v7 = (char *)v25 + v16 + 16;
    if ( v15 == v7 || 8LL * *((int *)v25 + 3) - v16 <= 0 )
      goto LABEL_8;
    memcpy(v7, v15, 8LL * *((int *)v25 + 3) - v16);
    v5 = (int *)v25;
  }
  v6 = (char *)(v5 + 4);
  v7 = (char *)&v5[2 * v5[2] + 4];
LABEL_8:
  v26 = v7;
  v8 = v5[3];
  v28 = 1;
  v9 = &v6[8 * v8];
  v27 = v9;
  while ( v7 != v9 )
  {
    v13 = *(QObject **)v7;
    v29[3] = (volatile signed __int32 *)"default";
    v29[0] = (volatile signed __int32 *)2;
    v29[1] = nullptr;
    v29[2] = nullptr;
    QMessageLogger::debug((QMessageLogger *)&v23);
    v14 = v23;
    QString::fromUtf8_helper((QString *)&v24, "Accepted new command interface connection", 41);
    QTextStream::operator<<(v14, &v24);
    v11 = v24;
    if ( *v24 && (*v24 == -1 || (v10 = _InterlockedSub(v24, 1u), v11 = v24, v10)) )
    {
      v12 = v23;
      if ( !*(_BYTE *)(v23 + 32) )
        goto LABEL_12;
    }
    else
    {
      QArrayData::deallocate(v11, 2, 8);
      v12 = v23;
      if ( !*(_BYTE *)(v23 + 32) )
        goto LABEL_12;
    }
    QTextStream::operator<<(v12, 32);
LABEL_12:
    QDebug::~QDebug((QDebug *)&v23);
    QObject::deleteLater(v13);
    v28 = 1;
    v9 = v27;
    v7 = v26 + 8;
    v26 += 8;
  }
  v19 = v25;
  if ( !*(_DWORD *)v25
    || *(_DWORD *)v25 != -1 && (v20 = _InterlockedSub((volatile signed __int32 *)v25, 1u), v19 = v25, !v20) )
  {
    QListData::dispose(v19);
  }
  v17 = ptr;
  v18 = *(_DWORD *)ptr;
  if ( !*(_DWORD *)ptr )
  {
LABEL_22:
    QListData::dispose(v17);
    return;
  }
LABEL_27:
  if ( v18 != -1 )
  {
    v21 = _InterlockedSub((volatile signed __int32 *)v17, 1u);
    v17 = ptr;
    if ( !v21 )
      goto LABEL_22;
  }
}
