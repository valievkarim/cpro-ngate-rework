// EA 0x4c344e _ZN6tunnelC2E17QSslConfigurationR12tunnelConfigP7QObject.cold
void __fastcall __noreturn tunnel::tunnel(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        QReadWriteLock *a7)
{
  struct _Unwind_Exception *v7; // rbx
  __int64 v8; // rbp
  void *v9; // r12
  void *v10; // r13
  QJsonObject *v11; // r14
  QSslConfiguration *v12; // r15

  QByteArray::~QByteArray(v10);
  QByteArray::~QByteArray(v9);
  QSslConfiguration::~QSslConfiguration(v12);
  QString::~QString((void *)(v8 + 96));
  QJsonObject::~QJsonObject(v11);
  QReadWriteLock::~QReadWriteLock(a7);
  QObject::~QObject((QObject *)v8);
  _Unwind_Resume(v7);
}
