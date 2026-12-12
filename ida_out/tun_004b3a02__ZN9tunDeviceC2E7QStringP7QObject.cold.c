// EA 0x4b3a02 _ZN9tunDeviceC2E7QStringP7QObject.cold
void __fastcall __noreturn tunDevice::tunDevice(__int64 a1, __int64 a2)
{
  void *v2; // rbx
  __int64 v3; // rbp
  __int64 v4; // r12
  QHostAddress *v5; // r13
  QHostAddress *v6; // r14
  __int64 v7; // r15
  struct _Unwind_Exception *retaddr; // [rsp+0h] [rbp+0h]

  QHostAddress::~QHostAddress(v6);
  QHostAddress::~QHostAddress(v5);
  QByteArray::~QByteArray((void *)(v3 + 2176));
  QList<QByteArray>::~QList((void *)(v3 + 88));
  QList<QByteArray>::~QList((void *)(v3 + 80));
  QString::~QString(v2);
  QString::~QString((void *)(v3 + 64));
  QString::~QString((void *)(v3 + 56));
  QString::~QString((void *)(v3 + 48));
  QList<QString>::~QList(v7, a2);
  QList<routeTable::cRoute>::~QList(v4);
  QThread::~QThread((QThread *)v3);
  _Unwind_Resume(retaddr);
}
