// EA 0x4c26b4 _ZN13dynamicTunnel13onWsSslErrorsERK5QListI9QSslErrorE.cold
void __fastcall __noreturn dynamicTunnel::onWsSslErrors(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7)
{
  struct _Unwind_Exception *v7; // rbp
  QDebug *v8; // r12
  void *v9; // r13
  void *v10; // r14
  void *v11; // r15

  QString::~QString(v9);
  QString::~QString(v11);
  QString::~QString(v10);
  QDebug::~QDebug(v8);
  QList<QSslError>::~QList(a7);
  _Unwind_Resume(v7);
}
