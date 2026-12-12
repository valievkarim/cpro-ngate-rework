// EA 0x4cd860 _ZN24commandInterfaceAcceptor16instanceFinishedEv
void __fastcall commandInterfaceAcceptor::instanceFinished(commandInterfaceAcceptor *this)
{
  void **v2; // r8
  int v3; // r13d
  int v4; // r12d
  commandInterfaceAcceptor *v5; // rdi
  int v6; // eax
  signed __int32 v7; // et0
  void *ptr; // [rsp+0h] [rbp-28h] BYREF
  commandInterfaceAcceptor *v9; // [rsp+8h] [rbp-20h] BYREF

  if ( *((_BYTE *)this + 32) )
  {
    v9 = (commandInterfaceAcceptor *)&QArrayData::shared_null;
    ptr = &QListData::shared_null;
    qt_qFindChildren_helper(this, &v9, &commandInterfaceInstance::staticMetaObject, &ptr, 1);
    v3 = *((_DWORD *)ptr + 3);
    v4 = *((_DWORD *)ptr + 2);
    if ( *(_DWORD *)ptr && (*(_DWORD *)ptr == -1 || _InterlockedSub((volatile signed __int32 *)ptr, 1u)) )
    {
      v5 = v9;
      v6 = *(_DWORD *)v9;
      if ( *(_DWORD *)v9 )
      {
LABEL_6:
        if ( v6 == -1 )
          goto LABEL_8;
        v7 = _InterlockedSub((volatile signed __int32 *)v5, 1u);
        v5 = v9;
        if ( v7 )
          goto LABEL_8;
      }
    }
    else
    {
      QListData::dispose(ptr);
      v5 = v9;
      v6 = *(_DWORD *)v9;
      if ( *(_DWORD *)v9 )
        goto LABEL_6;
    }
    QArrayData::deallocate(v5, 2, 8);
LABEL_8:
    if ( v3 == v4 )
      QMetaObject::activate(this, (QObject *)&commandInterfaceAcceptor::staticMetaObject, nullptr, 0, v2);
  }
}
