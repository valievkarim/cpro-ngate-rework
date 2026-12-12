// EA 0x50e4d0 _ZN10vpnSession21onTunnelStatusChangedEv
__int64 __fastcall vpnSession::onTunnelStatusChanged(vpnSession *this)
{
  QObject *v2; // rax
  __int64 v3; // rax
  void **v4; // r8
  QObject *v5; // rsi
  int v6; // eax
  int v8; // eax
  bool v9; // zf
  __int64 v10; // rax
  int *v11; // rdx
  int *v12; // rdi
  __int64 v13; // rax
  int *v14; // rdx
  __int64 v15; // rax
  __int64 v16; // rax
  int *v17; // rsi
  __int64 v18; // rcx
  QtPrivate::RefCount *v19; // [rsp+0h] [rbp-78h] BYREF
  __int64 v20; // [rsp+8h] [rbp-70h] BYREF
  char v21[8]; // [rsp+10h] [rbp-68h] BYREF
  char v22[8]; // [rsp+18h] [rbp-60h] BYREF
  __int64 v23; // [rsp+20h] [rbp-58h] BYREF
  int *v24; // [rsp+28h] [rbp-50h]
  int *v25; // [rsp+30h] [rbp-48h]
  char *v26; // [rsp+38h] [rbp-40h]

  v2 = (QObject *)QObject::sender(this);
  v3 = QMetaObject::cast((QMetaObject *)&tunnel::staticMetaObject, v2);
  if ( !v3 )
    return QMetaObject::activate(this, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)8, 0, v4);
  v5 = (QObject *)v3;
  v6 = *(_DWORD *)(v3 + 40);
  if ( v6 != 3 )
  {
    if ( v6 == 5 )
    {
      if ( QMetaObject::cast((QMetaObject *)&dynamicTunnel::staticMetaObject, v5) )
        vpnSession::scheduleRefresh(this);
    }
    else if ( !v6 )
    {
      QObject::deleteLater(v5);
    }
    return QMetaObject::activate(this, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)8, 0, v4);
  }
  v8 = *((_DWORD *)this + 6);
  if ( v8 != 8 && v8 != 14 )
    return QMetaObject::activate(this, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)8, 0, v4);
  v23 = (__int64)QArrayData::shared_null;
  v19 = (QtPrivate::RefCount *)QListData::shared_null;
  qt_qFindChildren_helper(this, &v23, &tunnel::staticMetaObject, &v19, 1);
  QString::~QString(&v23);
  v23 = (__int64)v19;
  v9 = (unsigned __int8)QtPrivate::RefCount::ref(v19) == 0;
  v10 = v23;
  if ( !v9 )
    goto LABEL_12;
  QListData::detach((QListData *)&v23, *(_DWORD *)(v23 + 4));
  v17 = (int *)((char *)v19 + 8 * *((int *)v19 + 2) + 16);
  v10 = v23;
  v11 = (int *)(v23 + 16);
  v18 = 8LL * *(int *)(v23 + 8);
  v12 = (int *)(v23 + 16 + v18);
  if ( v17 != v12 && 8LL * *(int *)(v23 + 12) - v18 > 0 )
  {
    memcpy(v12, v17, 8LL * *(int *)(v23 + 12) - v18);
    v10 = v23;
LABEL_12:
    v11 = (int *)(v10 + 16);
    v12 = (int *)(v10 + 16 + 8LL * *(int *)(v10 + 8));
  }
  v24 = v12;
  v13 = *(int *)(v10 + 12);
  LODWORD(v26) = 1;
  v14 = &v11[2 * v13];
  v25 = v14;
  while ( v12 != v14 )
  {
    if ( *(_DWORD *)(*(_QWORD *)v12 + 40LL) != 3 )
    {
      v24 += 2;
      LODWORD(v26) = (unsigned int)v26 ^ 1;
      break;
    }
    LODWORD(v26) = 1;
    v12 = v24 + 2;
    v24 += 2;
    v14 = v25;
  }
  QList<tunnel *>::~QList(&v23);
  v23 = 2;
  v24 = nullptr;
  v25 = nullptr;
  v26 = "default";
  QMessageLogger::debug((QMessageLogger *)&v20);
  v15 = v20;
  if ( *(int *)(v20 + 40) > 1 )
    *(_DWORD *)(v20 + 72) |= 1u;
  *(_BYTE *)(v15 + 32) = 0;
  QString::QString((QString *)v22, "  Vx%1 ");
  QString::arg(v21, v22, this, 16, 16, 48);
  v16 = QDebug::operator<<(&v20, v21);
  QDebug::operator<<(v16, "All tunnels started up. VPN session online.");
  QString::~QString(v21);
  QString::~QString(v22);
  QDebug::~QDebug((QDebug *)&v20);
  *((_BYTE *)this + 376) = 0;
  _InterlockedExchange((volatile __int32 *)this + 6, 9);
  vpnSession::stateUpdated(this);
  QList<tunnel *>::~QList(&v19);
  return QMetaObject::activate(this, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)8, 0, v4);
}
