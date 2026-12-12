// EA 0x511c10 _ZN13dynamicTunnel16onWsDisconnectedEv
void __fastcall dynamicTunnel::onWsDisconnected(
        dynamicTunnel *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        const QMetaObject *a6)
{
  QListData *v8; // rbx
  QObject *v9; // rdi
  void **v10; // r14
  _DWORD *v11; // rax
  int v12; // ecx
  _DWORD *v13; // rax
  _DWORD *v14; // rax
  __int64 v15; // rdx
  __int64 v16; // r12
  _DWORD *v17; // r15
  volatile signed __int32 *v18; // r14
  __int64 v19; // rax
  __int64 v20; // rdx
  _DWORD *v21; // rdi
  volatile __int32 *v22; // r15
  _DWORD *v23; // r14
  __int64 v24; // rax
  __int64 v25; // rdx
  _DWORD *v26; // r12
  __int64 v27; // rax
  _DWORD *v28; // rdi
  signed __int64 v29; // rdx
  _DWORD *v30; // r14
  _DWORD *v31; // r12
  __int64 v32; // rax
  __int64 v33; // rdx
  _DWORD *v34; // rdi
  _DWORD *v35; // r8
  __int64 v36; // rax
  __int64 v37; // rdx
  void **v38; // rdi
  _DWORD *v39; // rax
  __int64 v40; // rax
  __int64 v41; // rax
  __int64 v42; // rax
  __int32 v43; // eax
  _DWORD *v44; // rax
  __int64 v45; // rax
  _DWORD *v46; // rax
  __int64 v47; // rax
  __int64 v48; // rax
  __int64 v49; // rax
  _DWORD *v50; // rax
  __int64 v51; // rax
  __int64 v52; // rax
  __int64 v53; // rax
  _DWORD *v54; // rax
  __int64 v55; // rax
  _DWORD *v56; // [rsp+8h] [rbp-90h]
  QtPrivate::RefCount *v57; // [rsp+18h] [rbp-80h] BYREF
  _DWORD *v58; // [rsp+20h] [rbp-78h] BYREF
  char v59[8]; // [rsp+28h] [rbp-70h] BYREF
  QtPrivate::RefCount *v60[2]; // [rsp+30h] [rbp-68h] BYREF
  __int64 v61; // [rsp+40h] [rbp-58h] BYREF
  __int64 v62; // [rsp+48h] [rbp-50h]
  __int64 v63; // [rsp+50h] [rbp-48h]
  char *v64; // [rsp+58h] [rbp-40h]

  v8 = (dynamicTunnel *)((char *)this + 280);
  v9 = *((QObject **)this + 25);
  v60[1] = nullptr;
  v60[0] = (QtPrivate::RefCount *)QWebSocket::disconnected;
  v62 = 0;
  v61 = (__int64)dynamicTunnel::onWsDisconnected;
  QObject::disconnectImpl(
    v9,
    (const QObject *)v60,
    (void **)this,
    (const QObject *)&v61,
    (void **)&QWebSocket::staticMetaObject,
    a6);
  QTimer::stop(*((QTimer **)this + 32));
  QTimer::stop(*((QTimer **)this + 34));
LABEL_4:
  v11 = *((_DWORD **)this + 35);
  v12 = v11[2];
  if ( v11[3] != v12 )
  {
    while ( 1 )
    {
      if ( *v11 > 1u )
      {
        v30 = &v11[2 * v12 + 4];
        v31 = (_DWORD *)QListData::detach(v8, v11[1]);
        v32 = *((_QWORD *)this + 35);
        v33 = 8LL * *(int *)(v32 + 8);
        v34 = (_DWORD *)(v32 + v33 + 16);
        if ( v30 != v34 && 8LL * *(int *)(v32 + 12) - v33 > 0 )
          memcpy(v34, v30, 8LL * *(int *)(v32 + 12) - v33);
        if ( *v31 && (*v31 == -1 || _InterlockedSub(v31, 1u)) )
        {
          v11 = *((_DWORD **)this + 35);
        }
        else
        {
          QListData::dispose(v31);
          v11 = *((_DWORD **)this + 35);
        }
      }
      QTimer::stop(*(QTimer **)&v11[2 * v11[2] + 4]);
      v13 = *((_DWORD **)this + 35);
      if ( *v13 > 1u )
      {
        v23 = &v13[2 * v13[2] + 4];
        v24 = QListData::detach(v8, v13[1]);
        v25 = *((_QWORD *)this + 35);
        v26 = (_DWORD *)v24;
        v27 = 8LL * *(int *)(v25 + 8);
        v28 = (_DWORD *)(v25 + v27 + 16);
        if ( v23 != v28 )
        {
          v29 = 8LL * *(int *)(v25 + 12) - v27;
          if ( v29 > 0 )
            memcpy(v28, v23, v29);
        }
        if ( !*v26 || *v26 != -1 && !_InterlockedSub(v26, 1u) )
          QListData::dispose(v26);
      }
      v14 = *((_DWORD **)this + 35);
      v15 = (int)v14[2];
      v16 = *(_QWORD *)&v14[2 * v15 + 4];
      if ( *v14 <= 1u )
        goto LABEL_2;
      v17 = &v14[2 * v15 + 4];
      v18 = (volatile signed __int32 *)QListData::detach(v8, v14[1]);
      v19 = *((_QWORD *)this + 35);
      v20 = 8LL * *(int *)(v19 + 8);
      v21 = (_DWORD *)(v19 + v20 + 16);
      if ( v17 != v21 && 8LL * *(int *)(v19 + 12) - v20 > 0 )
        memcpy(v21, v17, 8LL * *(int *)(v19 + 12) - v20);
      if ( !*v18 || *v18 != -1 && !_InterlockedSub(v18, 1u) )
        break;
      v14 = *((_DWORD **)this + 35);
      v10 = (void **)&v14[2 * v14[2] + 4];
      if ( *v14 <= 1u )
      {
LABEL_3:
        QListData::erase(v8, v10);
        if ( !v16 )
          goto LABEL_4;
        goto LABEL_17;
      }
LABEL_15:
      if ( *v14 > 1u )
      {
        v35 = (_DWORD *)QListData::detach(v8, v14[1]);
        v36 = *((_QWORD *)this + 35);
        v37 = 8LL * *(int *)(v36 + 8);
        v38 = (void **)(v36 + v37 + 16);
        if ( v10 != v38 && 8LL * *(int *)(v36 + 12) - v37 > 0 )
        {
          v56 = v35;
          memcpy(v38, v10, 8LL * *(int *)(v36 + 12) - v37);
          v35 = v56;
        }
        if ( *v35 && (*v35 == -1 || _InterlockedSub(v35, 1u)) )
        {
          v14 = *((_DWORD **)this + 35);
        }
        else
        {
          QListData::dispose(v35);
          v14 = *((_DWORD **)this + 35);
        }
      }
      QListData::erase(v8, (void **)&v14[2 * v14[2] + 4]);
      if ( !v16 )
        goto LABEL_4;
LABEL_17:
      (*(void (__fastcall **)(__int64))(*(_QWORD *)v16 + 32LL))(v16);
      v11 = *((_DWORD **)this + 35);
      v12 = v11[2];
      if ( v11[3] == v12 )
        goto LABEL_18;
    }
    QListData::dispose((void *)v18);
    v14 = *((_DWORD **)this + 35);
LABEL_2:
    v10 = (void **)&v14[2 * v14[2] + 4];
    if ( *v14 <= 1u )
      goto LABEL_3;
    goto LABEL_15;
  }
LABEL_18:
  QWebSocket::closeReason((QWebSocket *)&v58);
  if ( v58[1] )
  {
    QWebSocket::closeReason((QWebSocket *)v59);
    QWebSocket::closeCode(*((QWebSocket **)this + 25));
    getCloseCodeText((QString *)&v61);
    operator+((QString *)v60);
    v57 = v60[0];
    QtPrivate::RefCount::ref(v60[0]);
    QString::append((QString *)&v57, (const QString *)v59);
    QString::~QString(v60);
    QString::~QString(&v61);
    QString::~QString(v59);
  }
  else
  {
    QWebSocket::closeCode(*((QWebSocket **)this + 25));
    getCloseCodeText((QString *)&v57);
  }
  QString::~QString(&v58);
  v22 = (volatile __int32 *)((char *)this + 40);
  switch ( *((_DWORD *)this + 10) )
  {
    case 0:
    case 5:
      break;
    case 2:
      v61 = 2;
      v62 = 0;
      v63 = 0;
      v64 = "default";
      QMessageLogger::critical((QMessageLogger *)&v58);
      v44 = v58;
      if ( (int)v58[10] > 1 )
        v58[18] |= 1u;
      *((_BYTE *)v44 + 32) = 0;
      QString::QString((QString *)v60, " DTx%1 ");
      QString::arg(v59, v60, this, 16, 16, 48);
      v45 = QDebug::operator<<(&v58, v59);
      QDebug::operator<<(
        v45,
        "Dynamic tunnel websocket disconnect detected while not yet connected, should not be happening");
      QString::~QString(v59);
      QString::~QString(v60);
      QDebug::~QDebug((QDebug *)&v58);
      _InterlockedExchange(v22, 5);
      goto LABEL_55;
    case 3:
      v61 = 2;
      v62 = 0;
      v63 = 0;
      v64 = "default";
      QMessageLogger::critical((QMessageLogger *)&v58);
      v50 = v58;
      if ( (int)v58[10] > 1 )
        v58[18] |= 1u;
      *((_BYTE *)v50 + 32) = 0;
      QString::QString((QString *)v60, " DTx%1 ");
      QString::arg(v59, v60, this, 16, 16, 48);
      v51 = QDebug::operator<<(&v58, v59);
      v52 = QDebug::operator<<(v51, "Dynamic tunnel websocket connection unexpectedly closed (");
      v53 = QDebug::operator<<(v52, &v57);
      QDebug::operator<<(v53, ")");
      goto LABEL_58;
    case 4:
      v61 = 2;
      v62 = 0;
      v63 = 0;
      v64 = "default";
      QMessageLogger::debug((QMessageLogger *)&v58);
      v39 = v58;
      if ( (int)v58[10] > 1 )
        v58[18] |= 1u;
      *((_BYTE *)v39 + 32) = 0;
      QString::QString((QString *)v60, " DTx%1 ");
      QString::arg(v59, v60, this, 16, 16, 48);
      v40 = QDebug::operator<<(&v58, v59);
      v41 = QDebug::operator<<(v40, "Dynamic tunnel websocket connection closed (");
      v42 = QDebug::operator<<(v41, &v57);
      QDebug::operator<<(v42, ")");
      QString::~QString(v59);
      QString::~QString(v60);
      QDebug::~QDebug((QDebug *)&v58);
      if ( *((_DWORD *)this + 54) )
        break;
      v43 = 0;
      goto LABEL_49;
    case 6:
LABEL_55:
      v61 = 2;
      v62 = 0;
      v63 = 0;
      v64 = "default";
      QMessageLogger::critical((QMessageLogger *)&v58);
      v46 = v58;
      if ( (int)v58[10] > 1 )
        v58[18] |= 1u;
      *((_BYTE *)v46 + 32) = 0;
      QString::QString((QString *)v60, " DTx%1 ");
      QString::arg(v59, v60, this, 16, 16, 48);
      v47 = QDebug::operator<<(&v58, v59);
      v48 = QDebug::operator<<(v47, "Dynamic tunnel websocket connection closed (");
      v49 = QDebug::operator<<(v48, &v57);
      QDebug::operator<<(v49, ") before reopening");
LABEL_58:
      QString::~QString(v59);
      QString::~QString(v60);
      QDebug::~QDebug((QDebug *)&v58);
      v43 = 5;
LABEL_49:
      _InterlockedExchange(v22, v43);
      tunnel::stateChanged(this);
      break;
    default:
      v61 = 2;
      v62 = 0;
      v63 = 0;
      v64 = "default";
      QMessageLogger::critical((QMessageLogger *)&v58);
      v54 = v58;
      if ( (int)v58[10] > 1 )
        v58[18] |= 1u;
      *((_BYTE *)v54 + 32) = 0;
      QString::QString((QString *)v60, " DTx%1 ");
      QString::arg(v59, v60, this, 16, 16, 48);
      v55 = QDebug::operator<<(&v58, v59);
      QDebug::operator<<(
        v55,
        "Dynamic tunnel websocket connection unexpectedly closed while tunnel is in unknown state. Stopping tunnel");
      QString::~QString(v59);
      QString::~QString(v60);
      QDebug::~QDebug((QDebug *)&v58);
      (*(void (__fastcall **)(dynamicTunnel *))(*(_QWORD *)this + 136LL))(this);
      break;
  }
  QString::~QString(&v57);
}
