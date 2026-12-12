// EA 0x4f9de0 _ZN10vpnSession24addCertToIgnoreCrlErrorsE10QByteArray
void __fastcall vpnSession::addCertToIgnoreCrlErrors(vpnSession *a1)
{
  QList<QByteArray>::append((char *)a1 + 208);
  vpnSession::login(a1);
}
