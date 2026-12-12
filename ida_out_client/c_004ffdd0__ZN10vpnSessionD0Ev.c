// EA 0x4ffdd0 _ZN10vpnSessionD0Ev
void __fastcall vpnSession::~vpnSession(QTimer **this, int a2)
{
  vpnSession::~vpnSession(this, a2);
  operator delete(this);
}
