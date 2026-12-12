// EA 0x4d8900 _ZN24commandInterfaceInstance18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void __fastcall commandInterfaceInstance::qt_static_metacall(
        commandInterfaceInstance *this,
        int a2,
        __int64 a3,
        __int64 a4)
{
  if ( !a2 )
  {
    switch ( a3 )
    {
      case 0LL:
        commandInterfaceInstance::handleTunReadReady(this);
        break;
      case 1LL:
        commandInterfaceInstance::handleRead(this);
        break;
      case 2LL:
        commandInterfaceInstance::handleWrite(this, **(_QWORD **)(a4 + 8));
        break;
      case 3LL:
        commandInterfaceInstance::handleDisconnect(this);
        break;
      case 4LL:
        commandInterfaceInstance::handleSocketError((__int64)this, **(_DWORD **)(a4 + 8));
        break;
      default:
        return;
    }
  }
}
