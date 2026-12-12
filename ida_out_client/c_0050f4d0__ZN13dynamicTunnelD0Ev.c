// EA 0x50f4d0 _ZN13dynamicTunnelD0Ev
void __fastcall dynamicTunnel::~dynamicTunnel(dynamicTunnel *this)
{
  dynamicTunnel::~dynamicTunnel(this);
  operator delete(this);
}
