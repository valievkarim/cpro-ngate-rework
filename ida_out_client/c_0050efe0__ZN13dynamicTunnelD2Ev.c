// EA 0x50efe0 _ZN13dynamicTunnelD2Ev
// Alternative name is '_ZN13dynamicTunnelD1Ev'
void __fastcall dynamicTunnel::~dynamicTunnel(dynamicTunnel *this)
{
  int v2; // edx
  __int64 v3; // rax
  __int64 v4; // rax
  void **v5; // rsi
  void **v6; // r12
  _DWORD *v7; // rax
  int v8; // ecx
  _DWORD *v9; // rax
  _DWORD *v10; // rax
  __int64 v11; // rdx
  __int64 v12; // r13
  _DWORD *v13; // r14
  volatile signed __int32 *v14; // r12
  __int64 v15; // rax
  __int64 v16; // rdx
  _DWORD *v17; // rdi
  QHostInfo *v18; // rdi
  __int64 v19; // rdi
  void *v20; // rdi
  _DWORD *v21; // r13
  __int64 v22; // rax
  __int64 v23; // rdx
  _DWORD *v24; // r12
  __int64 v25; // rax
  _DWORD *v26; // rdi
  signed __int64 v27; // rdx
  _DWORD *v28; // r13
  _DWORD *v29; // r12
  __int64 v30; // rax
  __int64 v31; // rdx
  _DWORD *v32; // rdi
  _DWORD *v33; // r14
  __int64 v34; // rax
  __int64 v35; // rdx
  void **v36; // rdi
  __int64 v37; // [rsp+8h] [rbp-60h] BYREF
  char v38[8]; // [rsp+10h] [rbp-58h] BYREF
  _QWORD v39[10]; // [rsp+18h] [rbp-50h] BYREF

  v39[1] = 2;
  v39[2] = 0;
  *(_QWORD *)this = &off_DD7420;
  v39[4] = "default";
  v39[3] = 0;
  QMessageLogger::debug((QMessageLogger *)&v37);
  v3 = v37;
  if ( *(int *)(v37 + 40) > 1 )
    *(_DWORD *)(v37 + 72) |= 1u;
  *(_BYTE *)(v3 + 32) = 0;
  v39[0] = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v2);
  QString::arg(v38, v39, this, 16, 16, 48);
  v4 = QDebug::operator<<(&v37, v38);
  v5 = (void **)"Destroyed dynamic tunnel";
  QDebug::operator<<(v4, "Destroyed dynamic tunnel");
  QString::~QString(v38);
  QString::~QString(v39);
  QDebug::~QDebug((QDebug *)&v37);
LABEL_6:
  v7 = *((_DWORD **)this + 35);
  v8 = v7[2];
  if ( v7[3] != v8 )
  {
    while ( 1 )
    {
      if ( *v7 > 1u )
      {
        v28 = &v7[2 * v8 + 4];
        v29 = (_DWORD *)QListData::detach((dynamicTunnel *)((char *)this + 280), v7[1]);
        v30 = *((_QWORD *)this + 35);
        v31 = 8LL * *(int *)(v30 + 8);
        v32 = (_DWORD *)(v30 + v31 + 16);
        if ( v28 != v32 && 8LL * *(int *)(v30 + 12) - v31 > 0 )
          memcpy(v32, v28, 8LL * *(int *)(v30 + 12) - v31);
        if ( *v29 && (*v29 == -1 || _InterlockedSub(v29, 1u)) )
        {
          v7 = *((_DWORD **)this + 35);
        }
        else
        {
          QListData::dispose(v29);
          v7 = *((_DWORD **)this + 35);
        }
      }
      QTimer::stop(*(QTimer **)&v7[2 * v7[2] + 4]);
      v9 = *((_DWORD **)this + 35);
      if ( *v9 > 1u )
      {
        v21 = &v9[2 * v9[2] + 4];
        v22 = QListData::detach((dynamicTunnel *)((char *)this + 280), v9[1]);
        v23 = *((_QWORD *)this + 35);
        v24 = (_DWORD *)v22;
        v25 = 8LL * *(int *)(v23 + 8);
        v26 = (_DWORD *)(v23 + v25 + 16);
        if ( v21 != v26 )
        {
          v27 = 8LL * *(int *)(v23 + 12) - v25;
          if ( v27 > 0 )
            memcpy(v26, v21, v27);
        }
        if ( !*v24 || *v24 != -1 && !_InterlockedSub(v24, 1u) )
          QListData::dispose(v24);
      }
      v10 = *((_DWORD **)this + 35);
      v11 = (int)v10[2];
      v12 = *(_QWORD *)&v10[2 * v11 + 4];
      if ( *v10 <= 1u )
        goto LABEL_4;
      v13 = &v10[2 * v11 + 4];
      v14 = (volatile signed __int32 *)QListData::detach((dynamicTunnel *)((char *)this + 280), v10[1]);
      v15 = *((_QWORD *)this + 35);
      v16 = 8LL * *(int *)(v15 + 8);
      v17 = (_DWORD *)(v15 + v16 + 16);
      if ( v13 != v17 && 8LL * *(int *)(v15 + 12) - v16 > 0 )
        memcpy(v17, v13, 8LL * *(int *)(v15 + 12) - v16);
      if ( !*v14 || *v14 != -1 && !_InterlockedSub(v14, 1u) )
        break;
      v10 = *((_DWORD **)this + 35);
      v6 = (void **)&v10[2 * v10[2] + 4];
      if ( *v10 <= 1u )
      {
LABEL_5:
        LODWORD(v5) = (_DWORD)v6;
        QListData::erase((dynamicTunnel *)((char *)this + 280), v6);
        if ( !v12 )
          goto LABEL_6;
        goto LABEL_19;
      }
LABEL_17:
      if ( *v10 > 1u )
      {
        v33 = (_DWORD *)QListData::detach((dynamicTunnel *)((char *)this + 280), v10[1]);
        v34 = *((_QWORD *)this + 35);
        v35 = 8LL * *(int *)(v34 + 8);
        v36 = (void **)(v34 + v35 + 16);
        if ( v6 != v36 && 8LL * *(int *)(v34 + 12) - v35 > 0 )
          memcpy(v36, v6, 8LL * *(int *)(v34 + 12) - v35);
        if ( *v33 && (*v33 == -1 || _InterlockedSub(v33, 1u)) )
        {
          v10 = *((_DWORD **)this + 35);
        }
        else
        {
          QListData::dispose(v33);
          v10 = *((_DWORD **)this + 35);
        }
      }
      v5 = (void **)&v10[2 * v10[2] + 4];
      QListData::erase((dynamicTunnel *)((char *)this + 280), v5);
      if ( !v12 )
        goto LABEL_6;
LABEL_19:
      (*(void (__fastcall **)(__int64))(*(_QWORD *)v12 + 32LL))(v12);
      v7 = *((_DWORD **)this + 35);
      v8 = v7[2];
      if ( v7[3] == v8 )
        goto LABEL_20;
    }
    QListData::dispose((void *)v14);
    v10 = *((_DWORD **)this + 35);
LABEL_4:
    v6 = (void **)&v10[2 * v10[2] + 4];
    if ( *v10 <= 1u )
      goto LABEL_5;
    goto LABEL_17;
  }
LABEL_20:
  v18 = (QHostInfo *)*((unsigned int *)this + 42);
  if ( (int)v18 >= 0 )
  {
    QHostInfo::abortHostLookup(v18, (int)v5);
    *((_DWORD *)this + 42) = -1;
  }
  QObject::deleteLater(*((QObject **)this + 32));
  v19 = *((_QWORD *)this + 25);
  if ( v19 )
  {
    (*(void (__fastcall **)(__int64))(*(_QWORD *)v19 + 32LL))(v19);
    *((_QWORD *)this + 25) = 0;
  }
  v20 = *((void **)this + 42);
  if ( v20 )
    QSharedPointer<certificateRevocationList>::deref(v20);
  if ( !(unsigned __int8)QtPrivate::RefCount::deref(*((QtPrivate::RefCount **)this + 35)) )
    QListData::dispose(*((void **)this + 35));
  QList<QByteArray>::~QList((char *)this + 232);
  QList<QByteArray>::~QList((char *)this + 224);
  if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)(*((_QWORD *)this + 24) + 16LL)) )
    QHashData::free_helper(*((void **)this + 24));
  QString::~QString((char *)this + 184);
  QList<QString>::~QList((char *)this + 176);
  QHostAddress::~QHostAddress((dynamicTunnel *)((char *)this + 160));
  QJsonObject::~QJsonObject((dynamicTunnel *)((char *)this + 144));
  QJsonObject::~QJsonObject((dynamicTunnel *)((char *)this + 128));
  tunnel::~tunnel(this);
}
