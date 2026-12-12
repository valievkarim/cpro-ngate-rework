// EA 0x4b3220 _ZN24commandInterfaceInstance17handleSocketErrorEN12QLocalSocket16LocalSocketErrorE.cold
void __fastcall __noreturn commandInterfaceInstance::handleSocketError(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        void *a7)
{
  QDebug *v7; // rbp
  struct _Unwind_Exception *v8; // r12
  QDebug *v9; // r13
  QDebug *v10; // r14
  void *v11; // r15

  QDebug::~QDebug(v9);
  QDebug::~QDebug(v10);
  QString::~QString(v11);
  QString::~QString(a7);
  QDebug::~QDebug(v7);
  _Unwind_Resume(v8);
}
