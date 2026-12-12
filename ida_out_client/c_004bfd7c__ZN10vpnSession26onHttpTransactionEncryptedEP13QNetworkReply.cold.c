// EA 0x4bfd7c _ZN10vpnSession26onHttpTransactionEncryptedEP13QNetworkReply.cold
void __fastcall __noreturn vpnSession::onHttpTransactionEncrypted(vpnSession *this, QNetworkReply *a2)
{
  __int64 v2; // rbx
  struct _Unwind_Exception *v3; // rbp

  QReadWriteLock::unlock((QReadWriteLock *)(v2 & 0xFFFFFFFFFFFFFFFELL));
  _Unwind_Resume(v3);
}
