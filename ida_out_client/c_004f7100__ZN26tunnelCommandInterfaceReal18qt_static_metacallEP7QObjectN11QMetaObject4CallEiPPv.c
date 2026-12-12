// EA 0x4f7100 _ZN26tunnelCommandInterfaceReal18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void __fastcall tunnelCommandInterfaceReal::qt_static_metacall(
        QMetaObject *a1,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        void **a5)
{
  __int64 v5; // rax

  if ( (_DWORD)a2 )
  {
    if ( (_DWORD)a2 == 10 )
    {
      v5 = *(_QWORD *)(a4 + 8);
      if ( *(__int64 (__fastcall **)(tunnelCommandInterfaceReal *, __int64, __int64, __int64, void **))v5 == tunnelCommandInterfaceReal::flushSendQueue
        && !*(_QWORD *)(v5 + 8) )
      {
        **(_DWORD **)a4 = 0;
      }
    }
  }
  else
  {
    switch ( a3 )
    {
      case 0LL:
        QMetaObject::activate(a1, (QObject *)&tunnelCommandInterfaceReal::staticMetaObject, nullptr, 0, a5);
        break;
      case 1LL:
        tunnelCommandInterfaceReal::handleWrite(a1, 0);
        break;
      case 2LL:
        tunnelCommandInterfaceReal::onCallbackObjectDestroyed(a1, **(QObject ***)(a4 + 8));
        break;
      case 3LL:
        tunnelCommandInterfaceReal::handleConnectedSocket(a1, a2, (unsigned int)a3, a4, a5);
        break;
      case 4LL:
        tunnelCommandInterfaceReal::handleDisconnectedSocket(a1);
        break;
      case 5LL:
        tunnelCommandInterfaceReal::handleSocketError(a1, **(_DWORD **)(a4 + 8), (unsigned int)a3, a4, a5);
        break;
      case 6LL:
        tunnelCommandInterfaceReal::handleRead(a1);
        break;
      case 7LL:
        tunnelCommandInterfaceReal::handleWrite(a1, **(_QWORD **)(a4 + 8));
        break;
      case 8LL:
        tunnelCommandInterfaceReal::open(a1);
        break;
      default:
        return;
    }
  }
}
