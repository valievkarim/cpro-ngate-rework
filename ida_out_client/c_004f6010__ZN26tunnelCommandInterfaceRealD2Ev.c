// EA 0x4f6010 _ZN26tunnelCommandInterfaceRealD2Ev
// Alternative name is '_ZN26tunnelCommandInterfaceRealD1Ev'
void __fastcall tunnelCommandInterfaceReal::~tunnelCommandInterfaceReal(tunnelCommandInterfaceReal *this)
{
  QListData *v2; // rbx
  _DWORD *v3; // rax
  int i; // ecx
  __int64 v5; // rdx
  __int64 v6; // r13
  _DWORD *v7; // r12
  QMapDataBase *v8; // rdi
  _DWORD *v9; // rdi
  _DWORD *v10; // r14
  _DWORD *v11; // r12
  __int64 v12; // rax
  __int64 v13; // rdx
  _DWORD *v14; // rdi
  _DWORD *v15; // r13
  _DWORD *v16; // r12
  __int64 v17; // rax
  __int64 v18; // rdx
  _DWORD *v19; // rdi
  _DWORD *v20; // r14
  __int64 v21; // rax
  __int64 v22; // rdx
  _DWORD *v23; // rdi
  __int64 v24; // rax
  char v25[8]; // [rsp+8h] [rbp-50h] BYREF
  __int64 v26; // [rsp+10h] [rbp-48h]
  __int64 v27; // [rsp+18h] [rbp-40h]
  __int64 v28; // [rsp+20h] [rbp-38h]
  char *v29; // [rsp+28h] [rbp-30h]

  v2 = (tunnelCommandInterfaceReal *)((char *)this + 88);
  *(_QWORD *)this = &off_DD6160;
LABEL_3:
  v3 = *((_DWORD **)this + 11);
  for ( i = v3[2]; v3[3] != i; i = v3[2] )
  {
    if ( *v3 > 1u )
    {
      v15 = &v3[2 * i + 4];
      v16 = (_DWORD *)QListData::detach(v2, v3[1]);
      v17 = *((_QWORD *)this + 11);
      v18 = 8LL * *(int *)(v17 + 8);
      v19 = (_DWORD *)(v17 + v18 + 16);
      if ( v15 != v19 && 8LL * *(int *)(v17 + 12) - v18 > 0 )
        memcpy(v19, v15, 8LL * *(int *)(v17 + 12) - v18);
      if ( *v16 && (*v16 == -1 || _InterlockedSub(v16, 1u)) )
      {
        v3 = *((_DWORD **)this + 11);
      }
      else
      {
        QListData::dispose(v16);
        v3 = *((_DWORD **)this + 11);
      }
    }
    v5 = (int)v3[2];
    v6 = *(_QWORD *)&v3[2 * v5 + 4];
    if ( *v3 > 1u )
    {
      v10 = &v3[2 * v5 + 4];
      v11 = (_DWORD *)QListData::detach(v2, v3[1]);
      v12 = *((_QWORD *)this + 11);
      v13 = 8LL * *(int *)(v12 + 8);
      v14 = (_DWORD *)(v12 + v13 + 16);
      if ( v10 != v14 && 8LL * *(int *)(v12 + 12) - v13 > 0 )
        memcpy(v14, v10, 8LL * *(int *)(v12 + 12) - v13);
      if ( *v11 && (*v11 == -1 || _InterlockedSub(v11, 1u)) )
      {
        v3 = *((_DWORD **)this + 11);
      }
      else
      {
        QListData::dispose(v11);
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
      v20 = (_DWORD *)QListData::detach(v2, v3[1]);
      v21 = *((_QWORD *)this + 11);
      v22 = 8LL * *(int *)(v21 + 8);
      v23 = (_DWORD *)(v21 + v22 + 16);
      if ( v7 != v23 && 8LL * *(int *)(v21 + 12) - v22 > 0 )
        memcpy(v23, v7, 8LL * *(int *)(v21 + 12) - v22);
      if ( *v20 && (*v20 == -1 || _InterlockedSub(v20, 1u)) )
      {
        v24 = *((_QWORD *)this + 11);
      }
      else
      {
        QListData::dispose(v20);
        v24 = *((_QWORD *)this + 11);
      }
      QListData::erase(v2, (void **)(v24 + 8LL * *(int *)(v24 + 8) + 16));
      if ( !v6 )
        goto LABEL_3;
    }
    (*(void (__fastcall **)(__int64))(*(_QWORD *)v6 + 8LL))(v6);
    v3 = *((_DWORD **)this + 11);
  }
  v26 = 2;
  v29 = "default";
  v27 = 0;
  v28 = 0;
  QMessageLogger::debug((QMessageLogger *)v25);
  QDebug::operator<<(v25, "Tunnel service command interface destroyed");
  QDebug::~QDebug((QDebug *)v25);
  v8 = *((QMapDataBase **)this + 24);
  if ( !*(_DWORD *)v8 )
    goto LABEL_44;
  if ( *(_DWORD *)v8 != -1 && !_InterlockedSub((volatile signed __int32 *)v8, 1u) )
  {
    v8 = *((QMapDataBase **)this + 24);
LABEL_44:
    QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(v8);
  }
  QMutex::~QMutex((tunnelCommandInterfaceReal *)((char *)this + 176));
  QLocalSocket::~QLocalSocket((tunnelCommandInterfaceReal *)((char *)this + 152));
  QLocalServer::~QLocalServer((tunnelCommandInterfaceReal *)((char *)this + 136));
  QByteArray::~QByteArray((char *)this + 120);
  v9 = *((_DWORD **)this + 11);
  if ( !*v9 )
  {
LABEL_42:
    QListData::dispose(v9);
    goto LABEL_16;
  }
  if ( *v9 != -1 && !_InterlockedSub(v9, 1u) )
  {
    v9 = *((_DWORD **)this + 11);
    goto LABEL_42;
  }
LABEL_16:
  QByteArray::~QByteArray((char *)this + 80);
  QTimer::~QTimer((tunnelCommandInterfaceReal *)((char *)this + 32));
  QLocalSocket::~QLocalSocket((tunnelCommandInterfaceReal *)((char *)this + 16));
  *(_QWORD *)this = &off_DD60A8;
  QObject::~QObject(this);
}
