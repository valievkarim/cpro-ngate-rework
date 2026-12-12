// EA 0x4b31aa _ZN24commandInterfaceInstanceC2EP12QLocalSocketP7QObject.cold
void __fastcall __noreturn commandInterfaceInstance::commandInterfaceInstance(
        commandInterfaceInstance *this,
        QLocalSocket *a2,
        QObject *a3)
{
  struct _Unwind_Exception *v3; // rbx
  __int64 v4; // rbp
  QDebug *v5; // r12
  void *v6; // r13
  void *v7; // r14
  QDebug *v8; // rdi
  struct _Unwind_Exception *v9; // r12
  volatile signed __int32 *v10; // rdi
  __int64 v11; // rbx

  QString::~QString(v7);
  QString::~QString(v6);
  v8 = v5;
  v9 = v3;
  QDebug::~QDebug(v8);
  v10 = *(volatile signed __int32 **)(*(_QWORD *)(v4 - 200) + 72LL);
  if ( *v10 )
  {
    if ( *v10 == -1 || _InterlockedSub(v10, 1u) )
    {
LABEL_3:
      QByteArray::~QByteArray(*(void **)(v4 - 208));
      v11 = *(_QWORD *)(v4 - 200);
      QByteArray::~QByteArray((void *)(v11 + 40));
      QObject::~QObject((QObject *)v11);
      _Unwind_Resume(v9);
    }
    v10 = *(volatile signed __int32 **)(*(_QWORD *)(v4 - 200) + 72LL);
  }
  QListData::dispose((void *)v10);
  goto LABEL_3;
}
