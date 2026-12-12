// EA 0x4b354e _ZN9tunDevice15initEnvironmentEP7QObject.cold
void __fastcall __noreturn tunDevice::initEnvironment(
        tunDevice *this,
        QObject *a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        QRegularExpressionMatch *a7,
        __int64 a8)
{
  void *v8; // rbx
  void *v9; // rbp
  void *v10; // r12
  void *v11; // r13
  struct _Unwind_Exception *v12; // r14
  char v13; // r15

  QString::~QString(v9);
  if ( v13 )
  {
    QString::~QString(v11);
    QString::~QString(v10);
  }
  QRegularExpressionMatch::~QRegularExpressionMatch(a7);
  QString::~QString(v8);
  QList<QString>::~QList(a8, a2);
  _Unwind_Resume(v12);
}
