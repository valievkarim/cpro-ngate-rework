// EA 0x4d0d90 _ZN24commandInterfaceAcceptor11qt_metacallEN11QMetaObject4CallEiPPv
__int64 __fastcall commandInterfaceAcceptor::qt_metacall(
        commandInterfaceAcceptor *this,
        int a2,
        __int64 a3,
        _DWORD **a4)
{
  __int64 result; // rax
  void **v6; // r8
  int v7; // [rsp+Ch] [rbp-1Ch]

  result = QObject::qt_metacall(this);
  if ( (int)result >= 0 )
  {
    if ( !a2 )
    {
      if ( (int)result <= 3 )
      {
        v7 = result;
        if ( (_DWORD)result == 2 )
        {
          commandInterfaceAcceptor::handleNewConnection(this);
          LODWORD(result) = 2;
        }
        else if ( (_DWORD)result == 3 )
        {
          commandInterfaceAcceptor::instanceFinished(this);
          LODWORD(result) = v7;
        }
        else
        {
          if ( (_DWORD)result == 1 )
            commandInterfaceAcceptor::stop(this);
          else
            QMetaObject::activate(this, (QObject *)&commandInterfaceAcceptor::staticMetaObject, nullptr, 0, v6);
          LODWORD(result) = v7;
        }
      }
      return (unsigned int)(result - 4);
    }
    if ( a2 == 12 )
    {
      if ( (int)result <= 3 )
        **a4 = -1;
      return (unsigned int)(result - 4);
    }
  }
  return result;
}
