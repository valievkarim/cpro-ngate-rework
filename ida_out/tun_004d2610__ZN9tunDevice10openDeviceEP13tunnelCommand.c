// EA 0x4d2610 _ZN9tunDevice10openDeviceEP13tunnelCommand
__int64 __fastcall tunDevice::openDevice(tunDevice *this, tunnelCommand *a2, int a3)
{
  __int64 Node; // r13
  int v5; // edx
  const QVariant *v6; // rax
  _DWORD *v7; // rdx
  volatile signed __int32 *v8; // rax
  int v9; // edx
  __int64 v10; // r15
  const QVariant *v11; // rax
  _DWORD *v12; // rax
  void *v13; // rdx
  __int64 v14; // rax
  _DWORD *v15; // rax
  __int64 v16; // rax
  volatile signed __int32 *v17; // rdx
  volatile signed __int32 **v18; // r15
  volatile signed __int32 v19; // edx
  QString **v20; // rdx
  unsigned int v21; // eax
  QHashData *v22; // rcx
  unsigned int v23; // r8d
  QHashData *v24; // rsi
  char v25; // al
  int v26; // eax
  int v27; // edi
  __int64 v28; // rax
  int v29; // eax
  const QChar *v30; // rsi
  size_t v31; // rbx
  volatile signed __int32 *v32; // rbx
  volatile signed __int32 *v33; // rdi
  signed __int32 v34; // et0
  volatile signed __int32 *v35; // rdi
  int v36; // edx
  __int64 v37; // rax
  volatile signed __int32 *v38; // rbx
  volatile signed __int32 *v39; // rdi
  signed __int32 v40; // et0
  volatile signed __int32 *v41; // rdi
  volatile signed __int32 *v42; // rbx
  volatile signed __int32 *v43; // rdi
  signed __int32 v44; // et0
  volatile signed __int32 *v45; // rdi
  int *v46; // rax
  char *v47; // rax
  volatile signed __int32 *v48; // rdi
  signed __int32 v49; // et0
  volatile signed __int32 *v50; // rdi
  volatile signed __int32 v51; // eax
  __int64 i; // rbx
  signed __int32 v53; // et0
  __int64 v54; // rdi
  __int64 v55; // rdi
  signed __int32 v56; // et0
  signed __int32 v57; // et0
  volatile signed __int32 *v58; // rax
  QHashData *v59; // rbp
  unsigned int v60; // eax
  int v61; // ecx
  QHashData **v62; // r15
  QHashData *v63; // rdi
  char v64; // al
  __int64 v65; // rdi
  signed __int32 v66; // et0
  volatile signed __int32 *v67; // rax
  __int64 v68; // r13
  __int64 v69; // rax
  __int64 v70; // rax
  __int64 v71; // rax
  QObject *v72; // r13
  QObject *v73; // r13
  char *v74; // rsi
  unsigned int v75; // r12d
  __int64 v77; // rax
  __int64 v78; // rbp
  QtPrivate::RefCount *v79; // rdi
  volatile signed __int32 *v80; // rax
  int v81; // eax
  __int64 v82; // rax
  __int64 v83; // rax
  __int64 v84; // rbp
  int *v85; // rax
  __int64 v86; // rax
  unsigned int v87; // [rsp+8h] [rbp-E0h]
  unsigned int v88; // [rsp+8h] [rbp-E0h]
  unsigned int v89; // [rsp+8h] [rbp-E0h]
  QString *v90; // [rsp+10h] [rbp-D8h]
  QString *v91; // [rsp+10h] [rbp-D8h]
  QString *v92; // [rsp+10h] [rbp-D8h]
  unsigned int v93; // [rsp+1Ch] [rbp-CCh]
  _DWORD *v94; // [rsp+20h] [rbp-C8h] BYREF
  _DWORD *v95; // [rsp+28h] [rbp-C0h] BYREF
  _DWORD *v96; // [rsp+30h] [rbp-B8h] BYREF
  __int64 v97; // [rsp+38h] [rbp-B0h] BYREF
  volatile signed __int32 *v98; // [rsp+40h] [rbp-A8h] BYREF
  volatile signed __int32 *v99; // [rsp+48h] [rbp-A0h] BYREF
  volatile signed __int32 *v100; // [rsp+50h] [rbp-98h] BYREF
  volatile signed __int32 *v101; // [rsp+58h] [rbp-90h] BYREF
  __int64 v102; // [rsp+60h] [rbp-88h] BYREF
  __int64 v103; // [rsp+68h] [rbp-80h]
  __int64 v104; // [rsp+70h] [rbp-78h]
  char *v105; // [rsp+78h] [rbp-70h]
  __int128 dest; // [rsp+80h] [rbp-68h] BYREF
  __int128 v107; // [rsp+90h] [rbp-58h]
  __int64 v108; // [rsp+A0h] [rbp-48h]

  v94 = QListData::shared_null;
  *(_QWORD *)&dest = QString::fromAscii_helper((QString *)"DesiredDeviceNames", (const char *)0x12, a3);
  Node = QMapData<QString,QVariant>::findNode(*(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL), &dest);
  QString::~QString(&dest);
  if ( Node )
  {
    v102 = QString::fromAscii_helper((QString *)"DesiredDeviceNames", (const char *)0x12, v5);
    v6 = (const QVariant *)QMap<QString,QVariant>::operator[]((char *)a2 + 16, &v102);
    QVariant::QVariant((QVariant *)&dest, v6);
    QVariant::toStringList((QVariant *)&v95);
    v7 = v95;
    v8 = *((volatile signed __int32 **)this + 5);
    v95 = QListData::shared_null;
    *((_QWORD *)this + 5) = v7;
    v101 = v8;
    QList<QString>::~QList(&v101, &dest);
    QList<QString>::~QList(&v95, &dest);
    QVariant::~QVariant((QVariant *)&dest);
    QString::~QString(&v102);
  }
  else
  {
    v80 = *((volatile signed __int32 **)this + 5);
    *((_QWORD *)this + 5) = QListData::shared_null;
    *(_QWORD *)&dest = QListData::shared_null;
    v102 = (__int64)v80;
    QList<QString>::~QList(&v102, &dest);
    QList<QString>::~QList(&dest, &dest);
  }
  *(_QWORD *)&dest = QString::fromAscii_helper((QString *)"ExternalDeviceName", (const char *)0x12, v9);
  v10 = QMapData<QString,QVariant>::findNode(*(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL), &dest);
  QString::~QString(&dest);
  if ( v10 )
  {
    QString::QString((QString *)&v102, "ExternalDeviceName");
    v11 = (const QVariant *)QMap<QString,QVariant>::operator[]((char *)a2 + 16, &v102);
    QVariant::QVariant((QVariant *)&dest, v11);
    QVariant::toString((QVariant *)&v96);
    v12 = *((_DWORD **)this + 6);
    *((_QWORD *)this + 6) = v96;
    v96 = v12;
    QString::~QString(&v96);
    QVariant::~QVariant((QVariant *)&dest);
    QString::~QString(&v102);
    v14 = *((_QWORD *)this + 6);
    goto LABEL_5;
  }
  v14 = *((_QWORD *)this + 6);
  v13 = &QArrayData::shared_null;
  if ( (_UNKNOWN *)v14 == &QArrayData::shared_null )
  {
LABEL_5:
    v96 = QListData::shared_null;
    if ( !*(_DWORD *)(v14 + 4) )
      goto LABEL_6;
LABEL_108:
    QList<QString>::append(&v96, (char *)this + 48);
    goto LABEL_9;
  }
  *((_QWORD *)this + 6) = &QArrayData::shared_null;
  *(_QWORD *)&dest = v14;
  QString::~QString(&dest);
  v77 = *((_QWORD *)this + 6);
  v96 = QListData::shared_null;
  if ( *(_DWORD *)(v77 + 4) )
    goto LABEL_108;
LABEL_6:
  v15 = *((_DWORD **)this + 5);
  if ( v15[3] == v15[2] )
  {
    for ( i = 0; i != 99; ++i )
    {
      *(_QWORD *)&dest = QString::fromAscii_helper((QString *)"tun%1", (const char *)5, (int)v13);
      QString::arg(&v102, &dest, i, 0, 10, 32);
      QList<QString>::append(&v96, &v102);
      v55 = v102;
      if ( !*(_DWORD *)v102
        || *(_DWORD *)v102 != -1 && (v56 = _InterlockedSub((volatile signed __int32 *)v102, 1u), v55 = v102, !v56) )
      {
        QArrayData::deallocate(v55, 2, 8);
      }
      v54 = dest;
      if ( *(_DWORD *)dest )
      {
        if ( *(_DWORD *)dest == -1 )
          continue;
        v53 = _InterlockedSub((volatile signed __int32 *)dest, 1u);
        v54 = dest;
        if ( v53 )
          continue;
      }
      QArrayData::deallocate(v54, 2, 8);
    }
  }
  else
  {
    if ( v15 == QListData::shared_null )
      goto LABEL_10;
    QList<QString>::QList(&v102, (char *)this + 40);
    v16 = v102;
    v102 = (__int64)v96;
    v96 = (_DWORD *)v16;
    QList<QString>::~QList(&v102, (char *)this + 40);
  }
LABEL_9:
  while ( 1 )
  {
    v15 = v96;
LABEL_10:
    if ( v15[3] == v15[2] )
      break;
    if ( *v15 > 1u )
      QList<QString>::detach_helper(&v96, (unsigned int)v96[1]);
    v17 = *(volatile signed __int32 **)&v96[2 * v96[2] + 4];
    v98 = v17;
    if ( (unsigned int)(*v17 + 1) > 1 )
      _InterlockedAdd(v17, 1u);
    if ( *v96 > 1u )
      QList<QString>::detach_helper(&v96, (unsigned int)v96[1]);
    v18 = (volatile signed __int32 **)&v96[2 * v96[2] + 4];
    if ( *v96 > 1u )
    {
      QList<QString>::detach_helper(&v96, (unsigned int)v96[1]);
      v18 = (volatile signed __int32 **)&v96[2 * v96[2] + 4];
    }
    v19 = **v18;
    if ( !v19 || v19 != -1 && !_InterlockedSub(*v18, 1u) )
      QArrayData::deallocate(*v18, 2, 8);
    QListData::erase((QListData *)&v96, (void **)v18);
    v87 = *((_DWORD *)tunDevice::mOpenedDevicesSet + 8);
    if ( v87 )
    {
      v90 = tunDevice::mOpenedDevicesSet;
      v21 = qHash((const QString *)&v98, *((_DWORD *)tunDevice::mOpenedDevicesSet + 9));
      v22 = v90;
      v23 = v21;
      v20 = (QString **)(*((_QWORD *)v90 + 1) + 8LL * (v21 % v87));
      v24 = *v20;
      if ( *v20 != v90 )
      {
        while ( 1 )
        {
          while ( v23 != *((_DWORD *)v24 + 2) )
          {
            v20 = (QString **)v24;
            v24 = *(QHashData **)v24;
            if ( v24 == v22 )
              goto LABEL_29;
          }
          v91 = (QString *)v20;
          v88 = v23;
          v25 = operator==(&v98, (char *)v24 + 16);
          v23 = v88;
          v20 = (QString **)v91;
          if ( v25 )
            break;
          v22 = tunDevice::mOpenedDevicesSet;
          v20 = *(QString ***)v91;
          v24 = **(QHashData ***)v91;
          if ( v24 == tunDevice::mOpenedDevicesSet )
            goto LABEL_29;
        }
        if ( *(QHashData **)v91 != tunDevice::mOpenedDevicesSet )
        {
          v50 = v98;
          v51 = *v98;
          if ( !*v98 )
            goto LABEL_75;
          goto LABEL_73;
        }
      }
    }
LABEL_29:
    v26 = open("/dev/net/tun", 2050, v20);
    *((_DWORD *)this + 24) = v26;
    v27 = v26;
    if ( v26 < 0 )
    {
      v102 = 2;
      v105 = "default";
      v103 = 0;
      v104 = 0;
      QMessageLogger::warning((QMessageLogger *)&v101);
      v82 = QDebug::operator<<(&v101, "Opening tun device failed ");
      v83 = QDebug::operator<<(v82, "/dev/net/tun");
      v84 = QDebug::operator<<(v83, ", open(): ");
      v85 = __errno_location();
      v74 = strerror(*v85);
      QDebug::operator<<(v84, v74);
      v75 = 0;
      QDebug::~QDebug((QDebug *)&v101);
      QString::~QString(&v98);
      goto LABEL_105;
    }
    v28 = *((_QWORD *)this + 6);
    v108 = 0;
    dest = 0;
    v107 = 0;
    LOWORD(v107) = *(_DWORD *)(v28 + 4) == 0 ? -28671 : 4097;
    v29 = *(_DWORD *)(*((_QWORD *)this + 8) + 4LL);
    if ( v29 <= 15 && v29 )
    {
      v30 = nullptr;
      v31 = *((int *)v98 + 1);
      if ( v98 != (volatile signed __int32 *)&QArrayData::shared_null )
        v30 = (const QChar *)((char *)v98 + *((_QWORD *)v98 + 2));
      QString::toLocal8Bit_helper((QString *)&v97, v30, *((_DWORD *)v98 + 1));
      strncpy((char *)&dest, (const char *)(*(_QWORD *)(v97 + 16) + v97), v31);
      QByteArray::~QByteArray(&v97);
      v27 = *((_DWORD *)this + 24);
    }
    if ( ioctl(v27, 0x400454CAu, &dest) >= 0 )
    {
      QString::~QString(&v98);
      break;
    }
    v102 = 2;
    v105 = "default";
    v103 = 0;
    v104 = 0;
    QMessageLogger::warning((QMessageLogger *)&v99);
    v32 = v99;
    if ( *((int *)v99 + 10) > 1 )
      *((_DWORD *)v99 + 18) |= 1u;
    *((_BYTE *)v32 + 32) = 0;
    QString::fromUtf8_helper((QString *)&v101, "Opening ", 8);
    QTextStream::operator<<(v32, &v101);
    v33 = v101;
    if ( *v101 && (*v101 == -1 || (v34 = _InterlockedSub(v101, 1u), v33 = v101, v34)) )
    {
      v35 = v99;
      if ( !*((_BYTE *)v99 + 32) )
        goto LABEL_42;
    }
    else
    {
      QArrayData::deallocate(v33, 2, 8);
      v35 = v99;
      if ( !*((_BYTE *)v99 + 32) )
        goto LABEL_42;
    }
    QTextStream::operator<<(v35, 32);
LABEL_42:
    v36 = *(_DWORD *)(*((_QWORD *)this + 6) + 4LL);
    if ( v36 )
      v37 = QString::fromAscii_helper((QString *)"non-exclusive", (const char *)0xD, v36);
    else
      v37 = QString::fromAscii_helper((QString *)"exclusive", (const char *)9, 0);
    v100 = (volatile signed __int32 *)v37;
    QDebug::putString((QDebug *)&v99, (const QChar *)(*(_QWORD *)(v37 + 16) + v37), *(unsigned int *)(v37 + 4));
    v38 = v99;
    if ( *((_BYTE *)v99 + 32) )
    {
      QTextStream::operator<<(v99, 32);
      v38 = v99;
    }
    QString::fromUtf8_helper((QString *)&v101, " tun device failed ", 19);
    QTextStream::operator<<(v38, &v101);
    v39 = v101;
    if ( *v101 && (*v101 == -1 || (v40 = _InterlockedSub(v101, 1u), v39 = v101, v40)) )
    {
      v41 = v99;
      if ( !*((_BYTE *)v99 + 32) )
        goto LABEL_50;
    }
    else
    {
      QArrayData::deallocate(v39, 2, 8);
      v41 = v99;
      if ( !*((_BYTE *)v99 + 32) )
        goto LABEL_50;
    }
    QTextStream::operator<<(v41, 32);
LABEL_50:
    QDebug::putString((QDebug *)&v99, (const QChar *)((char *)v98 + *((_QWORD *)v98 + 2)), *((unsigned int *)v98 + 1));
    v42 = v99;
    if ( *((_BYTE *)v99 + 32) )
    {
      QTextStream::operator<<(v99, 32);
      v42 = v99;
    }
    QString::fromUtf8_helper((QString *)&v101, ", ioctl(TUNSETIFF): ", 20);
    QTextStream::operator<<(v42, &v101);
    v43 = v101;
    if ( *v101 && (*v101 == -1 || (v44 = _InterlockedSub(v101, 1u), v43 = v101, v44)) )
    {
      v45 = v99;
      if ( !*((_BYTE *)v99 + 32) )
        goto LABEL_56;
    }
    else
    {
      QArrayData::deallocate(v43, 2, 8);
      v45 = v99;
      if ( !*((_BYTE *)v99 + 32) )
        goto LABEL_56;
    }
    QTextStream::operator<<(v45, 32);
LABEL_56:
    v46 = __errno_location();
    v47 = strerror(*v46);
    QDebug::operator<<(&v99, v47);
    v48 = v100;
    if ( !*v100 || *v100 != -1 && (v49 = _InterlockedSub(v100, 1u), v48 = v100, !v49) )
      QArrayData::deallocate(v48, 2, 8);
    QDebug::~QDebug((QDebug *)&v99);
    close(*((_DWORD *)this + 24));
    *((_DWORD *)this + 24) = -1;
    v50 = v98;
    v51 = *v98;
    if ( *v98 )
    {
LABEL_73:
      if ( v51 != -1 )
      {
        v57 = _InterlockedSub(v50, 1u);
        v50 = v98;
        if ( !v57 )
          goto LABEL_75;
      }
    }
    else
    {
LABEL_75:
      QArrayData::deallocate(v50, 2, 8);
    }
  }
  if ( *((_DWORD *)this + 24) == -1 )
  {
    v102 = 2;
    v105 = "default";
    v103 = 0;
    v104 = 0;
    QMessageLogger::critical((QMessageLogger *)&v101);
    v74 = "Unable to find tun device to open";
    QDebug::operator<<(&v101, "Unable to find tun device to open");
    v75 = 0;
    QDebug::~QDebug((QDebug *)&v101);
    goto LABEL_105;
  }
  QString::QString((QString *)&v98, (const char *)&dest);
  v92 = (tunDevice *)((char *)this + 64);
  v58 = *((volatile signed __int32 **)this + 8);
  *((_QWORD *)this + 8) = v98;
  v98 = v58;
  QString::~QString(&v98);
  v59 = tunDevice::mOpenedDevicesSet;
  if ( *((_DWORD *)tunDevice::mOpenedDevicesSet + 4) > 1u )
  {
    v59 = (QHashData *)QHashData::detach_helper(
                         tunDevice::mOpenedDevicesSet,
                         QHash<QString,QHashDummyValue>::duplicateNode,
                         QHash<QString,QHashDummyValue>::deleteNode2,
                         24,
                         8);
    v81 = *((_DWORD *)tunDevice::mOpenedDevicesSet + 4);
    if ( !v81 || v81 != -1 && !_InterlockedSub((volatile signed __int32 *)tunDevice::mOpenedDevicesSet + 4, 1u) )
      QHashData::free_helper(tunDevice::mOpenedDevicesSet);
    tunDevice::mOpenedDevicesSet = v59;
  }
  v93 = *((_DWORD *)v59 + 8);
  v60 = qHash((tunDevice *)((char *)this + 64), *((_DWORD *)v59 + 9));
  v61 = v93;
  v89 = v60;
  if ( !v93 )
  {
    v62 = &tunDevice::mOpenedDevicesSet;
LABEL_110:
    v61 = *((_DWORD *)v59 + 8);
    v63 = v59;
    goto LABEL_111;
  }
  v62 = (QHashData **)(*((_QWORD *)v59 + 1) + 8LL * (v60 % v93));
  v63 = *v62;
  if ( *v62 == v59 )
  {
LABEL_111:
    if ( v61 <= *((_DWORD *)v63 + 5) )
    {
      QHashData::rehash(v63, *((__int16 *)v63 + 15) + 1);
      v86 = QHash<QString,QHashDummyValue>::findNode(&tunDevice::mOpenedDevicesSet, v92, v89);
      v63 = tunDevice::mOpenedDevicesSet;
      v62 = (QHashData **)v86;
    }
    v78 = QHashData::allocateNode(v63, 8);
    *(_QWORD *)v78 = *v62;
    *(_DWORD *)(v78 + 8) = v89;
    v79 = *((QtPrivate::RefCount **)this + 8);
    *(_QWORD *)(v78 + 16) = v79;
    QtPrivate::RefCount::ref(v79);
    *v62 = (QHashData *)v78;
    ++*((_DWORD *)tunDevice::mOpenedDevicesSet + 5);
    goto LABEL_95;
  }
  while ( 2 )
  {
    if ( v89 != *((_DWORD *)v63 + 2) )
    {
LABEL_91:
      v62 = (QHashData **)v63;
      v63 = *(QHashData **)v63;
      if ( v59 == v63 )
      {
        v61 = *((_DWORD *)v63 + 8);
        goto LABEL_111;
      }
      continue;
    }
    break;
  }
  v64 = operator==(v92, (char *)v63 + 16);
  v59 = tunDevice::mOpenedDevicesSet;
  if ( !v64 )
  {
    v63 = *v62;
    goto LABEL_91;
  }
  if ( tunDevice::mOpenedDevicesSet == *v62 )
    goto LABEL_110;
LABEL_95:
  QString::fromUtf8_helper((QString *)&v101, "NGate VPN Tunnel (", 18);
  QString::append((QString *)&v101, v92);
  v99 = v101;
  if ( (unsigned int)(*v101 + 1) > 1 )
    _InterlockedAdd(v101, 1u);
  QString::fromUtf8_helper((QString *)&v102, ")", 1);
  QString::append((QString *)&v99, (const QString *)&v102);
  v65 = v102;
  if ( !*(_DWORD *)v102
    || *(_DWORD *)v102 != -1 && (v66 = _InterlockedSub((volatile signed __int32 *)v102, 1u), v65 = v102, !v66) )
  {
    QArrayData::deallocate(v65, 2, 8);
  }
  QString::operator=((char *)this + 56, &v99);
  QString::~QString(&v99);
  QString::~QString(&v101);
  *((_BYTE *)this + 2184) = 1;
  *((_DWORD *)this + 8) = 0;
  v102 = 2;
  v103 = 0;
  v104 = 0;
  v105 = "default";
  QMessageLogger::info((QMessageLogger *)&v100);
  v67 = v100;
  if ( *((int *)v100 + 10) > 1 )
    *((_DWORD *)v100 + 18) |= 1u;
  *((_BYTE *)v67 + 32) = 0;
  v68 = QDebug::operator<<(&v100, "Opening ");
  if ( *(_DWORD *)(*((_QWORD *)this + 6) + 4LL) )
    QString::QString((QString *)&v101, "non-exclusive");
  else
    QString::QString((QString *)&v101, "exclusive");
  v69 = QDebug::operator<<(v68, v101);
  v70 = QDebug::operator<<(v69, " tun device [");
  v71 = QDebug::operator<<(v70, *((_QWORD *)this + 8));
  QDebug::operator<<(v71, "] succeed");
  QString::~QString(&v101);
  QDebug::~QDebug((QDebug *)&v100);
  *(_QWORD *)((char *)this + 100) = 0;
  v72 = (QObject *)operator new(0x10u);
  QSocketNotifier::QSocketNotifier(v72);
  *((_QWORD *)this + 14) = v72;
  QSocketNotifier::setEnabled(v72, 1);
  v73 = (QObject *)operator new(0x10u);
  QSocketNotifier::QSocketNotifier(v73);
  *((_QWORD *)this + 15) = v73;
  QSocketNotifier::setEnabled(v73, 0);
  QObject::connect(&v100, *((_QWORD *)this + 14), "2activated(int)", this, "1handleReadNotify()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v100);
  v74 = *((char **)this + 15);
  QObject::connect(&v101, v74, "2activated(int)", this, "1handleWriteNotify()", 0);
  v75 = 1;
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v101);
LABEL_105:
  QList<QString>::~QList(&v96, v74);
  QList<QString>::~QList(&v94, v74);
  return v75;
}
