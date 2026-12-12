// EA 0x4b5192 _ZN9tunDevice7execCmdE11QStringListP7QObject.cold
void __fastcall __noreturn tunDevice::execCmd(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        __int64 a8,
        QProcess *a9,
        __int64 a10,
        __int64 a11,
        char a12)
{
  struct _Unwind_Exception *v12; // rbp
  void *v13; // r13
  void *v14; // r14

  QString::~QString(v13);
  QString::~QString(v14);
  QString::~QString(&a12);
  QProcess::~QProcess(a9);
  _Unwind_Resume(v12);
}
