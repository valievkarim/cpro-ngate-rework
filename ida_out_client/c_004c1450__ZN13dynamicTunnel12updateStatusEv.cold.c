// EA 0x4c1450 _ZN13dynamicTunnel12updateStatusEv.cold
void __fastcall __noreturn dynamicTunnel::updateStatus(
        dynamicTunnel *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        __int64 a8,
        __int64 a9,
        __int64 a10,
        __int64 a11,
        QHostAddress *a12,
        __int64 a13,
        void *a14,
        void *a15,
        void *a16,
        __int64 a17,
        void *a18)
{
  struct _Unwind_Exception *v18; // rbx
  QJsonObject *v19; // r12
  QJsonArray *v20; // r13
  void *v21; // r14
  void *v22; // r15

  QString::~QString(v21);
  QJsonObject::~QJsonObject(v19);
  QJsonArray::~QJsonArray(v20);
  QString::~QString(v22);
  QString::~QString(a14);
  QString::~QString(a16);
  QHostAddress::~QHostAddress(a12);
  QString::~QString(a18);
  QString::~QString(a15);
  _Unwind_Resume(v18);
}
