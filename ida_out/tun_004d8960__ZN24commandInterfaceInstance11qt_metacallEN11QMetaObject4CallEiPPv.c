// EA 0x4d8960 _ZN24commandInterfaceInstance11qt_metacallEN11QMetaObject4CallEiPPv
__int64 __fastcall commandInterfaceInstance::qt_metacall(
        commandInterfaceInstance *this,
        int a2,
        __int64 a3,
        _DWORD **a4)
{
  __int64 result; // rax
  int v6; // [rsp+Ch] [rbp-1Ch]

  result = QObject::qt_metacall(this);
  if ( (int)result >= 0 )
  {
    if ( !a2 )
    {
      if ( (int)result <= 4 )
      {
        v6 = result;
        if ( (_DWORD)result == 3 )
        {
          commandInterfaceInstance::handleDisconnect(this);
          LODWORD(result) = 3;
        }
        else if ( (_DWORD)result == 4 )
        {
          commandInterfaceInstance::handleSocketError((__int64)this, *a4[1]);
          LODWORD(result) = v6;
        }
        else if ( (_DWORD)result == 1 )
        {
          commandInterfaceInstance::handleRead(this);
          LODWORD(result) = v6;
        }
        else
        {
          if ( (_DWORD)result == 2 )
            commandInterfaceInstance::handleWrite(this, *(_QWORD *)a4[1]);
          else
            commandInterfaceInstance::handleTunReadReady(this);
          LODWORD(result) = v6;
        }
      }
      return (unsigned int)(result - 5);
    }
    if ( a2 == 12 )
    {
      if ( (int)result <= 4 )
        **a4 = -1;
      return (unsigned int)(result - 5);
    }
  }
  return result;
}
