// EA 0x4f6370 _ZN26tunnelCommandInterfaceRealD0Ev
void __fastcall tunnelCommandInterfaceReal::~tunnelCommandInterfaceReal(tunnelCommandInterfaceReal *this)
{
  tunnelCommandInterfaceReal::~tunnelCommandInterfaceReal(this);
  operator delete(this);
}
