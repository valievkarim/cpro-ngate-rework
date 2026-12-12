// EA 0x4d3d10 _ZN24commandInterfaceInstanceD0Ev
void __fastcall commandInterfaceInstance::~commandInterfaceInstance(commandInterfaceInstance *this)
{
  commandInterfaceInstance::~commandInterfaceInstance(this);
  operator delete(this);
}
