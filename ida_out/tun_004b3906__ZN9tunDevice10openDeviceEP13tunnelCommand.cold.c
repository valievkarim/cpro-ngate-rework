// EA 0x4b3906 _ZN9tunDevice10openDeviceEP13tunnelCommand.cold
void __fastcall __noreturn tunDevice::openDevice(
        tunDevice *this,
        tunnelCommand *a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        __int64 a8,
        __int64 a9,
        char a10)
{
  struct _Unwind_Exception *v10; // rbx
  __int64 v11; // r14
  QDebug *v12; // r15

  QDebug::~QDebug(v12);
  QList<QString>::~QList(v11, a2);
  QList<QString>::~QList(&a10, a2);
  _Unwind_Resume(v10);
}
