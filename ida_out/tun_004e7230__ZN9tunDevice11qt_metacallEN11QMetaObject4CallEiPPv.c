// EA 0x4e7230 _ZN9tunDevice11qt_metacallEN11QMetaObject4CallEiPPv
__int64 __fastcall tunDevice::qt_metacall(tunDevice *this, int a2, __int64 a3, _DWORD **a4)
{
  __int64 result; // rax
  void **v6; // r8
  int v7; // [rsp+Ch] [rbp-1Ch]

  result = QThread::qt_metacall(this);
  if ( (int)result >= 0 )
  {
    if ( !a2 )
    {
      if ( (int)result <= 2 )
      {
        v7 = result;
        if ( (_DWORD)result == 1 )
        {
          tunDevice::handleReadNotify(this);
          LODWORD(result) = 1;
        }
        else
        {
          if ( (_DWORD)result == 2 )
            tunDevice::handleWriteNotify(this);
          else
            QMetaObject::activate(this, (QObject *)&tunDevice::staticMetaObject, nullptr, 0, v6);
          LODWORD(result) = v7;
        }
      }
      return (unsigned int)(result - 3);
    }
    if ( a2 == 12 )
    {
      if ( (int)result <= 2 )
        **a4 = -1;
      return (unsigned int)(result - 3);
    }
  }
  return result;
}
