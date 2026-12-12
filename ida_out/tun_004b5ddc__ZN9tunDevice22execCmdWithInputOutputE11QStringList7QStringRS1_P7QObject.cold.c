// EA 0x4b5ddc _ZN9tunDevice22execCmdWithInputOutputE11QStringList7QStringRS1_P7QObject.cold
void __fastcall __noreturn tunDevice::execCmdWithInputOutput(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        __int64 a8,
        QProcessEnvironment *a9)
{
  struct _Unwind_Exception *v9; // rbx
  QDebug *v10; // rbp
  void *v11; // r12
  void *v12; // r14
  QProcess *v13; // r15

  QDebug::~QDebug(v10);
  QString::~QString(v12);
  QString::~QString(v11);
  QProcessEnvironment::~QProcessEnvironment(a9);
  QProcess::~QProcess(v13);
  _Unwind_Resume(v9);
}
