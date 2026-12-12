// EA 0x4e7170 _ZN9tunDevice18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void __fastcall tunDevice::qt_static_metacall(tunDevice *a1, int a2, const QMetaObject *a3, __int64 a4, void **a5)
{
  __int64 v5; // rax

  if ( a2 )
  {
    if ( a2 == 10 )
    {
      v5 = *(_QWORD *)(a4 + 8);
      if ( *(__int64 (__fastcall **)(tunDevice *, __int64, __int64, __int64, void **))v5 == tunDevice::packetReadyForReading
        && !*(_QWORD *)(v5 + 8) )
      {
        **(_DWORD **)a4 = 0;
      }
    }
  }
  else
  {
    switch ( (_DWORD)a3 )
    {
      case 1:
        tunDevice::handleReadNotify(a1);
        break;
      case 2:
        tunDevice::handleWriteNotify(a1);
        break;
      case 0:
        QMetaObject::activate(a1, (QObject *)&tunDevice::staticMetaObject, a3, 0, a5);
        break;
    }
  }
}
