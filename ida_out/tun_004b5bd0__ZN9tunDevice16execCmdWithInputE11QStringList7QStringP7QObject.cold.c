// EA 0x4b5bd0 _ZN9tunDevice16execCmdWithInputE11QStringList7QStringP7QObject.cold
void __fastcall __noreturn tunDevice::execCmdWithInput(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        void *a7,
        void *a8)
{
  struct _Unwind_Exception *v8; // rbx
  QDebug *v9; // rbp
  void *v10; // r12
  void *v11; // r14
  QProcess *v12; // r15

  QDebug::~QDebug(v9);
  QString::~QString(a7);
  QString::~QString(a8);
  QString::~QString(v11);
  QString::~QString(v10);
  QProcess::~QProcess(v12);
  _Unwind_Resume(v8);
}
