// EA 0x4c0232 _ZN10vpnSession26onHttpTransactionSslErrorsEP13QNetworkReply5QListI9QSslErrorE.cold
void __fastcall __noreturn vpnSession::onHttpTransactionSslErrors(
        __int64 a1,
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
        __int64 a12,
        __int64 a13)
{
  struct _Unwind_Exception *v13; // rbx
  QVariant *v14; // rbp

  QVariant::~QVariant(v14);
  QList<QSslError>::~QList(a13);
  QList<QSslError>::~QList(a12);
  _Unwind_Resume(v13);
}
