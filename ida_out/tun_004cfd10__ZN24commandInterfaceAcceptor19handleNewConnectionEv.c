// EA 0x4cfd10 _ZN24commandInterfaceAcceptor19handleNewConnectionEv
void __fastcall commandInterfaceAcceptor::handleNewConnection(commandInterfaceAcceptor *this)
{
  QLocalSocket *PendingConnection; // r14
  __int64 v2; // rax
  commandInterfaceInstance *v3; // [rsp-90h] [rbp-90h]
  _BYTE v4[16]; // [rsp-88h] [rbp-88h] BYREF
  _QWORD v5[2]; // [rsp-78h] [rbp-78h] BYREF
  void (__fastcall *v6)(commandInterfaceAcceptor *); // [rsp-68h] [rbp-68h] BYREF
  __int64 v7; // [rsp-60h] [rbp-60h]
  __int64 v8; // [rsp-58h] [rbp-58h]
  __int64 v9; // [rsp-50h] [rbp-50h]
  __int64 v10; // [rsp-48h] [rbp-48h]
  char *v11; // [rsp-40h] [rbp-40h]

  if ( !*((_BYTE *)this + 32) )
  {
    if ( (unsigned __int8)QLocalServer::hasPendingConnections((commandInterfaceAcceptor *)((char *)this + 16)) )
    {
      v8 = 2;
      PendingConnection = (QLocalSocket *)QLocalServer::nextPendingConnection((commandInterfaceAcceptor *)((char *)this + 16));
      v9 = 0;
      v10 = 0;
      v11 = "default";
      QMessageLogger::debug((QMessageLogger *)&v6);
      QDebug::operator<<(&v6, "Accepted new command interface connection");
      QDebug::~QDebug((QDebug *)&v6);
      v3 = (commandInterfaceInstance *)operator new(0x58u);
      commandInterfaceInstance::commandInterfaceInstance(v3, PendingConnection, this);
      v5[1] = 0;
      v7 = 0;
      v5[0] = QObject::destroyed;
      v6 = commandInterfaceAcceptor::instanceFinished;
      v2 = operator new(0x20u);
      *(_DWORD *)v2 = 1;
      *(_QWORD *)(v2 + 8) = QtPrivate::QSlotObject<void (commandInterfaceAcceptor::*)(void),QtPrivate::List<>,void>::impl;
      *(_QWORD *)(v2 + 16) = v6;
      *(_QWORD *)(v2 + 24) = v7;
      QObject::connectImpl(v4, v3, v5, this, &v6, v2, 0, 0, &QObject::staticMetaObject);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)v4);
    }
  }
}
