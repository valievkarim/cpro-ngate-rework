// EA 0x4f0c60 _ZN26tunnelCommandInterfaceReal24handleDisconnectedSocketEv
__int64 __fastcall tunnelCommandInterfaceReal::handleDisconnectedSocket(tunnelCommandInterfaceReal *this)
{
  QListData *v2; // rbx
  _DWORD *v3; // rax
  int i; // ecx
  __int64 v5; // rdx
  __int64 v6; // r13
  _DWORD *v7; // r12
  QMapDataBase *v8; // r13
  __int64 v9; // rax
  void **v10; // r8
  _DWORD *v12; // r14
  _DWORD *v13; // r12
  __int64 v14; // rax
  __int64 v15; // rdx
  _DWORD *v16; // rdi
  _DWORD *v17; // r13
  _DWORD *v18; // r12
  __int64 v19; // rax
  __int64 v20; // rdx
  _DWORD *v21; // rdi
  _DWORD *v22; // r14
  __int64 v23; // rax
  __int64 v24; // rdx
  _DWORD *v25; // rdi
  __int64 v26; // rax
  _QWORD v27[10]; // [rsp+8h] [rbp-50h] BYREF

  v2 = (tunnelCommandInterfaceReal *)((char *)this + 88);
LABEL_3:
  v3 = *((_DWORD **)this + 11);
  for ( i = v3[2]; v3[3] != i; i = v3[2] )
  {
    if ( *v3 > 1u )
    {
      v17 = &v3[2 * i + 4];
      v18 = (_DWORD *)QListData::detach(v2, v3[1]);
      v19 = *((_QWORD *)this + 11);
      v20 = 8LL * *(int *)(v19 + 8);
      v21 = (_DWORD *)(v19 + v20 + 16);
      if ( v17 != v21 && 8LL * *(int *)(v19 + 12) - v20 > 0 )
        memcpy(v21, v17, 8LL * *(int *)(v19 + 12) - v20);
      if ( *v18 && (*v18 == -1 || _InterlockedSub(v18, 1u)) )
      {
        v3 = *((_DWORD **)this + 11);
      }
      else
      {
        QListData::dispose(v18);
        v3 = *((_DWORD **)this + 11);
      }
    }
    v5 = (int)v3[2];
    v6 = *(_QWORD *)&v3[2 * v5 + 4];
    if ( *v3 > 1u )
    {
      v12 = &v3[2 * v5 + 4];
      v13 = (_DWORD *)QListData::detach(v2, v3[1]);
      v14 = *((_QWORD *)this + 11);
      v15 = 8LL * *(int *)(v14 + 8);
      v16 = (_DWORD *)(v14 + v15 + 16);
      if ( v12 != v16 && 8LL * *(int *)(v14 + 12) - v15 > 0 )
        memcpy(v16, v12, 8LL * *(int *)(v14 + 12) - v15);
      if ( *v13 && (*v13 == -1 || _InterlockedSub(v13, 1u)) )
      {
        v3 = *((_DWORD **)this + 11);
      }
      else
      {
        QListData::dispose(v13);
        v3 = *((_DWORD **)this + 11);
      }
    }
    v7 = &v3[2 * v3[2] + 4];
    if ( *v3 <= 1u )
    {
      QListData::erase(v2, (void **)&v3[2 * v3[2] + 4]);
      if ( !v6 )
        goto LABEL_3;
    }
    else
    {
      v22 = (_DWORD *)QListData::detach(v2, v3[1]);
      v23 = *((_QWORD *)this + 11);
      v24 = 8LL * *(int *)(v23 + 8);
      v25 = (_DWORD *)(v23 + v24 + 16);
      if ( v7 != v25 && 8LL * *(int *)(v23 + 12) - v24 > 0 )
        memcpy(v25, v7, 8LL * *(int *)(v23 + 12) - v24);
      if ( *v22 && (*v22 == -1 || _InterlockedSub(v22, 1u)) )
      {
        v26 = *((_QWORD *)this + 11);
      }
      else
      {
        QListData::dispose(v22);
        v26 = *((_QWORD *)this + 11);
      }
      QListData::erase(v2, (void **)(v26 + 8LL * *(int *)(v26 + 8) + 16));
      if ( !v6 )
        goto LABEL_3;
    }
    (*(void (__fastcall **)(__int64))(*(_QWORD *)v6 + 8LL))(v6);
    v3 = *((_DWORD **)this + 11);
  }
  QByteArray::clear((tunnelCommandInterfaceReal *)((char *)this + 120));
  QByteArray::clear((tunnelCommandInterfaceReal *)((char *)this + 80));
  v8 = *((QMapDataBase **)this + 24);
  *((_DWORD *)this + 24) = 0;
  *((_QWORD *)this + 24) = QMapDataBase::shared_null;
  *((_OWORD *)this + 4) = 0;
  *(_OWORD *)((char *)this + 104) = 0;
  if ( !(unsigned __int8)QtPrivate::RefCount::deref(v8) )
    QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(v8);
  if ( !QMapDataBase::shared_null[0]
    || QMapDataBase::shared_null[0] != -1 && !_InterlockedSub(QMapDataBase::shared_null, 1u) )
  {
    QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy((QMapDataBase *)QMapDataBase::shared_null);
  }
  QTimer::stop((tunnelCommandInterfaceReal *)((char *)this + 32));
  QTimer::start((tunnelCommandInterfaceReal *)((char *)this + 32), 1000);
  v27[4] = "default";
  v27[1] = 2;
  v27[2] = 0;
  v27[3] = 0;
  QMessageLogger::debug((QMessageLogger *)v27);
  v9 = v27[0];
  if ( *(int *)(v27[0] + 40LL) > 1 )
    *(_DWORD *)(v27[0] + 72LL) |= 1u;
  *(_BYTE *)(v9 + 32) = 0;
  QDebug::operator<<(v27, "Disconnect on command interface local socket (pipe)");
  QDebug::~QDebug((QDebug *)v27);
  return QMetaObject::activate(
           this,
           (QObject *)&tunnelCommandInterface::staticMetaObject,
           (const QMetaObject *)1,
           0,
           v10);
}
