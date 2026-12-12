// EA 0x5100f0 _ZN13dynamicTunnel4stopEv
void __fastcall dynamicTunnel::stop(dynamicTunnel *this, int a2)
{
  __int64 v3; // rdi
  unsigned __int8 (*v4)(void); // rax
  void **v5; // r8
  volatile __int32 *v6; // r12
  unsigned int v7; // eax
  QHostInfo *v8; // rdi
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // rdi
  unsigned __int8 (*v12)(void); // rax
  void **v13; // r8
  __int64 v14; // rax
  __int64 v15; // rax
  __int64 v16; // rax
  __int64 v17; // rdi
  __int64 v18; // rbp
  __int64 v19; // [rsp+18h] [rbp-70h] BYREF
  _BYTE v20[8]; // [rsp+20h] [rbp-68h] BYREF
  _BYTE v21[8]; // [rsp+28h] [rbp-60h] BYREF
  __int64 v22; // [rsp+30h] [rbp-58h] BYREF
  __int64 v23; // [rsp+38h] [rbp-50h]
  __int64 v24; // [rsp+40h] [rbp-48h]
  char *v25; // [rsp+48h] [rbp-40h]

  v3 = *((_QWORD *)this + 26);
  v4 = *(unsigned __int8 (**)(void))(*(_QWORD *)v3 + 112LL);
  if ( (char *)v4 == (char *)tunnelCommandInterfaceReal::isLinkUp )
  {
    if ( (unsigned int)QLocalSocket::state((QLocalSocket *)(v3 + 16)) != 3 || !*((_BYTE *)this + 220) )
      goto LABEL_4;
  }
  else if ( !v4() || !*((_BYTE *)this + 220) )
  {
LABEL_4:
    v6 = (volatile __int32 *)((char *)this + 40);
    v7 = *((_DWORD *)this + 10);
    if ( v7 > 3 )
    {
      if ( v7 - 5 > 1 )
        return;
    }
    else if ( v7 <= 1 )
    {
      if ( v7 == 1 )
      {
        v8 = (QHostInfo *)*((unsigned int *)this + 42);
        if ( (int)v8 >= 0 )
        {
          QHostInfo::abortHostLookup(v8, a2);
          *((_DWORD *)this + 42) = -1;
        }
        _InterlockedExchange(v6, 0);
        QMetaObject::activate(this, (QObject *)&tunnel::staticMetaObject, nullptr, 0, v5);
      }
      return;
    }
    v22 = 2;
    v25 = "default";
    v23 = 0;
    v24 = 0;
    QMessageLogger::debug((QMessageLogger *)&v19);
    v9 = v19;
    if ( *(int *)(v19 + 40) > 1 )
      *(_DWORD *)(v19 + 72) |= 1u;
    *(_BYTE *)(v9 + 32) = 0;
    QString::QString((QString *)v21, " DTx%1 ");
    QString::arg(v20, v21, this, 16, 16, 48);
    v10 = QDebug::operator<<(&v19, v20);
    QDebug::operator<<(v10, "Stopping dynamic tunnel");
    QString::~QString(v20);
    QString::~QString(v21);
    QDebug::~QDebug((QDebug *)&v19);
    v11 = *((_QWORD *)this + 26);
    v12 = *(unsigned __int8 (**)(void))(*(_QWORD *)v11 + 112LL);
    if ( (char *)v12 == (char *)tunnelCommandInterfaceReal::isLinkUp )
    {
      if ( (unsigned int)QLocalSocket::state((QLocalSocket *)(v11 + 16)) != 3 )
      {
LABEL_15:
        *((_BYTE *)this + 220) = 0;
        *((_DWORD *)this + 54) = 0;
LABEL_16:
        _InterlockedExchange(v6, 4);
        QMetaObject::activate(this, (QObject *)&tunnel::staticMetaObject, nullptr, 0, v13);
        if ( *((_QWORD *)this + 25) )
        {
          QTimer::stop(*((QTimer **)this + 32));
          if ( (unsigned int)QWebSocket::state(*((QWebSocket **)this + 25)) == 3 )
          {
            v18 = *((_QWORD *)this + 25);
            QString::QString((QString *)&v22, "Tunnel shutdown");
            QWebSocket::close(v18, 1000, &v22);
            QString::~QString(&v22);
          }
          else
          {
            QWebSocket::abort(*((QWebSocket **)this + 25));
            if ( !*((_DWORD *)this + 54) )
            {
              _InterlockedExchange(v6, 0);
              tunnel::stateChanged(this);
            }
          }
        }
        return;
      }
    }
    else if ( !v12() )
    {
      goto LABEL_15;
    }
    if ( *((_DWORD *)this + 54) )
    {
      v16 = operator new(0x18u);
      v17 = *((_QWORD *)this + 26);
      *(_WORD *)(v16 + 8) = 1024;
      *(_QWORD *)(v16 + 16) = QMapDataBase::shared_null;
      *(_QWORD *)v16 = off_DD7150;
      (*(void (__fastcall **)(__int64, __int64, dynamicTunnel *, const char *))(*(_QWORD *)v17 + 96LL))(
        v17,
        v16,
        this,
        "interfaceDeconfigured");
      *((_BYTE *)this + 220) = 1;
    }
    goto LABEL_16;
  }
  v22 = 2;
  v25 = "default";
  v23 = 0;
  v24 = 0;
  QMessageLogger::debug((QMessageLogger *)&v19);
  v14 = v19;
  if ( *(int *)(v19 + 40) > 1 )
    *(_DWORD *)(v19 + 72) |= 1u;
  *(_BYTE *)(v14 + 32) = 0;
  QString::QString((QString *)v21, " DTx%1 ");
  QString::arg(v20, v21, this, 16, 16, 48);
  v15 = QDebug::operator<<(&v19, v20);
  QDebug::operator<<(v15, "Dynamic tunnel is busy with TUN device operation. Deffer tunnel stop for later");
  QString::~QString(v20);
  QString::~QString(v21);
  QDebug::~QDebug((QDebug *)&v19);
  *((_BYTE *)this + 221) = 1;
}
