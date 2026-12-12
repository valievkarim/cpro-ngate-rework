// EA 0x4b524e _ZN9tunDevice11configureIpER5tunIPttb.cold
void __fastcall __noreturn tunDevice::configureIp(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        QHostAddress *a7,
        __int64 a8,
        __int64 a9,
        QHostAddress *a10,
        __int64 a11,
        __int64 a12,
        __int64 a13,
        __int64 a14,
        __int64 a15,
        __int64 a16,
        __int64 a17,
        void *a18,
        __int64 a19,
        __int64 a20,
        __int64 a21,
        __int64 a22,
        __int64 a23,
        __int64 a24,
        __int64 a25,
        __int64 a26,
        __int64 a27,
        __int64 a28,
        char a29)
{
  struct _Unwind_Exception *v29; // rbx
  QDebug *v30; // r13

  QDebug::~QDebug(v30);
  QString::~QString(a18);
  QHostAddress::~QHostAddress(a7);
  QHostAddress::~QHostAddress(a10);
  QList<QString>::~QList(&a29, a2);
  _Unwind_Resume(v29);
}
