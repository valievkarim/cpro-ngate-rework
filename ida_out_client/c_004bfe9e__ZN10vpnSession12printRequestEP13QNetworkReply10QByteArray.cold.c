// EA 0x4bfe9e _ZN10vpnSession12printRequestEP13QNetworkReply10QByteArray.cold
void __fastcall __noreturn vpnSession::printRequest(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        void *a7,
        __int64 a8,
        __int64 a9,
        __int64 a10,
        __int64 a11,
        void *a12,
        void *a13,
        QNetworkRequest *a14,
        void *a15,
        __int64 a16,
        __int64 a17,
        void *a18,
        void *a19,
        __int64 a20,
        void *a21)
{
  struct _Unwind_Exception *v21; // rbx
  void *v22; // r13
  QDebug *retaddr; // [rsp+0h] [rbp+0h]

  QString::~QString(a7);
  QString::~QString(v22);
  QDebug::~QDebug(retaddr);
  QList<char>::~QList(a10);
  QList<QByteArray>::~QList(a13);
  QByteArray::~QByteArray(a18);
  QList<QByteArray>::~QList(a15);
  QList<QByteArray>::~QList(a12);
  QList<QByteArray>::~QList(a21);
  QNetworkRequest::~QNetworkRequest(a14);
  QString::~QString(a19);
  _Unwind_Resume(v21);
}
