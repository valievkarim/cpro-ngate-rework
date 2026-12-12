// EA 0x4f2d20 _ZN26tunnelCommandInterfaceReal21handleConnectedSocketEv
void __fastcall tunnelCommandInterfaceReal::handleConnectedSocket(
        tunnelCommandInterfaceReal *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        void **a5)
{
  __int64 v6; // rax
  __int64 v7; // rax
  _BYTE v8[8]; // [rsp+8h] [rbp-70h] BYREF
  __int64 (__fastcall *v9)(QIODevice *__hidden); // [rsp+10h] [rbp-68h] BYREF
  __int64 v10; // [rsp+18h] [rbp-60h]
  __int64 v11; // [rsp+20h] [rbp-58h] BYREF
  __int64 v12; // [rsp+28h] [rbp-50h]
  __int64 v13; // [rsp+30h] [rbp-48h]
  char *v14; // [rsp+38h] [rbp-40h]

  QMetaObject::activate(this, (QObject *)&tunnelCommandInterface::staticMetaObject, nullptr, 0, a5);
  v11 = 2;
  v12 = 0;
  v13 = 0;
  v14 = "default";
  QMessageLogger::debug((QMessageLogger *)&v9);
  QDebug::operator<<(&v9, "Connected to local socket");
  QDebug::~QDebug((QDebug *)&v9);
  tunnelCommandInterfaceReal::handleWrite(this, 0);
  *((_DWORD *)this + 32) = -1;
  v10 = 0;
  v9 = (__int64 (__fastcall *)(QIODevice *__hidden))QIODevice::bytesWritten;
  v12 = 0;
  v11 = (__int64)tunnelCommandInterfaceReal::handleWrite;
  v6 = operator new(0x20u);
  *(_DWORD *)v6 = 1;
  *(_QWORD *)(v6 + 8) = QtPrivate::QSlotObject<void (tunnelCommandInterfaceReal::*)(long long),QtPrivate::List<long long>,void>::impl;
  *(_QWORD *)(v6 + 16) = v11;
  *(_QWORD *)(v6 + 24) = v12;
  QObject::connectImpl(v8, (char *)this + 16, &v9, this, &v11, v6, 0, 0, &QIODevice::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v8);
  v10 = 0;
  v12 = 0;
  v9 = QIODevice::readyRead;
  v11 = (__int64)tunnelCommandInterfaceReal::handleRead;
  v7 = operator new(0x20u);
  *(_DWORD *)v7 = 1;
  *(_QWORD *)(v7 + 8) = QtPrivate::QSlotObject<void (tunnelCommandInterfaceReal::*)(void),QtPrivate::List<>,void>::impl;
  *(_QWORD *)(v7 + 16) = v11;
  *(_QWORD *)(v7 + 24) = v12;
  QObject::connectImpl(v8, (char *)this + 16, &v9, this, &v11, v7, 0, 0, &QIODevice::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v8);
}
