// EA 0x4c20c4 _ZN13dynamicTunnel18printWsPeerRequestE15QNetworkRequestb.cold
void __fastcall __noreturn dynamicTunnel::printWsPeerRequest(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        __int64 a8,
        void *a9,
        __int64 a10,
        __int64 a11,
        void *a12,
        void *a13)
{
  struct _Unwind_Exception *v13; // rbx
  void *v14; // rbp
  QUrl *v15; // r12
  QDebug *v16; // r14
  void *v17; // r15
  void *retaddr; // [rsp+0h] [rbp+0h]

  QString::~QString(a9);
  QUrl::~QUrl(v15);
  QString::~QString(retaddr);
  QString::~QString(v17);
  QString::~QString(v14);
  QDebug::~QDebug(v16);
  QList<QByteArray>::~QList(a13);
  QString::~QString(a12);
  _Unwind_Resume(v13);
}
