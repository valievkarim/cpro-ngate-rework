// EA 0x5107f0 _ZN13dynamicTunnel30onWsConnectionTimeoutTriggeredEv
void __fastcall dynamicTunnel::onWsConnectionTimeoutTriggered(QWebSocket **this)
{
  __int64 v1; // rax
  __int64 v2; // rax
  __int64 v3; // rax
  __int64 v4; // rax
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  __int64 v13; // rax
  __int64 v14; // [rsp+8h] [rbp-60h] BYREF
  _BYTE v15[8]; // [rsp+10h] [rbp-58h] BYREF
  _BYTE v16[8]; // [rsp+18h] [rbp-50h] BYREF
  __int64 v17; // [rsp+20h] [rbp-48h]
  __int64 v18; // [rsp+28h] [rbp-40h]
  __int64 v19; // [rsp+30h] [rbp-38h]
  char *v20; // [rsp+38h] [rbp-30h]

  v1 = *((unsigned int *)this + 10);
  v17 = 2;
  v18 = 0;
  v19 = 0;
  switch ( v1 )
  {
    case 0LL:
    case 5LL:
      v20 = "default";
      QMessageLogger::critical((QMessageLogger *)&v14);
      v2 = v14;
      if ( *(int *)(v14 + 40) > 1 )
        *(_DWORD *)(v14 + 72) |= 1u;
      *(_BYTE *)(v2 + 32) = 0;
      QString::QString((QString *)v16, " DTx%1 ");
      QString::arg(v15, v16, this, 16, 16, 48);
      v3 = QDebug::operator<<(&v14, v15);
      QDebug::operator<<(v3, "Websocket connection timeout while tunnel is inactive state (should not be happening).");
      goto LABEL_5;
    case 2LL:
      v20 = "default";
      QMessageLogger::critical((QMessageLogger *)&v14);
      v4 = v14;
      if ( *(int *)(v14 + 40) > 1 )
        *(_DWORD *)(v14 + 72) |= 1u;
      *(_BYTE *)(v4 + 32) = 0;
      QString::QString((QString *)v16, " DTx%1 ");
      QString::arg(v15, v16, this, 16, 16, 48);
      v5 = QDebug::operator<<(&v14, v15);
      QDebug::operator<<(v5, "Websocket connection timeout while tunnel is opening. Aborting connection.");
      goto LABEL_9;
    case 3LL:
      v20 = "default";
      QMessageLogger::critical((QMessageLogger *)&v14);
      v6 = v14;
      if ( *(int *)(v14 + 40) > 1 )
        *(_DWORD *)(v14 + 72) |= 1u;
      *(_BYTE *)(v6 + 32) = 0;
      QString::QString((QString *)v16, " DTx%1 ");
      QString::arg(v15, v16, this, 16, 16, 48);
      v7 = QDebug::operator<<(&v14, v15);
      QDebug::operator<<(v7, "Websocket connection timeout while tunnel is opened (should not be happening).");
LABEL_5:
      QString::~QString(v15);
      QString::~QString(v16);
      QDebug::~QDebug((QDebug *)&v14);
      return;
    case 4LL:
      v20 = "default";
      QMessageLogger::critical((QMessageLogger *)&v14);
      v8 = v14;
      if ( *(int *)(v14 + 40) > 1 )
        *(_DWORD *)(v14 + 72) |= 1u;
      *(_BYTE *)(v8 + 32) = 0;
      QString::QString((QString *)v16, " DTx%1 ");
      QString::arg(v15, v16, this, 16, 16, 48);
      v9 = QDebug::operator<<(&v14, v15);
      QDebug::operator<<(v9, "Websocket connection timeout while tunnel is closing. Aborting connection.");
      QString::~QString(v15);
      QString::~QString(v16);
      QDebug::~QDebug((QDebug *)&v14);
      QWebSocket::abort(*(this + 25));
      return;
    case 6LL:
      v20 = "default";
      QMessageLogger::critical((QMessageLogger *)&v14);
      v10 = v14;
      if ( *(int *)(v14 + 40) > 1 )
        *(_DWORD *)(v14 + 72) |= 1u;
      *(_BYTE *)(v10 + 32) = 0;
      QString::QString((QString *)v16, " DTx%1 ");
      QString::arg(v15, v16, this, 16, 16, 48);
      v11 = QDebug::operator<<(&v14, v15);
      QDebug::operator<<(v11, "Websocket connection timeout while tunnel is reopening. Aborting connection.");
LABEL_9:
      QString::~QString(v15);
      QString::~QString(v16);
      QDebug::~QDebug((QDebug *)&v14);
      tunnel::stateChanged((tunnel *)this);
      break;
    default:
      v20 = "default";
      QMessageLogger::critical((QMessageLogger *)&v14);
      v12 = v14;
      if ( *(int *)(v14 + 40) > 1 )
        *(_DWORD *)(v14 + 72) |= 1u;
      *(_BYTE *)(v12 + 32) = 0;
      QString::QString((QString *)v16, " DTx%1 ");
      QString::arg(v15, v16, this, 16, 16, 48);
      v13 = QDebug::operator<<(&v14, v15);
      QDebug::operator<<(
        v13,
        "Websocket connection timeout while tunnel is in unknown state (should not be happening). Stopping tunnel.");
      QString::~QString(v15);
      QString::~QString(v16);
      QDebug::~QDebug((QDebug *)&v14);
      (*((void (__fastcall **)(QWebSocket **))*this + 17))(this);
      break;
  }
}
