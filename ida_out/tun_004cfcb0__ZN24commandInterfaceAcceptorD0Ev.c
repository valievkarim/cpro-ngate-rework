// EA 0x4cfcb0 _ZN24commandInterfaceAcceptorD0Ev
void __fastcall commandInterfaceAcceptor::~commandInterfaceAcceptor(commandInterfaceAcceptor *this)
{
  QLocalServer *v1; // r12

  v1 = (commandInterfaceAcceptor *)((char *)this + 16);
  *(_QWORD *)this = &off_CBCC60;
  if ( (unsigned __int8)QLocalServer::isListening((commandInterfaceAcceptor *)((char *)this + 16)) )
    QLocalServer::close(v1);
  QLocalServer::~QLocalServer(v1);
  QObject::~QObject(this);
  operator delete(this);
}
