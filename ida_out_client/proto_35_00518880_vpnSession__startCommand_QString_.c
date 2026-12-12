// EA 0x518880 vpnSession::startCommand(QString)
__int64 __fastcall vpnSession::startCommand(QMetaObject *a1, __int64 a2, __int64 a3, __int64 a4, void **a5)
{
  _QWORD v6[3]; // [rsp+0h] [rbp-18h] BYREF

  v6[1] = a2;
  v6[0] = 0;
  return QMetaObject::activate(a1, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)0xB, (int)v6, a5);
}
