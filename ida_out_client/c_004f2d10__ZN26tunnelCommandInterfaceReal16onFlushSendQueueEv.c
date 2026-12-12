// EA 0x4f2d10 _ZN26tunnelCommandInterfaceReal16onFlushSendQueueEv
void __fastcall tunnelCommandInterfaceReal::onFlushSendQueue(tunnelCommandInterfaceReal *this)
{
  tunnelCommandInterfaceReal::handleWrite(this, 0);
}
