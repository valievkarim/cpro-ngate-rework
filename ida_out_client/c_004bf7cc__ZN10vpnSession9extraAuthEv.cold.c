// EA 0x4bf7cc _ZN10vpnSession9extraAuthEv.cold
void __fastcall __noreturn vpnSession::extraAuth(
        vpnSession *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        __int64 a8,
        __int64 a9,
        void *a10)
{
  struct _Unwind_Exception *v10; // rbx
  void *v11; // r12
  void *v12; // r13
  void *v13; // r14
  QNetworkRequest *v14; // r15

  QByteArray::~QByteArray(v11);
  QByteArray::~QByteArray(a10);
  QByteArray::~QByteArray(v13);
  QByteArray::~QByteArray(v12);
  QList<QNetworkCookie>::~QList(a9);
  QNetworkRequest::~QNetworkRequest(v14);
  _Unwind_Resume(v10);
}
