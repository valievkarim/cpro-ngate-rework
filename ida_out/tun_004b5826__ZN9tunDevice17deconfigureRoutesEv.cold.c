// EA 0x4b5826 _ZN9tunDevice17deconfigureRoutesEv.cold
void __fastcall __noreturn tunDevice::deconfigureRoutes(
        tunDevice *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        QHostAddress *a8,
        QDebug *a9,
        __int64 a10,
        __int64 a11,
        __int64 a12,
        __int64 a13,
        void *a14,
        __int64 a15,
        __int64 a16,
        __int64 a17,
        __int64 a18,
        __int64 a19,
        __int64 a20,
        __int64 a21,
        __int64 a22,
        __int64 a23)
{
  struct _Unwind_Exception *v23; // rbx
  __int64 v24; // rbp
  void *v25; // r12

  QDebug::~QDebug(a9);
  QString::~QString(v25);
  QString::~QString(a14);
  QHostAddress::~QHostAddress(a8);
  QList<QString>::~QList(v24, a2);
  QList<QString>::~QList(a23, a2);
  _Unwind_Resume(v23);
}
