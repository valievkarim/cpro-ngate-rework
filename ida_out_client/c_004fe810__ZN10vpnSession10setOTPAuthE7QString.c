// EA 0x4fe810 _ZN10vpnSession10setOTPAuthE7QString
void __fastcall vpnSession::setOTPAuth(vpnSession *a1)
{
  QString::operator=((char *)a1 + 176);
  vpnSession::extraAuth(a1);
}
