// EA 0x4b5ca4 _ZN9tunDevice14configureDNSesE5QListI12QHostAddressEb7QStringS0_IS3_E.cold
void __fastcall __noreturn tunDevice::configureDNSes(__int64 a1, __int64 a2)
{
  __int64 v2; // rbp
  struct _Unwind_Exception *v3; // r12
  __int64 v4; // r13
  QDebug *v5; // r14

  QDebug::~QDebug(v5);
  QList<QString>::~QList(v4, a2);
  QList<QString>::~QList(v2, a2);
  _Unwind_Resume(v3);
}
