// EA 0x4d1e90 _ZN24commandInterfaceAcceptorC1EP7QObject
// Alternative name is '_ZN24commandInterfaceAcceptorC2EP7QObject'
void __fastcall commandInterfaceAcceptor::commandInterfaceAcceptor(commandInterfaceAcceptor *this, QObject *a2)
{
  int v2; // edx
  _BYTE v3[32]; // [rsp+8h] [rbp-20h] BYREF

  QObject::QObject(this, a2);
  *(_QWORD *)this = &off_CBCC60;
  QLocalServer::QLocalServer((commandInterfaceAcceptor *)((char *)this + 16), nullptr);
  *((_BYTE *)this + 32) = 0;
  QObject::connect(v3, (char *)this + 16, "2newConnection()", this, "1handleNewConnection()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v3);
  tunDevice::initEnvironment(nullptr, (commandInterfaceAcceptor *)((char *)this + 16), v2);
}
