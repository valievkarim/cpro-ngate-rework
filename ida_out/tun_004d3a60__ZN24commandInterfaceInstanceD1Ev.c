// EA 0x4d3a60 _ZN24commandInterfaceInstanceD1Ev
// Alternative name is '_ZN24commandInterfaceInstanceD2Ev'
void __fastcall commandInterfaceInstance::~commandInterfaceInstance(commandInterfaceInstance *this)
{
  int v2; // edx
  __int64 v3; // rax
  volatile signed __int32 *v4; // rdi
  signed __int32 v5; // et0
  volatile signed __int32 *v6; // rdi
  int v7; // eax
  signed __int32 v8; // et0
  QLocalSocket *v9; // rdi
  void *v10; // r12
  volatile signed __int32 **v11; // rdi
  void (__fastcall *v12)(volatile signed __int32 **); // rax
  _DWORD *v13; // rdi
  volatile signed __int32 *v14; // rdi
  volatile signed __int32 *v15; // rdi
  __int64 v16; // [rsp+8h] [rbp-50h] BYREF
  volatile signed __int32 *v17; // [rsp+10h] [rbp-48h] BYREF
  _QWORD v18[8]; // [rsp+18h] [rbp-40h] BYREF

  v18[1] = 2;
  v18[2] = 0;
  *(_QWORD *)this = &off_CBCBB8;
  v18[4] = "default";
  v18[3] = 0;
  QMessageLogger::debug((QMessageLogger *)&v16);
  v3 = v16;
  if ( *(int *)(v16 + 40) > 1 )
    *(_DWORD *)(v16 + 72) |= 1u;
  *(_BYTE *)(v3 + 32) = 0;
  v18[0] = QString::fromAscii_helper((QString *)"  Ix%1 ", (const char *)7, v2);
  QString::arg(&v17, v18, this, 16, 16, 48);
  QDebug::putString((QDebug *)&v16, (const QChar *)((char *)v17 + *((_QWORD *)v17 + 2)), *((unsigned int *)v17 + 1));
  if ( *(_BYTE *)(v16 + 32) )
    QTextStream::operator<<(v16, 32);
  QDebug::operator<<(&v16, " Command interface connection destroying");
  v4 = v17;
  if ( !*v17 || *v17 != -1 && (v5 = _InterlockedSub(v17, 1u), v4 = v17, !v5) )
  {
    QArrayData::deallocate(v4, 2, 8);
    v6 = (volatile signed __int32 *)v18[0];
    v7 = *(_DWORD *)v18[0];
    if ( *(_DWORD *)v18[0] )
      goto LABEL_9;
LABEL_30:
    QArrayData::deallocate(v6, 2, 8);
    goto LABEL_11;
  }
  v6 = (volatile signed __int32 *)v18[0];
  v7 = *(_DWORD *)v18[0];
  if ( !*(_DWORD *)v18[0] )
    goto LABEL_30;
LABEL_9:
  if ( v7 != -1 )
  {
    v8 = _InterlockedSub(v6, 1u);
    v6 = (volatile signed __int32 *)v18[0];
    if ( !v8 )
      goto LABEL_30;
  }
LABEL_11:
  QDebug::~QDebug((QDebug *)&v16);
  v9 = *((QLocalSocket **)this + 2);
  if ( v9 )
  {
    if ( (unsigned int)QLocalSocket::state(v9) )
      QLocalSocket::disconnectFromServer(*((QLocalSocket **)this + 2));
    QObject::deleteLater(*((QObject **)this + 2));
    *((_QWORD *)this + 2) = 0;
  }
  v10 = *((void **)this + 10);
  if ( v10 )
  {
    v11 = *((volatile signed __int32 ***)this + 10);
    v12 = *(void (__fastcall **)(volatile signed __int32 **))(*(_QWORD *)v10 + 32LL);
    if ( v12 == tunDevice::~tunDevice )
    {
      tunDevice::~tunDevice(v11);
      operator delete(v10);
    }
    else
    {
      v12(v11);
    }
    *((_QWORD *)this + 10) = 0;
  }
  v13 = *((_DWORD **)this + 9);
  if ( !*v13 )
    goto LABEL_36;
  if ( *v13 != -1 && !_InterlockedSub(v13, 1u) )
  {
    v13 = *((_DWORD **)this + 9);
LABEL_36:
    QListData::dispose(v13);
  }
  v14 = *((volatile signed __int32 **)this + 8);
  if ( !*v14 )
  {
LABEL_34:
    QArrayData::deallocate(v14, 1, 8);
    goto LABEL_25;
  }
  if ( *v14 != -1 && !_InterlockedSub(v14, 1u) )
  {
    v14 = *((volatile signed __int32 **)this + 8);
    goto LABEL_34;
  }
LABEL_25:
  v15 = *((volatile signed __int32 **)this + 5);
  if ( *v15 )
  {
    if ( *v15 == -1 || _InterlockedSub(v15, 1u) )
    {
      QObject::~QObject(this);
      return;
    }
    v15 = *((volatile signed __int32 **)this + 5);
  }
  QArrayData::deallocate(v15, 1, 8);
  QObject::~QObject(this);
}
