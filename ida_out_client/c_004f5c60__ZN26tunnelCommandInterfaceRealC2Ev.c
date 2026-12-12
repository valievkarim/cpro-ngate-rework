// EA 0x4f5c60 _ZN26tunnelCommandInterfaceRealC2Ev
// Alternative name is '_ZN26tunnelCommandInterfaceRealC1Ev'
void __fastcall tunnelCommandInterfaceReal::tunnelCommandInterfaceReal(tunnelCommandInterfaceReal *this)
{
  __int64 v2; // rax
  __int64 v3; // [rsp+0h] [rbp-A0h]
  __int64 v4; // [rsp+0h] [rbp-A0h]
  __int64 v5; // [rsp+0h] [rbp-A0h]
  __int64 v6; // [rsp+8h] [rbp-98h]
  __int64 v7; // [rsp+8h] [rbp-98h]
  __int64 v8; // [rsp+8h] [rbp-98h]
  __int64 v9; // [rsp+10h] [rbp-90h]
  __int64 v10; // [rsp+10h] [rbp-90h]
  __int64 v11; // [rsp+10h] [rbp-90h]
  _BYTE v12[8]; // [rsp+20h] [rbp-80h] BYREF
  _BYTE v13[8]; // [rsp+28h] [rbp-78h] BYREF
  _BYTE v14[8]; // [rsp+30h] [rbp-70h] BYREF
  _BYTE v15[8]; // [rsp+38h] [rbp-68h] BYREF
  _QWORD v16[2]; // [rsp+40h] [rbp-60h] BYREF
  __int64 v17; // [rsp+50h] [rbp-50h] BYREF
  __int64 v18; // [rsp+58h] [rbp-48h]
  __int64 v19; // [rsp+60h] [rbp-40h]
  char *v20; // [rsp+68h] [rbp-38h]

  QObject::QObject(this, nullptr);
  *(_QWORD *)this = &off_DD6160;
  QLocalSocket::QLocalSocket((tunnelCommandInterfaceReal *)((char *)this + 16), this);
  QTimer::QTimer((tunnelCommandInterfaceReal *)((char *)this + 32), this);
  *((_QWORD *)this + 15) = &QArrayData::shared_null;
  *((__m128 *)this + 5) = _mm_loadh_ps((const double *)&QListData::shared_null);
  QLocalServer::QLocalServer((tunnelCommandInterfaceReal *)((char *)this + 136), this);
  QLocalSocket::QLocalSocket((tunnelCommandInterfaceReal *)((char *)this + 152), this);
  *((_QWORD *)this + 22) = 0;
  *((_QWORD *)this + 24) = QMapDataBase::shared_null;
  QObject::connect(v12, (char *)this + 16, "2connected()", this, "1handleConnectedSocket()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v12);
  QObject::connect(
    v13,
    (char *)this + 16,
    "2error(QLocalSocket::LocalSocketError)",
    this,
    "1handleSocketError(QLocalSocket::LocalSocketError)",
    0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v13);
  *((_DWORD *)this + 24) = 0;
  *((_OWORD *)this + 4) = 0;
  *((_DWORD *)this + 32) = -1;
  *(_OWORD *)((char *)this + 104) = 0;
  QMetaObject::normalizedType((QMetaObject *)&v17, "tunnelCommand");
  QMetaType::registerNormalizedType(
    &v17,
    QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelCommand,true>::Destruct,
    QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelCommand,true>::Construct,
    24,
    3,
    0,
    (char *)this + 80,
    (char *)this + 152,
    (char *)this + 136);
  QByteArray::~QByteArray(&v17);
  QMetaObject::normalizedType((QMetaObject *)&v17, "tunnelResponse");
  QMetaType::registerNormalizedType(
    &v17,
    QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelResponse,true>::Destruct,
    QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelResponse,true>::Construct,
    24,
    3,
    0,
    v3,
    v6,
    v9);
  QByteArray::~QByteArray(&v17);
  QMetaObject::normalizedType((QMetaObject *)&v17, "tunnelCommand *");
  QMetaType::registerNormalizedType(
    &v17,
    QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelCommand *,true>::Destruct,
    QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelCommand *,true>::Construct,
    8,
    4,
    0,
    v4,
    v7,
    v10);
  QByteArray::~QByteArray(&v17);
  QMetaObject::normalizedType((QMetaObject *)&v17, "tunnelResponse *");
  QMetaType::registerNormalizedType(
    &v17,
    QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelResponse *,true>::Destruct,
    QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelResponse *,true>::Construct,
    8,
    4,
    0,
    v5,
    v8,
    v11);
  QByteArray::~QByteArray(&v17);
  QObject::connect(v14, (char *)this + 32, "2timeout()", this, "1handleReconnectTimeout()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v14);
  v17 = 2;
  *((_BYTE *)this + 60) |= 1u;
  v18 = 0;
  v19 = 0;
  v20 = "default";
  QMessageLogger::debug((QMessageLogger *)v16);
  QDebug::operator<<(v16, "Tunnel service command interface created");
  QDebug::~QDebug((QDebug *)v16);
  v16[1] = 0;
  v18 = 0;
  v16[0] = tunnelCommandInterfaceReal::flushSendQueue;
  v17 = (__int64)tunnelCommandInterfaceReal::onFlushSendQueue;
  v2 = operator new(0x20u);
  *(_DWORD *)v2 = 1;
  *(_QWORD *)(v2 + 8) = QtPrivate::QSlotObject<void (tunnelCommandInterfaceReal::*)(void),QtPrivate::List<>,void>::impl;
  *(_QWORD *)(v2 + 16) = v17;
  *(_QWORD *)(v2 + 24) = v18;
  QObject::connectImpl(v15, this, v16, this, &v17, v2, 0, 0, &tunnelCommandInterfaceReal::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v15);
  *((_QWORD *)this + 21) = 0;
  *((_DWORD *)this + 46) = -1;
}
