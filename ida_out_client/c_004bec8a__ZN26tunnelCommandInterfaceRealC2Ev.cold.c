// EA 0x4bec8a _ZN26tunnelCommandInterfaceRealC2Ev.cold
void __fastcall __noreturn tunnelCommandInterfaceReal::tunnelCommandInterfaceReal(tunnelCommandInterfaceReal *this)
{
  struct _Unwind_Exception *v1; // rbx
  __int64 v2; // rbp
  QDebug *v3; // r13
  QLocalSocket *v4; // r14
  QTimer *v5; // r15
  volatile signed __int32 *v6; // rdi
  __int64 v7; // r13
  volatile signed __int32 *v8; // rdi
  QObject *v9; // rdi

  QDebug::~QDebug(v3);
  v6 = *(volatile signed __int32 **)(*(_QWORD *)(v2 - 136) + 192LL);
  if ( *v6 )
  {
    if ( *v6 == -1 || _InterlockedSub(v6, 1u) )
    {
LABEL_6:
      QMutex::~QMutex((QMutex *)(*(_QWORD *)(v2 - 136) + 176LL));
      QLocalSocket::~QLocalSocket(*(QLocalSocket **)(v2 - 152));
      QLocalServer::~QLocalServer(*(QLocalServer **)(v2 - 144));
      v7 = *(_QWORD *)(v2 - 136);
      QByteArray::~QByteArray((void *)(v7 + 120));
      v8 = *(volatile signed __int32 **)(v7 + 88);
      if ( *v8 )
      {
        if ( *v8 == -1 || _InterlockedSub(v8, 1u) )
        {
LABEL_11:
          QByteArray::~QByteArray(*(void **)(v2 - 160));
          QTimer::~QTimer(v5);
          QLocalSocket::~QLocalSocket(v4);
          v9 = *(QObject **)(v2 - 136);
          *(_QWORD *)v9 = &off_DD60A8;
          QObject::~QObject(v9);
          _Unwind_Resume(v1);
        }
        v8 = *(volatile signed __int32 **)(*(_QWORD *)(v2 - 136) + 88LL);
      }
      QListData::dispose((void *)v8);
      goto LABEL_11;
    }
    v6 = *(volatile signed __int32 **)(*(_QWORD *)(v2 - 136) + 192LL);
  }
  QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy((QMapDataBase *)v6);
  goto LABEL_6;
}
