// EA 0x4f6f40 _ZN26tunnelCommandInterfaceReal11qt_metacallEN11QMetaObject4CallEiPPv
__int64 __fastcall tunnelCommandInterfaceReal::qt_metacall(
        tunnelCommandInterfaceReal *this,
        __int64 a2,
        __int64 a3,
        __int64 a4)
{
  __int64 result; // rax
  __int64 v6; // rdx
  __int64 v7; // rcx
  void **v8; // r8
  int v9; // ebx
  int v10; // edx
  int v11; // [rsp+Ch] [rbp-1Ch]

  result = QObject::qt_metacall(this);
  if ( (int)result >= 0 )
  {
    if ( !(_DWORD)a2 )
    {
      v9 = result - 3;
      if ( (int)result <= 2 )
      {
        tunnelCommandInterface::qt_static_metacall(this);
        return (unsigned int)v9;
      }
      if ( v9 <= 8 )
      {
        v11 = result;
        switch ( (int)result )
        {
          case 4:
            tunnelCommandInterfaceReal::handleWrite(this, 0);
            LODWORD(result) = v11;
            break;
          case 5:
            tunnelCommandInterfaceReal::onCallbackObjectDestroyed(this, **(QObject ***)(a4 + 8));
            LODWORD(result) = v11;
            break;
          case 6:
            tunnelCommandInterfaceReal::handleConnectedSocket(this, a2, v6, v7, v8);
            LODWORD(result) = v11;
            break;
          case 7:
            tunnelCommandInterfaceReal::handleDisconnectedSocket(this);
            LODWORD(result) = v11;
            break;
          case 8:
            tunnelCommandInterfaceReal::handleSocketError(this, **(_DWORD **)(a4 + 8), *(_QWORD *)(a4 + 8), v7, v8);
            LODWORD(result) = v11;
            break;
          case 9:
            tunnelCommandInterfaceReal::handleRead(this);
            LODWORD(result) = v11;
            break;
          case 10:
            tunnelCommandInterfaceReal::handleWrite(this, **(_QWORD **)(a4 + 8));
            LODWORD(result) = v11;
            break;
          case 11:
            tunnelCommandInterfaceReal::open(this);
            LODWORD(result) = v11;
            break;
          default:
            QMetaObject::activate(this, (QObject *)&tunnelCommandInterfaceReal::staticMetaObject, nullptr, 0, v8);
            LODWORD(result) = v11;
            break;
        }
      }
      return (unsigned int)(result - 12);
    }
    if ( (_DWORD)a2 == 12 )
    {
      v10 = result - 3;
      if ( (int)result <= 2 )
      {
        **(_DWORD **)a4 = -1;
        return (unsigned int)v10;
      }
      if ( v10 <= 8 )
        **(_DWORD **)a4 = -1;
      return (unsigned int)(result - 12);
    }
  }
  return result;
}
