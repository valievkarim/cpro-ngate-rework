// EA 0x4cfe90 _ZN24commandInterfaceAcceptor18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void __fastcall commandInterfaceAcceptor::qt_static_metacall(
        commandInterfaceAcceptor *a1,
        int a2,
        int a3,
        __int64 a4,
        void **a5)
{
  __int64 v5; // rax

  if ( a2 )
  {
    if ( a2 == 10 )
    {
      v5 = *(_QWORD *)(a4 + 8);
      if ( *(__int64 (__fastcall **)(commandInterfaceAcceptor *, __int64, __int64, __int64, void **))v5 == commandInterfaceAcceptor::stopped
        && !*(_QWORD *)(v5 + 8) )
      {
        **(_DWORD **)a4 = 0;
      }
    }
  }
  else if ( a3 == 2 )
  {
    commandInterfaceAcceptor::handleNewConnection(a1);
  }
  else if ( a3 > 2 )
  {
    if ( a3 == 3 )
      commandInterfaceAcceptor::instanceFinished(a1);
  }
  else if ( a3 )
  {
    if ( a3 == 1 )
      commandInterfaceAcceptor::stop(a1);
  }
  else
  {
    QMetaObject::activate(a1, (QObject *)&commandInterfaceAcceptor::staticMetaObject, nullptr, 0, a5);
  }
}
