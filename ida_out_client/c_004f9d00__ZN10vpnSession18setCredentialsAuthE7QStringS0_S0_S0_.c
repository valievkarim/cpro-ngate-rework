// EA 0x4f9d00 _ZN10vpnSession18setCredentialsAuthE7QStringS0_S0_S0_
void __fastcall vpnSession::setCredentialsAuth(vpnSession *a1)
{
  QString::operator=((char *)a1 + 120);
  QString::operator=((char *)a1 + 128);
  QString::operator=((char *)a1 + 136);
  QString::operator=((char *)a1 + 144);
  vpnSession::login(a1);
}
