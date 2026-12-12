// EA 0x4b385a _ZN24commandInterfaceAcceptorC2EP7QObject.cold
void __fastcall __noreturn commandInterfaceAcceptor::commandInterfaceAcceptor(
        commandInterfaceAcceptor *this,
        QObject *a2)
{
  QObject *v2; // rbp
  QLocalServer *v3; // r12
  struct _Unwind_Exception *v4; // r13

  QLocalServer::~QLocalServer(v3);
  QObject::~QObject(v2);
  _Unwind_Resume(v4);
}
