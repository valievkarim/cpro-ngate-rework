// EA 0x4e5e20 _ZN26tunnelCommandInterfaceReal8isLinkUpEv
bool __fastcall tunnelCommandInterfaceReal::isLinkUp(tunnelCommandInterfaceReal *this)
{
  return (unsigned int)QLocalSocket::state((tunnelCommandInterfaceReal *)((char *)this + 16)) == 3;
}
