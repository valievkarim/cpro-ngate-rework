// EA 0x4d36c0 _ZN9tunDeviceD1Ev
// Alternative name is '_ZN9tunDeviceD2Ev'
void __fastcall tunDevice::~tunDevice(volatile signed __int32 **this)
{
  __int64 v1; // rsi
  __int64 v3; // rdx
  __int64 v4; // rcx
  const char *v5; // r8
  volatile signed __int32 *v6; // rdi
  volatile signed __int32 *v7; // rdi
  int v8; // eax
  volatile signed __int32 *v9; // rdi
  volatile signed __int32 *v10; // rdi
  volatile signed __int32 *v11; // rdi
  volatile signed __int32 v12; // eax
  volatile signed __int32 *v13; // rdi
  volatile signed __int32 v14; // eax
  volatile signed __int32 *v15; // rdi
  volatile signed __int32 v16; // eax
  __int64 v17; // r13
  __int64 v18; // rbx
  __int64 v19; // r14
  _QWORD *v20; // r12
  volatile signed __int32 *v21; // rdi

  v1 = 0;
  *this = (volatile signed __int32 *)&off_CBCA98;
  tunDevice::deconfigure((tunDevice *)this, 0);
  tunDevice::closeDevice((QObject **)this, 0, v3, v4, v5);
  QList<QString>::~QList(this + 283, 0);
  v6 = *(this + 282);
  if ( !*v6 )
    goto LABEL_27;
  if ( *v6 != -1 && !_InterlockedSub(v6, 1u) )
  {
    v6 = *(this + 282);
LABEL_27:
    v1 = 2;
    QArrayData::deallocate(v6, 2, 8);
  }
  QList<QHostAddress>::~QList(this + 281);
  QList<tunRoute>::~QList(this + 279);
  v7 = *(this + 278);
  v8 = *((_DWORD *)v7 + 4);
  if ( !v8 )
  {
LABEL_29:
    v1 = (__int64)QHash<QHostAddress,QHashDummyValue>::deleteNode2;
    QHashData::free_helper((void *)v7);
    goto LABEL_7;
  }
  if ( v8 != -1 && !_InterlockedSub(v7 + 4, 1u) )
  {
    v7 = *(this + 278);
    goto LABEL_29;
  }
LABEL_7:
  QHostAddress::~QHostAddress((QHostAddress *)(this + 276));
  QHostAddress::~QHostAddress((QHostAddress *)(this + 275));
  QHostAddress::~QHostAddress((QHostAddress *)(this + 274));
  v9 = *(this + 272);
  if ( !*v9 )
  {
LABEL_36:
    v1 = 1;
    QArrayData::deallocate(v9, 1, 8);
    goto LABEL_10;
  }
  if ( *v9 != -1 && !_InterlockedSub(v9, 1u) )
  {
    v9 = *(this + 272);
    goto LABEL_36;
  }
LABEL_10:
  QList<QByteArray>::~QList(this + 11);
  QList<QByteArray>::~QList(this + 10);
  v10 = *(this + 9);
  if ( !*v10 )
    goto LABEL_31;
  if ( *v10 != -1 && !_InterlockedSub(v10, 1u) )
  {
    v10 = *(this + 9);
LABEL_31:
    v1 = 2;
    QArrayData::deallocate(v10, 2, 8);
    v11 = *(this + 8);
    v12 = *v11;
    if ( !*v11 )
      goto LABEL_32;
    goto LABEL_14;
  }
  v11 = *(this + 8);
  v12 = *v11;
  if ( !*v11 )
    goto LABEL_32;
LABEL_14:
  if ( v12 == -1 || _InterlockedSub(v11, 1u) )
  {
    v13 = *(this + 7);
    v14 = *v13;
    if ( !*v13 )
      goto LABEL_33;
    goto LABEL_17;
  }
  v11 = *(this + 8);
LABEL_32:
  v1 = 2;
  QArrayData::deallocate(v11, 2, 8);
  v13 = *(this + 7);
  v14 = *v13;
  if ( !*v13 )
    goto LABEL_33;
LABEL_17:
  if ( v14 != -1 && !_InterlockedSub(v13, 1u) )
  {
    v13 = *(this + 7);
LABEL_33:
    v1 = 2;
    QArrayData::deallocate(v13, 2, 8);
    v15 = *(this + 6);
    v16 = *v15;
    if ( *v15 )
      goto LABEL_20;
LABEL_34:
    v1 = 2;
    QArrayData::deallocate(v15, 2, 8);
    goto LABEL_22;
  }
  v15 = *(this + 6);
  v16 = *v15;
  if ( !*v15 )
    goto LABEL_34;
LABEL_20:
  if ( v16 != -1 && !_InterlockedSub(v15, 1u) )
  {
    v15 = *(this + 6);
    goto LABEL_34;
  }
LABEL_22:
  QList<QString>::~QList(this + 5, v1);
  v17 = (__int64)*(this + 2);
  if ( *(_DWORD *)v17 )
  {
    if ( *(_DWORD *)v17 == -1 || _InterlockedSub((volatile signed __int32 *)v17, 1u) )
    {
      QThread::~QThread((QThread *)this);
      return;
    }
    v17 = (__int64)*(this + 2);
  }
  v18 = v17 + 16 + 8LL * *(int *)(v17 + 12);
  v19 = v17 + 16 + 8LL * *(int *)(v17 + 8);
  while ( v19 != v18 )
  {
    v20 = *(_QWORD **)(v18 - 8);
    v18 -= 8;
    if ( v20 )
    {
      v21 = (volatile signed __int32 *)v20[3];
      if ( *v21 )
      {
        if ( *v21 != -1 && !_InterlockedSub(v21, 1u) )
          QArrayData::deallocate(v20[3], 2, 8);
      }
      else
      {
        QArrayData::deallocate(v21, 2, 8);
      }
      QHostAddress::~QHostAddress((QHostAddress *)(v20 + 2));
      QHostAddress::~QHostAddress((QHostAddress *)(v20 + 1));
      QHostAddress::~QHostAddress((QHostAddress *)v20);
      operator delete(v20);
    }
  }
  QListData::dispose((void *)v17);
  QThread::~QThread((QThread *)this);
}
