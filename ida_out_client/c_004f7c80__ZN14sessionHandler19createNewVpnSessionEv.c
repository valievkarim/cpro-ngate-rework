// EA 0x4f7c80 _ZN14sessionHandler19createNewVpnSessionEv
__int64 __fastcall sessionHandler::createNewVpnSession(tunnelCommandInterface **this)
{
  vpnSession *v1; // rbp
  __int64 v2; // rsi
  __int64 v3; // rax
  __int64 v4; // rsi
  __int64 v5; // rax
  __int64 v6; // rsi
  __int64 v7; // rax
  __int64 v8; // rsi
  __int64 v9; // rax
  __int64 v10; // rsi
  __int64 v11; // rax
  __int64 v12; // r9
  __int64 v13; // rsi
  __int64 v14; // rax
  __int64 v15; // r9
  _BYTE v17[8]; // [rsp+18h] [rbp-70h] BYREF
  __int64 (__fastcall *v18)(vpnSession *__hidden); // [rsp+20h] [rbp-68h] BYREF
  __int64 v19; // [rsp+28h] [rbp-60h]
  __int64 v20; // [rsp+30h] [rbp-58h] BYREF
  __int64 v21; // [rsp+38h] [rbp-50h]
  __int64 v22; // [rsp+40h] [rbp-48h]
  char *v23; // [rsp+48h] [rbp-40h]

  v1 = (vpnSession *)operator new(0x198u);
  vpnSession::vpnSession(v1, *(this + 13), nullptr);
  *(this + 14) = v1;
  v20 = 2;
  v21 = 0;
  v22 = 0;
  v23 = "default";
  QMessageLogger::info((QMessageLogger *)&v18);
  QDebug::operator<<(&v18, "VPN session created");
  QDebug::~QDebug((QDebug *)&v18);
  *((_BYTE *)*(this + 14) + 239) = 1;
  *((_DWORD *)*(this + 14) + 54) = *((_DWORD *)this + 19);
  *((_WORD *)*(this + 14) + 110) = *((_WORD *)this + 40);
  *((_DWORD *)*(this + 14) + 56) = *((_DWORD *)this + 21);
  *((_DWORD *)*(this + 14) + 57) = *((_DWORD *)this + 23);
  *((_DWORD *)*(this + 14) + 58) = *((_DWORD *)this + 24);
  *((_WORD *)*(this + 14) + 118) = *((_WORD *)this + 50);
  *((_BYTE *)*(this + 14) + 238) = *((_BYTE *)this + 102);
  v19 = 0;
  v2 = (__int64)*(this + 14);
  v18 = vpnSession::credentialsRequested;
  v20 = (__int64)sessionHandler::onCredentialsRequested;
  v21 = 0;
  v3 = operator new(0x20u);
  *(_DWORD *)v3 = 1;
  *(_QWORD *)(v3 + 8) = &QtPrivate::QSlotObject<void (sessionHandler::*)(void),QtPrivate::List<>,void>::impl;
  *(_QWORD *)(v3 + 16) = v20;
  *(_QWORD *)(v3 + 24) = v21;
  QObject::connectImpl(v17, v2, &v18, this, &v20, v3, 0, 0, &vpnSession::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v17);
  v4 = (__int64)*(this + 14);
  v19 = 0;
  v18 = vpnSession::certificateRequested;
  v20 = (__int64)sessionHandler::onCertificateRequested;
  v21 = 0;
  v5 = operator new(0x20u);
  *(_QWORD *)(v5 + 8) = &QtPrivate::QSlotObject<void (sessionHandler::*)(void),QtPrivate::List<>,void>::impl;
  *(_DWORD *)v5 = 1;
  *(_QWORD *)(v5 + 16) = v20;
  *(_QWORD *)(v5 + 24) = v21;
  QObject::connectImpl(v17, v4, &v18, this, &v20, v5, 0, 0, &vpnSession::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v17);
  v6 = (__int64)*(this + 14);
  v19 = 0;
  v18 = (__int64 (__fastcall *)(vpnSession *__hidden))&vpnSession::otpRequested;
  v20 = (__int64)&sessionHandler::onOtpRequested;
  v21 = 0;
  v7 = operator new(0x20u);
  *(_DWORD *)v7 = 1;
  *(_QWORD *)(v7 + 8) = &QtPrivate::QSlotObject<void (sessionHandler::*)(QString),QtPrivate::List<QString>,void>::impl;
  *(_QWORD *)(v7 + 16) = v20;
  *(_QWORD *)(v7 + 24) = v21;
  QObject::connectImpl(v17, v6, &v18, this, &v20, v7, 0, 0, &vpnSession::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v17);
  v8 = (__int64)*(this + 14);
  v19 = 0;
  v18 = vpnSession::crlDecisionRequested;
  v20 = (__int64)sessionHandler::onCrlDecisionRequested;
  v21 = 0;
  v9 = operator new(0x20u);
  *(_QWORD *)(v9 + 8) = &QtPrivate::QSlotObject<void (sessionHandler::*)(void),QtPrivate::List<>,void>::impl;
  *(_DWORD *)v9 = 1;
  *(_QWORD *)(v9 + 16) = v20;
  *(_QWORD *)(v9 + 24) = v21;
  QObject::connectImpl(v17, v8, &v18, this, &v20, v9, 0, 0, &vpnSession::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v17);
  v10 = (__int64)*(this + 14);
  v19 = 0;
  v18 = vpnSession::stateUpdated;
  v20 = (__int64)sessionHandler::onUpdateStatus;
  v21 = 0;
  v11 = operator new(0x20u);
  *(_QWORD *)(v11 + 8) = &QtPrivate::QSlotObject<void (sessionHandler::*)(void),QtPrivate::List<>,void>::impl;
  *(_DWORD *)v11 = 1;
  *(_QWORD *)(v11 + 16) = v20;
  *(_QWORD *)(v11 + 24) = v21;
  QObject::connectImpl(v17, v10, &v18, this, &v20, v11, 0, 0, &vpnSession::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v17);
  sessionHandler::onUpdateStatus((sessionHandler *)this);
  QMetaObject::invokeMethod(
    *(this + 14),
    "setGatewayUrl",
    2,
    0,
    0,
    v12,
    this + 2,
    "QUrl",
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);
  v13 = (__int64)*(this + 14);
  v19 = 0;
  v21 = 0;
  v18 = vpnSession::stopped;
  v20 = (__int64)sessionHandler::onFinish;
  v14 = operator new(0x20u);
  *(_QWORD *)(v14 + 8) = &QtPrivate::QSlotObject<void (sessionHandler::*)(void),QtPrivate::List<>,void>::impl;
  *(_DWORD *)v14 = 1;
  *(_QWORD *)(v14 + 16) = v20;
  *(_QWORD *)(v14 + 24) = v21;
  QObject::connectImpl(v17, v13, &v18, this, &v20, v14, 0, 0, &vpnSession::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v17);
  return QMetaObject::invokeMethod(
           *(this + 14),
           "resolveAndStart",
           2,
           0,
           0,
           v15,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0,
           0);
}
