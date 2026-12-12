// EA 0x4c1874 _ZN10vpnSession16setPeerCertChainE5QListI15QSslCertificateE.cold
void __fastcall __noreturn vpnSession::setPeerCertChain(
        __int64 a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        void *a8,
        __int64 a9,
        QSslCertificate *a10)
{
  struct _Unwind_Exception *v10; // rbp
  void *v11; // r13

  operator delete(v11);
  QString::~QString(a8);
  QSslCertificate::~QSslCertificate(a10);
  _Unwind_Resume(v10);
}
