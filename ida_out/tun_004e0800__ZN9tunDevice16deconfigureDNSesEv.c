// EA 0x4e0800 _ZN9tunDevice16deconfigureDNSesEv
__int64 __fastcall tunDevice::deconfigureDNSes(tunDevice *this)
{
  int v2; // edx
  int v3; // edx
  const char *v4; // rsi
  unsigned int v5; // r12d
  volatile signed __int32 *v6; // rax
  volatile signed __int32 *v7; // rax
  volatile signed __int32 *v8; // rax
  int v10; // edx
  int v11; // edx
  __int64 v12; // rax
  int v13; // edx
  __int64 v14; // r12
  signed __int32 v15; // et0
  volatile signed __int32 *v16; // rdi
  volatile signed __int32 *v17; // rdi
  volatile signed __int32 v18; // eax
  signed __int32 v19; // et0
  __int64 v20; // [rsp+8h] [rbp-80h]
  _DWORD *v21; // [rsp+10h] [rbp-78h] BYREF
  __int64 v22; // [rsp+18h] [rbp-70h] BYREF
  __int64 v23; // [rsp+20h] [rbp-68h] BYREF
  volatile signed __int32 *v24; // [rsp+28h] [rbp-60h] BYREF
  volatile signed __int32 *v25[11]; // [rsp+30h] [rbp-58h] BYREF

  if ( *(_DWORD *)(*((_QWORD *)this + 281) + 8LL) == *(_DWORD *)(*((_QWORD *)this + 281) + 12LL) )
    return 1;
  v21 = QListData::shared_null;
  if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
  {
    QList<QString>::append(&v21, &tunDevice::mNetworkManagerConsolePath);
    v24 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"connection", (const char *)0xA, v10);
    QList<QString>::append(&v21, &v24);
    v25[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"modify", (const char *)6, v11);
    QList<QString>::append(&v21, v25);
    QList<QString>::append(&v21, (char *)this + 56);
    QString::~QString(v25);
    QString::~QString(&v24);
    v12 = *((_QWORD *)this + 281);
    v13 = v12 + 16;
    v14 = v12 + 16 + 8LL * *(int *)(v12 + 8);
    v20 = v12 + 16 + 8LL * *(int *)(v12 + 12);
    if ( v20 == v14 )
    {
LABEL_21:
      QList<QString>::QList(&v22, (char *)this + 2264);
      if ( *(_DWORD *)(*((_QWORD *)this + 282) + 4LL) )
        QList<QString>::append(&v22, (char *)this + 2256);
      if ( *(_DWORD *)(v22 + 12) != *(_DWORD *)(v22 + 8) )
      {
        QString::QString((QString *)&v23, "-ipv4.dns-search");
        QList<QString>::append(&v21, &v23);
        QString::QString((QString *)v25, ",");
        QtPrivate::QStringList_join((QString *)&v24);
        QList<QString>::append(&v21, &v24);
        QString::~QString(&v24);
        QString::~QString(v25);
        QString::~QString(&v23);
      }
      QList<QString>::QList(v25, &v21);
      v4 = (const char *)this;
      v5 = tunDevice::execCmd((QListData *)v25, this);
      QList<QString>::~QList(v25, this);
      QList<QString>::~QList(&v22, this);
      goto LABEL_6;
    }
    while ( 1 )
    {
      while ( 1 )
      {
        v24 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"-ipv4.dns", (const char *)9, v13);
        QList<QString>::append(&v21, &v24);
        QHostAddress::toString((QHostAddress *)v25);
        QList<QString>::append(&v21, v25);
        v16 = v25[0];
        if ( *v25[0] )
        {
          if ( *v25[0] == -1 )
            break;
          v15 = _InterlockedSub(v25[0], 1u);
          v16 = v25[0];
          if ( v15 )
            break;
        }
        QArrayData::deallocate(v16, 2, 8);
        v17 = v24;
        v18 = *v24;
        if ( *v24 )
          goto LABEL_15;
LABEL_20:
        v14 += 8;
        QArrayData::deallocate(v17, 2, 8);
        if ( v20 == v14 )
          goto LABEL_21;
      }
      v17 = v24;
      v18 = *v24;
      if ( !*v24 )
        goto LABEL_20;
LABEL_15:
      if ( v18 != -1 )
      {
        v19 = _InterlockedSub(v17, 1u);
        v17 = v24;
        if ( !v19 )
          goto LABEL_20;
      }
      v14 += 8;
      if ( v20 == v14 )
        goto LABEL_21;
    }
  }
  if ( *(_DWORD *)(tunDevice::mResolvConfPath + 4LL) )
  {
    QList<QString>::append(&v21, &tunDevice::mResolvConfPath);
    v23 = QString::fromAscii_helper((QString *)"-d", (const char *)2, v2);
    QList<QString>::append(&v21, &v23);
    v25[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"%1.ngate", (const char *)8, v3);
    QString::arg(&v24, v25, (char *)this + 64, 0, 32);
    QList<QString>::append(&v21, &v24);
    QString::~QString(&v24);
    QString::~QString(v25);
    QString::~QString(&v23);
    QList<QString>::QList(v25, &v21);
    v4 = (const char *)this;
    v5 = tunDevice::execCmd((QListData *)v25, this);
    QList<QString>::~QList(v25, this);
  }
  else
  {
    v25[0] = (volatile signed __int32 *)2;
    v25[1] = nullptr;
    v25[2] = nullptr;
    v25[3] = (volatile signed __int32 *)"default";
    QMessageLogger::critical((QMessageLogger *)&v24);
    v4 = "Nor nmcli, nor resolvconf wasn't found. DNS options unconfigured.";
    QDebug::operator<<(&v24, "Nor nmcli, nor resolvconf wasn't found. DNS options unconfigured.");
    v5 = 1;
    QDebug::~QDebug((QDebug *)&v24);
  }
LABEL_6:
  v25[0] = QListData::shared_null;
  v6 = *((volatile signed __int32 **)this + 281);
  *((_QWORD *)this + 281) = QListData::shared_null;
  v24 = v6;
  QList<QHostAddress>::~QList(&v24);
  QList<QHostAddress>::~QList(v25);
  v7 = *((volatile signed __int32 **)this + 282);
  if ( v7 != (volatile signed __int32 *)&QArrayData::shared_null )
  {
    *((_QWORD *)this + 282) = &QArrayData::shared_null;
    v25[0] = v7;
    QString::~QString(v25);
  }
  v25[0] = QListData::shared_null;
  v8 = *((volatile signed __int32 **)this + 283);
  *((_QWORD *)this + 283) = QListData::shared_null;
  v24 = v8;
  QList<QString>::~QList(&v24, v4);
  QList<QString>::~QList(v25, v4);
  QList<QString>::~QList(&v21, v4);
  return v5;
}
