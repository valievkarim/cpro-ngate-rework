// EA 0x5167b0 _ZN13dynamicTunnel13onWsConnectedEv
void __fastcall dynamicTunnel::onWsConnected(dynamicTunnel *this)
{
  __int64 v1; // rax
  __int64 v2; // rax
  int *v3; // rax
  QAbstractSocket **v4; // rbx
  QAbstractSocket *v5; // r12
  __int64 v6; // rax
  dynamicTunnel *v7; // rbx
  __int64 v8; // rax
  certificate *v9; // r12
  _QWORD *v10; // rax
  certificate *v11; // rdi
  certificate *v12; // r12
  __int64 v13; // rbx
  __int64 v14; // rax
  int v15; // eax
  char *v16; // r12
  __int64 v17; // rax
  __int64 v18; // rax
  __int64 v19; // rdi
  bool (__fastcall *v20)(tunnelCommandInterfaceReal *); // rax
  __int64 v21; // rax
  __int64 v22; // rax
  _DWORD *v23; // rax
  __m128i si128; // xmm0
  QListData *v25; // rbx
  QWebSocket *v26; // r12
  certificate **v27; // rax
  _DWORD *v28; // rax
  _DWORD *v29; // rax
  _DWORD *v30; // r13
  int v31; // eax
  __int64 v32; // rax
  __int64 v33; // rax
  QtPrivate::RefCount *v34; // r12
  __int64 v35; // rax
  QAbstractSocket **v36; // rdi
  signed __int64 v37; // rdx
  char v38; // r8
  char *v39; // r12
  QtPrivate::RefCount *v40; // rbx
  __int64 v41; // rax
  char *v42; // rdi
  signed __int64 v43; // rdx
  __int64 v44; // rax
  __int64 v45; // rax
  __int64 v46; // rax
  __int64 v47; // rax
  __int64 v48; // rax
  __int64 v49; // r12
  __int64 v50; // rax
  __int64 v51; // rax
  QAbstractSocket *v52; // [rsp+8h] [rbp-B8h]
  __int16 v53; // [rsp+1Ch] [rbp-A4h]
  __int16 v54; // [rsp+1Ch] [rbp-A4h]
  __int16 v55; // [rsp+1Eh] [rbp-A2h]
  __int64 v56; // [rsp+20h] [rbp-A0h]
  void *ptr; // [rsp+38h] [rbp-88h] BYREF
  _BYTE v59[8]; // [rsp+40h] [rbp-80h] BYREF
  __int64 v60; // [rsp+48h] [rbp-78h] BYREF
  _BYTE v61[8]; // [rsp+50h] [rbp-70h] BYREF
  __int64 v62; // [rsp+58h] [rbp-68h]
  QReadWriteLock *v63[2]; // [rsp+60h] [rbp-60h] BYREF
  certificate *v64; // [rsp+70h] [rbp-50h] BYREF
  void *v65; // [rsp+78h] [rbp-48h]
  __int64 v66; // [rsp+80h] [rbp-40h]
  char *v67; // [rsp+88h] [rbp-38h]

  v67 = "default";
  v64 = (certificate *)2;
  v65 = nullptr;
  v66 = 0;
  QMessageLogger::debug((QMessageLogger *)&v60);
  v1 = v60;
  if ( *(int *)(v60 + 40) > 1 )
    *(_DWORD *)(v60 + 72) |= 1u;
  *(_BYTE *)(v1 + 32) = 0;
  QString::QString((QString *)v63, " DTx%1 ");
  QString::arg(v61, v63, this, 16, 16, 48);
  v2 = QDebug::operator<<(&v60, v61);
  QDebug::operator<<(v2, "Dynamic tunnel websocket connection established");
  QString::~QString(v61);
  QString::~QString(v63);
  QDebug::~QDebug((QDebug *)&v60);
  v64 = (certificate *)QArrayData::shared_null;
  ptr = QListData::shared_null;
  qt_qFindChildren_helper(this, &v64, &QSslSocket::staticMetaObject, &ptr, 1);
  QString::~QString(&v64);
  if ( *(_DWORD *)ptr <= 1u )
    goto LABEL_4;
  v39 = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
  v40 = (QtPrivate::RefCount *)QListData::detach((QListData *)&ptr, *((_DWORD *)ptr + 1));
  v41 = 8LL * *((int *)ptr + 2);
  v42 = (char *)ptr + v41 + 16;
  if ( v39 != v42 )
  {
    v43 = 8LL * *((int *)ptr + 3) - v41;
    if ( v43 > 0 )
    {
      memcpy(v42, v39, v43);
      if ( (unsigned __int8)QtPrivate::RefCount::deref(v40) )
        goto LABEL_4;
      goto LABEL_70;
    }
  }
  if ( !(unsigned __int8)QtPrivate::RefCount::deref(v40) )
LABEL_70:
    QListData::dispose(v40);
LABEL_4:
  v3 = (int *)ptr;
  v4 = (QAbstractSocket **)((char *)ptr + 8 * *((int *)ptr + 2) + 16);
  if ( *(_DWORD *)ptr > 1u )
  {
    v34 = (QtPrivate::RefCount *)QListData::detach((QListData *)&ptr, *((_DWORD *)ptr + 1));
    v35 = 8LL * *((int *)ptr + 2);
    v36 = (QAbstractSocket **)((char *)ptr + v35 + 16);
    if ( v4 != v36 )
    {
      v37 = 8LL * *((int *)ptr + 3) - v35;
      if ( v37 > 0 )
        memcpy(v36, v4, v37);
    }
    v38 = QtPrivate::RefCount::deref(v34);
    v3 = (int *)ptr;
    if ( !v38 )
    {
      QListData::dispose(v34);
      v3 = (int *)ptr;
    }
  }
  v56 = (__int64)&v3[2 * v3[3] + 4];
  if ( v4 == (QAbstractSocket **)v56 )
  {
LABEL_16:
    v64 = (certificate *)2;
    v65 = nullptr;
    v66 = 0;
    v67 = "default";
    QMessageLogger::critical((QMessageLogger *)&v60);
    v6 = v60;
    if ( *(int *)(v60 + 40) > 1 )
      *(_DWORD *)(v60 + 72) |= 1u;
    *(_BYTE *)(v6 + 32) = 0;
    QString::QString((QString *)v63, " DTx%1 ");
    v7 = this;
    QString::arg(v61, v63, this, 16, 16, 48);
    v8 = QDebug::operator<<(&v60, v61);
    QDebug::operator<<(v8, "Can't get peer certificate from websocket connection. Stopping tunnel.");
    goto LABEL_19;
  }
  v52 = nullptr;
  do
  {
    v5 = *v4;
    QWebSocket::localAddress((QWebSocket *)&v60);
    QAbstractSocket::localAddress((QAbstractSocket *)v61);
    if ( !(unsigned __int8)QHostAddress::operator==(v61, &v60) )
      goto LABEL_7;
    v53 = QAbstractSocket::localPort(v5);
    if ( v53 != (unsigned __int16)QWebSocket::localPort(*((QWebSocket **)this + 25)) )
      goto LABEL_7;
    QWebSocket::peerAddress((QWebSocket *)v63);
    QAbstractSocket::peerAddress((QAbstractSocket *)&v64);
    if ( !(unsigned __int8)QHostAddress::operator==(&v64, v63) )
    {
      QHostAddress::~QHostAddress((QHostAddress *)&v64);
      QHostAddress::~QHostAddress((QHostAddress *)v63);
LABEL_7:
      QHostAddress::~QHostAddress((QHostAddress *)v61);
      QHostAddress::~QHostAddress((QHostAddress *)&v60);
      goto LABEL_8;
    }
    v54 = QAbstractSocket::peerPort(v5);
    v55 = QWebSocket::peerPort(*((QWebSocket **)this + 25));
    QHostAddress::~QHostAddress((QHostAddress *)&v64);
    QHostAddress::~QHostAddress((QHostAddress *)v63);
    QHostAddress::~QHostAddress((QHostAddress *)v61);
    QHostAddress::~QHostAddress((QHostAddress *)&v60);
    if ( v54 != v55 )
      v5 = v52;
    v52 = v5;
LABEL_8:
    ++v4;
  }
  while ( (QAbstractSocket **)v56 != v4 );
  if ( !v52 )
    goto LABEL_16;
  QSslSocket::peerCertificate((QSslSocket *)&v64);
  if ( (unsigned __int8)QSslCertificate::isNull((QSslCertificate *)&v64) )
  {
    QSslCertificate::~QSslCertificate((QSslCertificate *)&v64);
    goto LABEL_16;
  }
  QSslCertificate::~QSslCertificate((QSslCertificate *)&v64);
  QWebSocket::requestUrl((QWebSocket *)&v64);
  QUrl::toString((QString *)v61);
  QUrl::~QUrl((QUrl *)&v64);
  v9 = (certificate *)operator new(0xC8u);
  certificate::certificate(v9, nullptr);
  v64 = v9;
  v10 = (_QWORD *)operator new(0x18u);
  v10[2] = v9;
  v10[1] = QtSharedPointer::ExternalRefCountWithCustomDeleter<certificate,QtSharedPointer::NormalDeleter>::deleter;
  *((_DWORD *)v10 + 1) = 1;
  *(_DWORD *)v10 = 1;
  v65 = v10;
  QtSharedPointer::ExternalRefCountData::setQObjectShared((QtSharedPointer::ExternalRefCountData *)v10, v9, 1);
  v11 = v64;
  *((_BYTE *)v64 + 32) = 0;
  QString::operator=((char *)v11 + 40);
  v12 = v64;
  QSslSocket::peerCertificate((QSslSocket *)v63);
  certificate::loadFromQSsl(v12, (const QSslCertificate *)v63);
  QSslCertificate::~QSslCertificate((QSslCertificate *)v63);
  QSharedPointer<certificate>::operator=((char *)this + 328, &v64);
  if ( v65 )
    QSharedPointer<certificateRevocationList>::deref(v65);
  QString::~QString(v61);
  if ( !*((_BYTE *)this + 320) )
    dynamicTunnel::printWsPeerReply(this);
  v63[1] = nullptr;
  v65 = nullptr;
  v63[0] = (QReadWriteLock *)QWebSocket::disconnected;
  v13 = *((_QWORD *)this + 25);
  v64 = (certificate *)dynamicTunnel::onWsDisconnected;
  v14 = operator new(0x20u);
  *(_DWORD *)v14 = 1;
  *(_QWORD *)(v14 + 8) = &QtPrivate::QSlotObject<void (dynamicTunnel::*)(void),QtPrivate::List<>,void>::impl;
  *(_QWORD *)(v14 + 16) = v64;
  *(_QWORD *)(v14 + 24) = v65;
  QObject::connectImpl(v59, v13, v63, this, &v64, v14, 0, 0, &QWebSocket::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v59);
  QTimer::stop(*((QTimer **)this + 32));
  if ( *((_BYTE *)this + 269) )
  {
    v31 = *(_DWORD *)(*((_QWORD *)this + 41) + 80LL);
    if ( v31 != 811 && (unsigned int)(v31 - 979) > 1 )
    {
      v64 = (certificate *)2;
      v65 = nullptr;
      v66 = 0;
      v67 = "default";
      QMessageLogger::critical((QMessageLogger *)&v60);
      v32 = v60;
      if ( *(int *)(v60 + 40) > 1 )
        *(_DWORD *)(v60 + 72) |= 1u;
      *(_BYTE *)(v32 + 32) = 0;
      QString::QString((QString *)v63, " DTx%1 ");
      v7 = this;
      QString::arg(v61, v63, this, 16, 16, 48);
      v33 = QDebug::operator<<(&v60, v61);
      QDebug::operator<<(
        v33,
        "GOST based communication required but websocket connection endpoint using non GOST certificate. Stopping tunnel.");
      goto LABEL_19;
    }
  }
  if ( *((_BYTE *)this + 221) )
  {
    v64 = (certificate *)2;
    v65 = nullptr;
    v66 = 0;
    v67 = "default";
    QMessageLogger::debug((QMessageLogger *)&v60);
    v44 = v60;
    if ( *(int *)(v60 + 40) > 1 )
      *(_DWORD *)(v60 + 72) |= 1u;
    *(_BYTE *)(v44 + 32) = 0;
    QString::QString((QString *)v63, " DTx%1 ");
    v7 = this;
    QString::arg(v61, v63, this, 16, 16, 48);
    v45 = QDebug::operator<<(&v60, v61);
    QDebug::operator<<(v45, "Previously deffered tunnel stop enforced");
LABEL_19:
    QString::~QString(v61);
    QString::~QString(v63);
    QDebug::~QDebug((QDebug *)&v60);
    (*(void (__fastcall **)(dynamicTunnel *))(*(_QWORD *)v7 + 136LL))(v7);
    goto LABEL_20;
  }
  v15 = *((_DWORD *)this + 54);
  if ( !v15 )
  {
    if ( !*((_BYTE *)this + 220) )
    {
      v64 = (certificate *)2;
      v65 = nullptr;
      v66 = 0;
      v67 = "default";
      QMessageLogger::debug((QMessageLogger *)&v60);
      v47 = v60;
      if ( *(int *)(v60 + 40) > 1 )
        *(_DWORD *)(v60 + 72) |= 1u;
      *(_BYTE *)(v47 + 32) = 0;
      QString::QString((QString *)v63, " DTx%1 ");
      QString::arg(v61, v63, this, 16, 16, 48);
      v48 = QDebug::operator<<(&v60, v61);
      QDebug::operator<<(v48, "Configuring tunnel interface");
      QString::~QString(v61);
      QString::~QString(v63);
      QDebug::~QDebug((QDebug *)&v60);
      v49 = operator new(0x18u);
      *(_WORD *)(v49 + 8) = 256;
      *(_QWORD *)(v49 + 16) = QMapDataBase::shared_null;
      *(_QWORD *)v49 = off_DD7150;
      if ( *(_DWORD *)(*((_QWORD *)this + 22) + 12LL) != *(_DWORD *)(*((_QWORD *)this + 22) + 8LL) )
      {
        QVariant::QVariant(&v64, (char *)this + 176);
        QString::QString((QString *)v63, "DesiredDeviceNames");
        QMap<QString,QVariant>::insert(v49 + 16, v63, &v64);
        QString::~QString(v63);
        QVariant::~QVariant((QVariant *)&v64);
      }
      if ( *(_DWORD *)(*((_QWORD *)this + 23) + 4LL) )
      {
        QVariant::QVariant((QVariant *)&v64, (dynamicTunnel *)((char *)this + 184));
        QString::QString((QString *)v63, "ExternalDeviceName");
        QMap<QString,QVariant>::insert(v49 + 16, v63, &v64);
        QString::~QString(v63);
        QVariant::~QVariant((QVariant *)&v64);
      }
      (*(void (__fastcall **)(_QWORD, __int64, dynamicTunnel *, const char *))(**((_QWORD **)this + 26) + 96LL))(
        *((_QWORD *)this + 26),
        v49,
        this,
        "interfaceOpened");
      *((_BYTE *)this + 220) = 1;
      QObject::connect(
        &v60,
        *((_QWORD *)this + 26),
        "2receivedPacket(QByteArray)",
        this,
        "1onReceivedPktFromTUN(QByteArray)",
        0);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v60);
    }
LABEL_41:
    tunnel::stateChanged(this);
    QTimer::setInterval(*((QTimer **)this + 34), *((_DWORD *)this + 62));
    QTimer::start(*((QTimer **)this + 34));
    v63[0] = (dynamicTunnel *)((char *)this + 16);
    QWriteLocker::relock((QWriteLocker *)v63);
    v23 = *((_DWORD **)this + 28);
    si128 = _mm_load_si128((const __m128i *)&xmmword_BCED00);
    *((_QWORD *)this + 36) = 0;
    v25 = (dynamicTunnel *)((char *)this + 224);
    *((_QWORD *)this + 39) = 0;
    for ( *(__m128i *)((char *)this + 296) = si128; v23[3] != v23[2]; v23 = *((_DWORD **)this + 28) )
    {
      if ( *v23 > 1u )
      {
        QList<QByteArray>::detach_helper(v25, *(unsigned int *)(*((_QWORD *)this + 28) + 4LL));
        v23 = *((_DWORD **)this + 28);
      }
      v26 = *((QWebSocket **)this + 25);
      *((_QWORD *)this + 7) += *(int *)(*(_QWORD *)&v23[2 * v23[2] + 4] + 4LL);
      if ( *v23 > 1u )
      {
        QList<QByteArray>::detach_helper(v25, (unsigned int)v23[1]);
        v23 = *((_DWORD **)this + 28);
      }
      v27 = (certificate **)&v23[2 * v23[2] + 4];
      v64 = *v27;
      *v27 = (certificate *)QArrayData::shared_null;
      v28 = *((_DWORD **)this + 28);
      if ( *v28 > 1u )
        QList<QByteArray>::detach_helper(v25, (unsigned int)v28[1]);
      v29 = *((_DWORD **)this + 28);
      v30 = &v29[2 * v29[2] + 4];
      if ( *v29 > 1u )
      {
        QList<QByteArray>::detach(v25);
        v30 = (_DWORD *)(*((_QWORD *)this + 28) + 8LL * *(int *)(*((_QWORD *)this + 28) + 8LL) + 16);
      }
      QByteArray::~QByteArray(v30);
      QListData::erase(v25, (void **)v30);
      QWebSocket::sendBinaryMessage(v26, (const QByteArray *)&v64);
      QByteArray::~QByteArray(&v64);
    }
    if ( v63[0] && ((__int64)v63[0] & 1) != 0 )
    {
      v63[0] = (QReadWriteLock *)((unsigned __int64)v63[0] & ~1uLL);
      QReadWriteLock::unlock(v63[0]);
    }
    if ( (unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)ptr) )
      return;
LABEL_61:
    QListData::dispose(ptr);
    return;
  }
  if ( v15 != 2 )
    goto LABEL_41;
  v16 = (char *)this + 144;
  if ( (unsigned __int8)QJsonObject::isEmpty((dynamicTunnel *)((char *)this + 144))
    || !(unsigned __int8)QJsonObject::operator!=((char *)this + 128, v16) )
  {
    _InterlockedExchange((volatile __int32 *)this + 10, 3);
    if ( !*((_BYTE *)this + 120) )
    {
      v46 = operator new(0x20u);
      *(_DWORD *)v46 = 1;
      *(_QWORD *)(v46 + 24) = 0;
      *(__m128 *)(v46 + 8) = _mm_loadh_ps((const double *)&tunnel::startActions);
      QTimer::singleShotImpl(3000, 1, this, v46);
    }
    goto LABEL_41;
  }
  v64 = (certificate *)2;
  v65 = nullptr;
  v66 = 0;
  v67 = "default";
  QMessageLogger::debug((QMessageLogger *)&v60);
  v17 = v60;
  if ( *(int *)(v60 + 40) > 1 )
    *(_DWORD *)(v60 + 72) |= 1u;
  *(_BYTE *)(v17 + 32) = 0;
  QString::QString((QString *)v63, " DTx%1 ");
  QString::arg(v61, v63, this, 16, 16, 48);
  v18 = QDebug::operator<<(&v60, v61);
  QDebug::operator<<(v18, "TUN device reconfiguration started");
  QString::~QString(v61);
  QString::~QString(v63);
  QDebug::~QDebug((QDebug *)&v60);
  v19 = *((_QWORD *)this + 26);
  v20 = *(bool (__fastcall **)(tunnelCommandInterfaceReal *))(*(_QWORD *)v19 + 112LL);
  if ( v20 == tunnelCommandInterfaceReal::isLinkUp )
  {
    if ( (unsigned int)QLocalSocket::state((QLocalSocket *)(v19 + 16)) == 3 )
      goto LABEL_36;
    goto LABEL_37;
  }
  if ( !((unsigned __int8 (*)(void))v20)() )
    goto LABEL_37;
LABEL_36:
  if ( !*((_BYTE *)this + 220) )
  {
LABEL_37:
    *((_DWORD *)this + 54) = 1;
    tunnel::stateChanged(this);
    v64 = (dynamicTunnel *)((char *)this + 16);
    QWriteLocker::relock((QWriteLocker *)&v64);
    QJsonObject::operator=((char *)this + 128, v16);
    if ( v64 && ((unsigned __int8)v64 & 1) != 0 )
    {
      v64 = (certificate *)((unsigned __int64)v64 & 0xFFFFFFFFFFFFFFFELL);
      QReadWriteLock::unlock(v64);
    }
    QJsonObject::QJsonObject((QJsonObject *)&v64);
    dynamicTunnelConfig::dynamicTunnelConfig(v61, &v64);
    v21 = *((_QWORD *)this + 19);
    *((_QWORD *)this + 19) = v62;
    v62 = v21;
    QJsonObject::~QJsonObject((QJsonObject *)v61);
    QJsonObject::~QJsonObject((QJsonObject *)&v64);
    v22 = dynamicTunnel::constructConfigurationCmd(this);
    (*(void (__fastcall **)(_QWORD, __int64, dynamicTunnel *, const char *))(**((_QWORD **)this + 26) + 96LL))(
      *((_QWORD *)this + 26),
      v22,
      this,
      "interfaceConfigured");
    *((_BYTE *)this + 220) = 1;
    goto LABEL_41;
  }
  v64 = (certificate *)2;
  v65 = nullptr;
  v66 = 0;
  v67 = "default";
  QMessageLogger::critical((QMessageLogger *)&v60);
  v50 = v60;
  if ( *(int *)(v60 + 40) > 1 )
    *(_DWORD *)(v60 + 72) |= 1u;
  *(_BYTE *)(v50 + 32) = 0;
  QString::QString((QString *)v63, " DTx%1 ");
  QString::arg(v61, v63, this, 16, 16, 48);
  v51 = QDebug::operator<<(&v60, v61);
  QDebug::operator<<(
    v51,
    "Dynamic tunnel is busy with TUN device operation while configuration refresh is needed. Something bad is happening. Stopping vpn.");
  QString::~QString(v61);
  QString::~QString(v63);
  QDebug::~QDebug((QDebug *)&v60);
  *((_BYTE *)this + 221) = 1;
LABEL_20:
  if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)ptr) )
    goto LABEL_61;
}
