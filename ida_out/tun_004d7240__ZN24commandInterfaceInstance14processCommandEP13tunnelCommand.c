// EA 0x4d7240 _ZN24commandInterfaceInstance14processCommandEP13tunnelCommand
__int64 __fastcall commandInterfaceInstance::processCommand(commandInterfaceInstance *this, tunnelCommand *a2)
{
  char v3; // al
  void *v4; // rbp
  volatile signed __int32 **v5; // rdi
  void (__fastcall *v6)(volatile signed __int32 **); // rax
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // r15
  tunDevice *v10; // rdi
  tunDevice *v12; // rdi
  __int64 v13; // rax
  __int64 v14; // rax
  __int64 v15; // r13
  __int64 v16; // r15
  __int64 v17; // rax
  __int64 v18; // rax
  __int64 v19; // rax
  int v20; // edx
  void *v21; // rbp
  volatile signed __int32 **v22; // rdi
  void (__fastcall *v23)(volatile signed __int32 **); // rax
  __int64 v24; // rax
  __int64 v25; // rax
  __int64 v26; // rax
  __int64 v27; // rax
  __int64 v28; // [rsp+0h] [rbp-78h] BYREF
  QtPrivate::RefCount *v29; // [rsp+8h] [rbp-70h] BYREF
  _QWORD v30[2]; // [rsp+10h] [rbp-68h] BYREF
  __int64 v31; // [rsp+20h] [rbp-58h] BYREF
  __int64 v32; // [rsp+28h] [rbp-50h]
  __int64 v33; // [rsp+30h] [rbp-48h]
  char *v34; // [rsp+38h] [rbp-40h]

  v3 = *((_BYTE *)a2 + 9);
  if ( v3 == 3 )
  {
    v12 = *((tunDevice **)this + 10);
    if ( v12 )
      return tunDevice::configure(v12, a2);
    v9 = operator new(0x18u);
    *(_WORD *)(v9 + 8) = 513;
    *(_QWORD *)(v9 + 16) = &QMapDataBase::shared_null;
    *(_QWORD *)v9 = off_CBCB40;
    QVariant::QVariant((QVariant *)&v31, "ConfigureTun command while tunnel wasn't open");
    QString::QString((QString *)v30, "ErrorInfo");
    QMap<QString,QVariant>::insert(v9 + 16, v30, &v31);
    goto LABEL_17;
  }
  if ( v3 > 3 )
  {
    if ( v3 == 4 )
    {
      v10 = *((tunDevice **)this + 10);
      if ( v10 )
        return tunDevice::deconfigure(v10, 0);
      v9 = operator new(0x18u);
      *(_WORD *)(v9 + 8) = 513;
      *(_QWORD *)(v9 + 16) = &QMapDataBase::shared_null;
      *(_QWORD *)v9 = off_CBCB40;
      QVariant::QVariant((QVariant *)&v31, "DeconfigureTun command while tunnel wasn't open");
      QString::QString((QString *)v30, "ErrorInfo");
      QMap<QString,QVariant>::insert(v9 + 16, v30, &v31);
      goto LABEL_17;
    }
    goto LABEL_16;
  }
  if ( v3 == 1 )
  {
    if ( *((_QWORD *)this + 10) )
    {
      v31 = 2;
      v34 = "default";
      v32 = 0;
      v33 = 0;
      QMessageLogger::debug((QMessageLogger *)&v28);
      v13 = v28;
      if ( *(int *)(v28 + 40) > 1 )
        *(_DWORD *)(v28 + 72) |= 1u;
      *(_BYTE *)(v13 + 32) = 0;
      QString::QString((QString *)v30, "  Ix%1 ");
      QString::arg(&v29, v30, this, 16, 16, 48);
      v14 = QDebug::operator<<(&v28, v29);
      QDebug::operator<<(v14, "TUN device already exists");
      QString::~QString(&v29);
      QString::~QString(v30);
      QDebug::~QDebug((QDebug *)&v28);
      v9 = operator new(0x18u);
      *(_WORD *)(v9 + 8) = 513;
      *(_QWORD *)(v9 + 16) = &QMapDataBase::shared_null;
      *(_QWORD *)v9 = off_CBCB40;
      QVariant::QVariant((QVariant *)&v31, "Tunnel already open");
      QString::QString((QString *)v30, "ErrorInfo");
      QMap<QString,QVariant>::insert(v9 + 16, v30, &v31);
    }
    else
    {
      QString::QString((QString *)&v31, "ntun2");
      v15 = operator new(0x8E8u);
      tunDevice::tunDevice(v15, (volatile signed __int32 **)&v31, this);
      *((_QWORD *)this + 10) = v15;
      QString::~QString(&v31);
      v16 = *((_QWORD *)this + 10);
      v30[1] = 0;
      v30[0] = tunDevice::packetReadyForReading;
      v32 = 0;
      v31 = (__int64)commandInterfaceInstance::handleTunReadReady;
      v17 = operator new(0x20u);
      *(_DWORD *)v17 = 1;
      *(_QWORD *)(v17 + 8) = QtPrivate::QSlotObject<void (commandInterfaceInstance::*)(void),QtPrivate::List<>,void>::impl;
      *(_QWORD *)(v17 + 16) = v31;
      *(_QWORD *)(v17 + 24) = v32;
      QObject::connectImpl(&v29, v16, v30, this, &v31, v17, 0, 0, &tunDevice::staticMetaObject);
      QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v29);
      v34 = "default";
      v31 = 2;
      v32 = 0;
      v33 = 0;
      QMessageLogger::debug((QMessageLogger *)&v28);
      v18 = v28;
      if ( *(int *)(v28 + 40) > 1 )
        *(_DWORD *)(v28 + 72) |= 1u;
      *(_BYTE *)(v18 + 32) = 0;
      QString::QString((QString *)v30, "  Ix%1 ");
      QString::arg(&v29, v30, this, 16, 16, 48);
      v19 = QDebug::operator<<(&v28, v29);
      QDebug::operator<<(v19, "TUN interface created");
      QString::~QString(&v29);
      QString::~QString(v30);
      QDebug::~QDebug((QDebug *)&v28);
      if ( (unsigned __int8)tunDevice::openDevice(*((tunDevice **)this + 10), a2, v20) )
      {
        v31 = 2;
        v34 = "default";
        v32 = 0;
        v33 = 0;
        QMessageLogger::debug((QMessageLogger *)&v28);
        v26 = v28;
        if ( *(int *)(v28 + 40) > 1 )
          *(_DWORD *)(v28 + 72) |= 1u;
        *(_BYTE *)(v26 + 32) = 0;
        QString::QString((QString *)v30, "  Ix%1 ");
        QString::arg(&v29, v30, this, 16, 16, 48);
        v27 = QDebug::operator<<(&v28, v29);
        QDebug::operator<<(v27, "TUN device opened");
        QString::~QString(&v29);
        QString::~QString(v30);
        QDebug::~QDebug((QDebug *)&v28);
        v9 = operator new(0x18u);
        *(_WORD *)(v9 + 8) = 257;
        *(_QWORD *)(v9 + 16) = &QMapDataBase::shared_null;
        *(_QWORD *)v9 = off_CBCB40;
        v29 = *(QtPrivate::RefCount **)(*((_QWORD *)this + 10) + 64LL);
        QtPrivate::RefCount::ref(v29);
        QVariant::QVariant((QVariant *)&v31, (const QString *)&v29);
        QString::QString((QString *)v30, "OpenedTunnelName");
        QMap<QString,QVariant>::insert(v9 + 16, v30, &v31);
        QString::~QString(v30);
        QVariant::~QVariant((QVariant *)&v31);
        QString::~QString(&v29);
        return v9;
      }
      v21 = *((void **)this + 10);
      if ( v21 )
      {
        v22 = *((volatile signed __int32 ***)this + 10);
        v23 = *(void (__fastcall **)(volatile signed __int32 **))(*(_QWORD *)v21 + 32LL);
        if ( v23 == tunDevice::~tunDevice )
        {
          tunDevice::~tunDevice(v22);
          operator delete(v21);
        }
        else
        {
          v23(v22);
        }
      }
      *((_QWORD *)this + 10) = 0;
      v34 = "default";
      v31 = 2;
      v32 = 0;
      v33 = 0;
      QMessageLogger::debug((QMessageLogger *)&v28);
      v24 = v28;
      if ( *(int *)(v28 + 40) > 1 )
        *(_DWORD *)(v28 + 72) |= 1u;
      *(_BYTE *)(v24 + 32) = 0;
      QString::QString((QString *)v30, "  Ix%1 ");
      QString::arg(&v29, v30, this, 16, 16, 48);
      v25 = QDebug::operator<<(&v28, v29);
      QDebug::operator<<(v25, "Unable to open TUN device");
      QString::~QString(&v29);
      QString::~QString(v30);
      QDebug::~QDebug((QDebug *)&v28);
      v9 = operator new(0x18u);
      *(_WORD *)(v9 + 8) = 513;
      *(_QWORD *)(v9 + 16) = &QMapDataBase::shared_null;
      *(_QWORD *)v9 = off_CBCB40;
      QVariant::QVariant((QVariant *)&v31, "Failed to open tunnel device");
      QString::QString((QString *)v30, "ErrorInfo");
      QMap<QString,QVariant>::insert(v9 + 16, v30, &v31);
    }
    goto LABEL_17;
  }
  if ( v3 != 2 )
  {
LABEL_16:
    v9 = operator new(0x18u);
    *(_QWORD *)(v9 + 16) = &QMapDataBase::shared_null;
    *(_QWORD *)v9 = off_CBCB40;
    *(_WORD *)(v9 + 8) = 513;
    QVariant::QVariant((QVariant *)&v31, "Unknown command");
    QString::QString((QString *)v30, "ErrorInfo");
    QMap<QString,QVariant>::insert(v9 + 16, v30, &v31);
    goto LABEL_17;
  }
  v4 = *((void **)this + 10);
  if ( v4 )
  {
    v5 = *((volatile signed __int32 ***)this + 10);
    v6 = *(void (__fastcall **)(volatile signed __int32 **))(*(_QWORD *)v4 + 32LL);
    if ( v6 == tunDevice::~tunDevice )
    {
      tunDevice::~tunDevice(v5);
      operator delete(v4);
    }
    else
    {
      v6(v5);
    }
    *((_QWORD *)this + 10) = 0;
    v34 = "default";
    v31 = 2;
    v32 = 0;
    v33 = 0;
    QMessageLogger::debug((QMessageLogger *)&v28);
    v7 = v28;
    if ( *(int *)(v28 + 40) > 1 )
      *(_DWORD *)(v28 + 72) |= 1u;
    *(_BYTE *)(v7 + 32) = 0;
    QString::QString((QString *)v30, "  Ix%1 ");
    QString::arg(&v29, v30, this, 16, 16, 48);
    v8 = QDebug::operator<<(&v28, v29);
    QDebug::operator<<(v8, "TUN interface destroyed");
    QString::~QString(&v29);
    QString::~QString(v30);
    QDebug::~QDebug((QDebug *)&v28);
    v9 = operator new(0x18u);
    *(_WORD *)(v9 + 8) = 257;
    *(_QWORD *)(v9 + 16) = &QMapDataBase::shared_null;
    *(_QWORD *)v9 = off_CBCB40;
    return v9;
  }
  v9 = operator new(0x18u);
  *(_WORD *)(v9 + 8) = 513;
  *(_QWORD *)(v9 + 16) = &QMapDataBase::shared_null;
  *(_QWORD *)v9 = off_CBCB40;
  QVariant::QVariant((QVariant *)&v31, "Tunnel wasn't open");
  QString::QString((QString *)v30, "ErrorInfo");
  QMap<QString,QVariant>::insert(v9 + 16, v30, &v31);
LABEL_17:
  QString::~QString(v30);
  QVariant::~QVariant((QVariant *)&v31);
  return v9;
}
