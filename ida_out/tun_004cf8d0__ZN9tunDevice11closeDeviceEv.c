// EA 0x4cf8d0 _ZN9tunDevice11closeDeviceEv
__int64 __fastcall tunDevice::closeDevice(QObject **this, __int64 a2, __int64 a3, __int64 a4, const char *a5)
{
  unsigned int v5; // r15d
  const char *v8; // r8
  __int64 v9; // rdi
  __int64 v10; // rdi
  int v11; // edi
  __int64 v12; // rax
  __int64 v13; // rax
  __int64 v14; // rax
  __int64 v15; // rax
  __int64 v16; // rbp
  unsigned int v17; // r13d
  unsigned int v18; // eax
  char *v19; // rcx
  unsigned int v20; // r12d
  QHashData **v21; // r13
  QHashData *v22; // rsi
  char v23; // al
  QHashData *v24; // r8
  QHashData *v25; // rdi
  int v26; // eax
  QHashData *v27; // r12
  char v28; // bp
  char v29; // al
  volatile signed __int32 *v30; // rdi
  int v31; // esi
  int v32; // eax
  char *v33; // [rsp+0h] [rbp-78h]
  QHashData *v34; // [rsp+0h] [rbp-78h]
  __int64 v35; // [rsp+18h] [rbp-60h] BYREF
  _QWORD v36[11]; // [rsp+20h] [rbp-58h] BYREF

  v5 = *((unsigned __int8 *)this + 2184);
  if ( (_BYTE)v5 )
  {
    QObject::disconnect(
      *(this + 14),
      (const QObject *)"2activated(int)",
      (const char *)this,
      (const QObject *)"1handleReadNotify()",
      a5);
    QObject::disconnect(
      *(this + 15),
      (const QObject *)"2activated(int)",
      (const char *)this,
      (const QObject *)"1handleWriteNotify()",
      v8);
    v9 = (__int64)*(this + 14);
    if ( v9 )
      (*(void (__fastcall **)(__int64))(*(_QWORD *)v9 + 32LL))(v9);
    v10 = (__int64)*(this + 15);
    if ( v10 )
      (*(void (__fastcall **)(__int64))(*(_QWORD *)v10 + 32LL))(v10);
    v11 = *((_DWORD *)this + 24);
    *((_OWORD *)this + 7) = 0;
    if ( v11 != -1 )
    {
      close(v11);
      *((_DWORD *)this + 24) = -1;
    }
    v36[0] = 2;
    v36[3] = "default";
    v36[1] = 0;
    v36[2] = 0;
    QMessageLogger::warning((QMessageLogger *)&v35);
    v12 = v35;
    if ( *(int *)(v35 + 40) > 1 )
      *(_DWORD *)(v35 + 72) |= 1u;
    *(_BYTE *)(v12 + 32) = 0;
    v13 = QDebug::operator<<(&v35, "Tun device [");
    v14 = QDebug::operator<<(v13, *(this + 8));
    QDebug::operator<<(v14, "] closed");
    QDebug::~QDebug((QDebug *)&v35);
    if ( !*((_DWORD *)tunDevice::mOpenedDevicesSet + 5) )
      goto LABEL_12;
    v16 = (__int64)tunDevice::mOpenedDevicesSet;
    if ( *((_DWORD *)tunDevice::mOpenedDevicesSet + 4) > 1u )
    {
      v16 = QHashData::detach_helper(
              tunDevice::mOpenedDevicesSet,
              QHash<QString,QHashDummyValue>::duplicateNode,
              QHash<QString,QHashDummyValue>::deleteNode2,
              24,
              8);
      v32 = *((_DWORD *)tunDevice::mOpenedDevicesSet + 4);
      if ( !v32 || v32 != -1 && !_InterlockedSub((volatile signed __int32 *)tunDevice::mOpenedDevicesSet + 4, 1u) )
        QHashData::free_helper(tunDevice::mOpenedDevicesSet);
      tunDevice::mOpenedDevicesSet = (QHashData *)v16;
    }
    v17 = *(_DWORD *)(v16 + 32);
    if ( !v17
      || (v18 = qHash((const QString *)(this + 8), *(_DWORD *)(v16 + 36)),
          v19 = (char *)(this + 8),
          v20 = v18,
          v21 = (QHashData **)(*(_QWORD *)(v16 + 8) + 8LL * (v18 % v17)),
          v22 = *v21,
          *v21 == (QHashData *)v16) )
    {
LABEL_12:
      v15 = (__int64)*(this + 8);
      *(this + 8) = (QObject *)&QArrayData::shared_null;
      v36[0] = v15;
      QString::~QString(v36);
      *((_BYTE *)this + 2184) = 0;
      return v5;
    }
    while ( v20 != *((_DWORD *)v22 + 2) )
    {
LABEL_17:
      v21 = (QHashData **)v22;
      v22 = *(QHashData **)v22;
      if ( (QHashData *)v16 == v22 )
        goto LABEL_12;
    }
    v33 = v19;
    v23 = operator==(v19, (char *)v22 + 16);
    v19 = v33;
    if ( !v23 )
    {
      v16 = (__int64)tunDevice::mOpenedDevicesSet;
      v22 = *v21;
      goto LABEL_17;
    }
    v24 = *v21;
    v25 = tunDevice::mOpenedDevicesSet;
    if ( tunDevice::mOpenedDevicesSet == *v21 )
      goto LABEL_12;
    while ( 1 )
    {
      v27 = *(QHashData **)v24;
      v28 = 0;
      if ( *(QHashData **)v24 != v25 )
      {
        v29 = operator==((char *)v27 + 16, (char *)v24 + 16);
        v24 = *v21;
        v28 = v29;
      }
      v30 = *((volatile signed __int32 **)v24 + 2);
      if ( !*v30 )
        goto LABEL_30;
      if ( *v30 != -1 && !_InterlockedSub(v30, 1u) )
        break;
LABEL_25:
      QHashData::freeNode(tunDevice::mOpenedDevicesSet, v24);
      *v21 = v27;
      v25 = tunDevice::mOpenedDevicesSet;
      v26 = *((_DWORD *)tunDevice::mOpenedDevicesSet + 5) - 1;
      *((_DWORD *)tunDevice::mOpenedDevicesSet + 5) = v26;
      if ( !v28 )
      {
        if ( v26 <= *((int *)v25 + 8) >> 3 )
        {
          v31 = *((__int16 *)v25 + 14);
          if ( *((_WORD *)v25 + 15) > *((_WORD *)v25 + 14) )
          {
            if ( *((__int16 *)v25 + 15) - 2 >= v31 )
              v31 = *((__int16 *)v25 + 15) - 2;
            QHashData::rehash(v25, v31);
          }
        }
        goto LABEL_12;
      }
      v24 = *v21;
    }
    v30 = *((volatile signed __int32 **)v24 + 2);
LABEL_30:
    v34 = v24;
    QArrayData::deallocate(v30, 2, 8);
    v24 = v34;
    goto LABEL_25;
  }
  return v5;
}
