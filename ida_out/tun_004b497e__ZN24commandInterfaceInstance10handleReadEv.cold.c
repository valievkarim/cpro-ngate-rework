// EA 0x4b497e _ZN24commandInterfaceInstance10handleReadEv.cold
void __fastcall __noreturn commandInterfaceInstance::handleRead(
        commandInterfaceInstance *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        void *a8)
{
  struct _Unwind_Exception *v8; // rbx
  QDataStream *v9; // r12
  QVariant *v10; // r13
  void *v11; // r14

  QString::~QString(v11);
  QVariant::~QVariant(v10);
  QDataStream::~QDataStream(v9);
  QByteArray::~QByteArray(a8);
  _Unwind_Resume(v8);
}
