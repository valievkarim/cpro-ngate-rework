// EA 0x4f0fb0 _ZN26tunnelCommandInterfaceReal17handleSocketErrorEN12QLocalSocket16LocalSocketErrorE
__int64 __fastcall tunnelCommandInterfaceReal::handleSocketError(
        QMetaObject *this,
        unsigned int a2,
        __int64 a3,
        __int64 a4,
        void **a5)
{
  __int64 v5; // rax
  __int64 v6; // rax
  _BYTE v8[8]; // [rsp+8h] [rbp-60h] BYREF
  __int64 v9; // [rsp+10h] [rbp-58h] BYREF
  _QWORD v10[10]; // [rsp+18h] [rbp-50h] BYREF

  if ( *((_DWORD *)this + 32) != a2 )
  {
    v10[1] = 2;
    v10[4] = "default";
    v10[2] = 0;
    v10[3] = 0;
    QMessageLogger::critical((QMessageLogger *)v10);
    v5 = v10[0];
    if ( *(int *)(v10[0] + 40LL) > 1 )
      *(_DWORD *)(v10[0] + 72LL) |= 1u;
    *(_BYTE *)(v5 + 32) = 0;
    v6 = *(_QWORD *)QDebug::operator<<(v10, "Error on command interface local socket (pipe) (");
    ++*(_DWORD *)(v6 + 24);
    v9 = v6;
    operator<<(v8, &v9, a2);
    QDebug::operator<<(v8, ")");
    QDebug::~QDebug((QDebug *)v8);
    QDebug::~QDebug((QDebug *)&v9);
    QDebug::~QDebug((QDebug *)v10);
    *((_DWORD *)this + 32) = a2;
    QLocalSocket::disconnectFromServer((QMetaObject *)((char *)this + 16));
  }
  QMetaObject::activate(this, (QObject *)&tunnelCommandInterface::staticMetaObject, (const QMetaObject *)1, 0, a5);
  QTimer::stop((QMetaObject *)((char *)this + 32));
  return QTimer::start((QMetaObject *)((char *)this + 32), 1000);
}
