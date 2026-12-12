// EA 0x511490 _ZN13dynamicTunnel19onWsConnectionErrorEN15QAbstractSocket11SocketErrorE
void __fastcall dynamicTunnel::onWsConnectionError(dynamicTunnel *this, int a2)
{
  int v2; // edx
  char v3; // r14
  unsigned int v4; // eax
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  __int64 v13; // rax
  __int64 v14; // [rsp+0h] [rbp-78h] BYREF
  __int64 v15; // [rsp+8h] [rbp-70h] BYREF
  _BYTE v16[8]; // [rsp+10h] [rbp-68h] BYREF
  _BYTE v17[8]; // [rsp+18h] [rbp-60h] BYREF
  __int64 v18; // [rsp+20h] [rbp-58h] BYREF
  __int64 v19; // [rsp+28h] [rbp-50h]
  __int64 v20; // [rsp+30h] [rbp-48h]
  char *v21; // [rsp+38h] [rbp-40h]

  QTimer::stop(*((QTimer **)this + 32));
  QWebSocket::errorString((QWebSocket *)&v14);
  v18 = QString::fromAscii_helper((QString *)"\r\n).", (const char *)4, v2);
  v3 = QString::endsWith(&v14, &v18, 1);
  QString::~QString(&v18);
  if ( v3 )
  {
    QString::QString((QString *)&v18, ").");
    QString::replace((QString *)&v14, *(_DWORD *)(v14 + 4) - 4, 4, (const QString *)&v18);
    QString::~QString(&v18);
  }
  if ( a2 != 1 )
  {
    v4 = *((_DWORD *)this + 10);
    if ( v4 > 5 )
    {
      if ( v4 == 6 )
        goto LABEL_7;
LABEL_14:
      v18 = 2;
      v21 = "default";
      v19 = 0;
      v20 = 0;
      QMessageLogger::critical((QMessageLogger *)&v15);
      v8 = v15;
      if ( *(int *)(v15 + 40) > 1 )
        *(_DWORD *)(v15 + 72) |= 1u;
      *(_BYTE *)(v8 + 32) = 0;
      QString::QString((QString *)v17, " DTx%1 ");
      QString::arg(v16, v17, this, 16, 16, 48);
      v9 = QDebug::operator<<(&v15, v16);
      v10 = QDebug::operator<<(v9, "Dynamic tunnel websocket connection failed. Stopping tunnel. Error: ");
      QDebug::operator<<(v10, &v14);
      QString::~QString(v16);
      QString::~QString(v17);
      QDebug::~QDebug((QDebug *)&v15);
      (*(void (__fastcall **)(dynamicTunnel *))(*(_QWORD *)this + 136LL))(this);
      goto LABEL_12;
    }
    if ( v4 - 1 <= 2 )
    {
      if ( v4 - 2 <= 1 )
      {
LABEL_7:
        v18 = 2;
        v21 = "default";
        v19 = 0;
        v20 = 0;
        QMessageLogger::critical((QMessageLogger *)&v15);
        v5 = v15;
        if ( *(int *)(v15 + 40) > 1 )
          *(_DWORD *)(v15 + 72) |= 1u;
        *(_BYTE *)(v5 + 32) = 0;
        QString::QString((QString *)v17, " DTx%1 ");
        QString::arg(v16, v17, this, 16, 16, 48);
        v6 = QDebug::operator<<(&v15, v16);
        v7 = QDebug::operator<<(v6, "Dynamic tunnel websocket connection failed. Error: ");
        QDebug::operator<<(v7, &v14);
        QString::~QString(v16);
        QString::~QString(v17);
        QDebug::~QDebug((QDebug *)&v15);
        if ( !*((_BYTE *)this + 320) )
          dynamicTunnel::printWsPeerReply(this);
        QWebSocket::abort(*((QWebSocket **)this + 25));
        _InterlockedExchange((volatile __int32 *)this + 10, 5);
        tunnel::stateChanged(this);
        goto LABEL_12;
      }
      goto LABEL_14;
    }
    v18 = 2;
    v21 = "default";
    v19 = 0;
    v20 = 0;
    QMessageLogger::critical((QMessageLogger *)&v15);
    v11 = v15;
    if ( *(int *)(v15 + 40) > 1 )
      *(_DWORD *)(v15 + 72) |= 1u;
    *(_BYTE *)(v11 + 32) = 0;
    QString::QString((QString *)v17, " DTx%1 ");
    QString::arg(v16, v17, this, 16, 16, 48);
    v12 = QDebug::operator<<(&v15, v16);
    v13 = QDebug::operator<<(
            v12,
            "Dynamic tunnel websocket connection failed with error while tunnel is inactive state: ");
    QDebug::operator<<(v13, &v14);
    QString::~QString(v16);
    QString::~QString(v17);
    QDebug::~QDebug((QDebug *)&v15);
  }
LABEL_12:
  QString::~QString(&v14);
}
