// EA 0x4b3134 _ZN24commandInterfaceAcceptor4stopEv.cold
void __fastcall __noreturn commandInterfaceAcceptor::stop(
        commandInterfaceAcceptor *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        void **a7,
        __int64 a8,
        __int64 a9,
        __int64 a10,
        __int64 a11,
        void *a12)
{
  struct _Unwind_Exception *v12; // rbx
  QDebug *v13; // rbp
  void *v14; // r12

  QString::~QString(v14);
  QDebug::~QDebug(v13);
  QList<commandInterfaceInstance *>::~QList(&a12);
  QList<commandInterfaceInstance *>::~QList(a7);
  _Unwind_Resume(v12);
}
