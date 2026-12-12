// EA 0x518d20 _ZN9QtPrivate18QFunctorSlotObjectIZN13dynamicTunnelC4E17QSslConfiguration19dynamicTunnelConfig4QSetI12QHostAddressEP22tunnelCommandInterfaceP7QObjectEUlvE_Li0ENS_4ListIJEEEvE4implEiPNS_15QSlotObjectBaseESA_PPvPb.lto_priv.0
void __fastcall QtPrivate::QFunctorSlotObject<dynamicTunnel::dynamicTunnel(QSslConfiguration,dynamicTunnelConfig,QSet<QHostAddress>,tunnelCommandInterface *,QObject *)::{lambda(void)#1},0,QtPrivate::List<>,void>::impl(
        int a1,
        QObject **a2)
{
  QTimer *v3; // r12
  QObject *v4; // rax
  QObject *v5; // rbx
  __int64 v6; // rax
  QObject *v7; // rbx
  __int64 v8; // rax
  __int64 v9; // rdx
  char *v10; // r8
  void *v11; // r14
  __int64 v12; // rax
  __int64 v13; // rcx
  __int64 v14; // rdi
  __int64 v15; // rsi
  __int64 v16; // rcx
  char *v17; // r10
  __int64 v18; // rcx
  char *v19; // rsi
  char *v20; // rdi
  QWebSocket *v21; // rdi
  char *src; // [rsp+8h] [rbp-70h]
  char v23[8]; // [rsp+18h] [rbp-60h] BYREF
  int v24[2]; // [rsp+20h] [rbp-58h] BYREF
  __int64 v25; // [rsp+28h] [rbp-50h]
  __int64 (__fastcall *v26)(QWebSocket **); // [rsp+30h] [rbp-48h] BYREF
  __int64 v27; // [rsp+38h] [rbp-40h]

  if ( a1 )
  {
    if ( a1 == 1 && *((_QWORD *)a2[2] + 25) )
    {
      v3 = (QTimer *)operator new(0x20u);
      QTimer::QTimer(v3, a2[2]);
      v4 = a2[2];
      *((_BYTE *)v3 + 28) |= 1u;
      QTimer::setInterval(v3, *((_DWORD *)v4 + 63));
      v25 = 0;
      v27 = 0;
      v5 = a2[2];
      *(_QWORD *)v24 = QTimer::timeout;
      v26 = dynamicTunnel::onWsWatchdogTimeoutTriggered;
      v6 = operator new(0x20u);
      *(_DWORD *)v6 = 1;
      *(_QWORD *)(v6 + 8) = QtPrivate::QSlotObject<void (dynamicTunnel::*)(void),QtPrivate::List<>,void>::impl;
      *(_QWORD *)(v6 + 16) = v26;
      *(_QWORD *)(v6 + 24) = v27;
      QObject::connectImpl(v23, v3, v24, v5, &v26, v6, 0, 0, &QTimer::staticMetaObject);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)v23);
      v7 = a2[2];
      if ( **((_DWORD **)v7 + 35) <= 1u )
      {
        *(_QWORD *)QListData::append((QObject *)((char *)v7 + 280)) = v3;
      }
      else
      {
        v24[0] = 0x7FFFFFFF;
        src = (char *)(*((_QWORD *)v7 + 35) + 8LL * *(int *)(*((_QWORD *)v7 + 35) + 8LL) + 16);
        v8 = QListData::detach_grow((QObject *)((char *)v7 + 280), v24, 1);
        v9 = v24[0];
        v10 = src;
        v11 = (void *)v8;
        v12 = *((_QWORD *)v7 + 35);
        v13 = *(int *)(v12 + 8);
        v14 = v12 + 16;
        v15 = 8 * v13;
        v16 = v24[0] + v13;
        v17 = (char *)(v12 + 16 + v15);
        if ( src != v17 && 8 * v16 - v15 > 0 )
        {
          memcpy(v17, src, 8 * v16 - v15);
          v9 = v24[0];
          v10 = src;
          v12 = *((_QWORD *)v7 + 35);
          v14 = v12 + 16;
          v16 = v24[0] + (__int64)*(int *)(v12 + 8);
        }
        v18 = 8 * v16 + 8;
        v19 = &v10[8 * v9];
        v20 = (char *)(v18 + v14);
        if ( v19 != v20 && 8LL * *(int *)(v12 + 12) - v18 > 0 )
          memcpy(v20, v19, 8LL * *(int *)(v12 + 12) - v18);
        if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v11) )
          QListData::dispose(v11);
        *(_QWORD *)(*((_QWORD *)v7 + 35) + 8 * (v24[0] + (__int64)*(int *)(*((_QWORD *)v7 + 35) + 8LL)) + 16) = v3;
      }
      v21 = *((QWebSocket **)a2[2] + 25);
      v26 = (__int64 (__fastcall *)(QWebSocket **))QArrayData::shared_null;
      QWebSocket::ping(v21, (const QByteArray *)&v26);
      QByteArray::~QByteArray(&v26);
      QTimer::start(v3);
    }
  }
  else if ( a2 )
  {
    operator delete(a2);
  }
}
