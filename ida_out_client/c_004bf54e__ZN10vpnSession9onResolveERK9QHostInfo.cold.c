// EA 0x4bf54e _ZN10vpnSession9onResolveERK9QHostInfo.cold
void __fastcall __noreturn vpnSession::onResolve(vpnSession *this, const QHostInfo *a2)
{
  void *v2; // rbx
  __int64 v3; // rbp
  struct _Unwind_Exception *v4; // r12
  QDebug *v5; // r14
  void *v6; // r15

  QString::~QString(v2);
  QString::~QString(v6);
  QString::~QString(*(void **)(v3 - 144));
  QDebug::~QDebug(v5);
  QList<QHostAddress>::~QList(*(_QWORD *)(v3 - 136), a2);
  _Unwind_Resume(v4);
}
