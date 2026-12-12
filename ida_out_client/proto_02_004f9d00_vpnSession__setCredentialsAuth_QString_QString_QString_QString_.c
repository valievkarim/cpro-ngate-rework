// EA 0x4f9d00 vpnSession::setCredentialsAuth(QString,QString,QString,QString)
void __fastcall vpnSession::setCredentialsAuth(vpnSession *a1)
{
  QString::operator=((char *)a1 + 120);
  QString::operator=((char *)a1 + 128);
  QString::operator=((char *)a1 + 136);
  QString::operator=((char *)a1 + 144);
  vpnSession::login(a1);
}
