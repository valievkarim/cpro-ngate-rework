// EA 0x4b3052 _ZN24commandInterfaceAcceptor16instanceFinishedEv.cold
void __fastcall __noreturn commandInterfaceAcceptor::instanceFinished(commandInterfaceAcceptor *this)
{
  struct _Unwind_Exception *v1; // rbp
  void *v2; // r12
  void **v3; // r13

  QList<commandInterfaceInstance *>::~QList(v3);
  QString::~QString(v2);
  _Unwind_Resume(v1);
}
