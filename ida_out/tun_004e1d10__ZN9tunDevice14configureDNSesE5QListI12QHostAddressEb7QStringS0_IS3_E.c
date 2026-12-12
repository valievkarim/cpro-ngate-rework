// EA 0x4e1d10 _ZN9tunDevice14configureDNSesE5QListI12QHostAddressEb7QStringS0_IS3_E
__int64 __fastcall tunDevice::configureDNSes(char *a1, __int64 *a2, __int64 a3, __int64 a4, QtPrivate::RefCount **a5)
{
  __int64 v5; // rax
  __int64 v6; // rbx
  __int64 v7; // r14
  signed __int32 v8; // et0
  __int64 v9; // rdi
  _DWORD *v10; // rdx
  QtPrivate::RefCount **v11; // rsi
  volatile signed __int32 *v12; // rdx
  unsigned int v13; // r15d
  __int64 v15; // rbx
  __int64 i; // r15
  __int64 v17; // rax
  __int64 v18; // rax
  __int64 v19; // r15
  __int64 v20; // rax
  const char *v21; // rsi
  _DWORD *v22; // rax
  __int64 v23; // rbx
  __int64 v24; // rdx
  signed __int32 v25; // et0
  __int64 v26; // rdi
  __int64 v27; // rax
  __int64 v28; // rax
  char v31; // [rsp+18h] [rbp-B0h]
  _DWORD *v32; // [rsp+18h] [rbp-B0h]
  _DWORD *v35; // [rsp+40h] [rbp-88h] BYREF
  _DWORD *v36; // [rsp+48h] [rbp-80h] BYREF
  QtPrivate::RefCount *v37; // [rsp+50h] [rbp-78h] BYREF
  __int64 v38; // [rsp+58h] [rbp-70h] BYREF
  QtPrivate::RefCount *v39; // [rsp+60h] [rbp-68h] BYREF
  _DWORD *v40; // [rsp+68h] [rbp-60h] BYREF
  __int64 v41; // [rsp+70h] [rbp-58h] BYREF
  __int64 v42; // [rsp+78h] [rbp-50h]
  __int64 v43; // [rsp+80h] [rbp-48h]
  char *v44; // [rsp+88h] [rbp-40h]

  v36 = QListData::shared_null;
  v35 = QListData::shared_null;
  if ( *(_DWORD *)*a2 > 1u )
    QList<QHostAddress>::detach_helper(a2, *(unsigned int *)(*a2 + 4));
  v5 = *a2;
  v6 = *a2 + 8LL * *(int *)(*a2 + 8) + 16;
  if ( *(_DWORD *)*a2 > 1u )
  {
    QList<QHostAddress>::detach_helper(a2, *(unsigned int *)(v5 + 4));
    v5 = *a2;
  }
  v7 = v5 + 8LL * *(int *)(v5 + 12) + 16;
  while ( v7 != v6 )
  {
    while ( 1 )
    {
      QHostAddress::toString((QHostAddress *)&v41);
      QList<QString>::append(&v35, &v41);
      v9 = v41;
      if ( !*(_DWORD *)v41 )
        break;
      if ( *(_DWORD *)v41 != -1 )
      {
        v8 = _InterlockedSub((volatile signed __int32 *)v41, 1u);
        v9 = v41;
        if ( !v8 )
          break;
      }
      v6 += 8;
      if ( v7 == v6 )
        goto LABEL_12;
    }
    v6 += 8;
    QArrayData::deallocate(v9, 2, 8);
  }
LABEL_12:
  if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
  {
    QList<QString>::append(&v36, &tunDevice::mNetworkManagerConsolePath);
    QString::QString((QString *)&v38, "connection");
    QList<QString>::append(&v36, &v38);
    QString::QString((QString *)&v39, "modify");
    QList<QString>::append(&v36, &v39);
    QList<QString>::append(&v36, a1 + 56);
    QString::QString((QString *)&v40, "+ipv4.dns-priority");
    QList<QString>::append(&v36, &v40);
    QString::QString((QString *)&v41, "50");
    QList<QString>::append(&v36, &v41);
    QString::~QString(&v41);
    QString::~QString(&v40);
    QString::~QString(&v39);
    QString::~QString(&v38);
    QList<QString>::QList(&v41, &v36);
    v21 = a1;
    v31 = tunDevice::execCmd((QListData *)&v41, (QObject *)a1);
    QList<QString>::~QList(&v41, a1);
    if ( !v31 )
    {
      v41 = 2;
      v42 = 0;
      v43 = 0;
      v44 = "default";
      QMessageLogger::critical((QMessageLogger *)&v40);
      v21 = "Unable to setup tunnel DNS servers priority with network manager. Proceed without it.";
      QDebug::operator<<(&v40, "Unable to setup tunnel DNS servers priority with network manager. Proceed without it.");
      QDebug::~QDebug((QDebug *)&v40);
    }
    v41 = (__int64)QListData::shared_null;
    v22 = v36;
    v36 = QListData::shared_null;
    v40 = v22;
    QList<QString>::~QList(&v40, v21);
    QList<QString>::~QList(&v41, v21);
    QList<QString>::append(&v36, &tunDevice::mNetworkManagerConsolePath);
    QString::QString((QString *)&v40, "connection");
    QList<QString>::append(&v36, &v40);
    QString::QString((QString *)&v41, "modify");
    QList<QString>::append(&v36, &v41);
    QList<QString>::append(&v36, a1 + 56);
    QString::~QString(&v41);
    QString::~QString(&v40);
    QList<QString>::detach(&v35);
    v23 = (__int64)&v35[2 * v35[2] + 4];
    QList<QString>::detach(&v35);
    v24 = (int)v35[3];
    v32 = &v35[2 * v24 + 4];
    if ( (_DWORD *)v23 != v32 )
    {
      do
      {
        while ( 1 )
        {
          v41 = QString::fromAscii_helper((QString *)"+ipv4.dns", (const char *)9, v24);
          QList<QString>::append(&v36, &v41);
          QList<QString>::append(&v36, v23);
          v26 = v41;
          if ( !*(_DWORD *)v41 )
            break;
          if ( *(_DWORD *)v41 != -1 )
          {
            v25 = _InterlockedSub((volatile signed __int32 *)v41, 1u);
            v26 = v41;
            if ( !v25 )
              break;
          }
          v23 += 8;
          if ( v32 == (_DWORD *)v23 )
            goto LABEL_38;
        }
        v23 += 8;
        QArrayData::deallocate(v26, 2, 8);
      }
      while ( v32 != (_DWORD *)v23 );
    }
LABEL_38:
    QList<QString>::QList(&v38, a5);
    if ( *(_DWORD *)(*(_QWORD *)a4 + 4LL) )
      QList<QString>::append(&v38, a4);
    if ( *(_DWORD *)(v38 + 12) != *(_DWORD *)(v38 + 8) )
    {
      QString::QString((QString *)&v39, "+ipv4.dns-search");
      QList<QString>::append(&v36, &v39);
      QString::QString((QString *)&v41, ",");
      QtPrivate::QStringList_join((QString *)&v40);
      QList<QString>::append(&v36, &v40);
      QString::~QString(&v40);
      QString::~QString(&v41);
      QString::~QString(&v39);
    }
    QList<QString>::QList(&v41, &v36);
    v11 = (QtPrivate::RefCount **)a1;
    v13 = tunDevice::execCmd((QListData *)&v41, (QObject *)a1);
    QList<QString>::~QList(&v41, a1);
    if ( !(_BYTE)v13 )
    {
      QList<QString>::~QList(&v38, a1);
      goto LABEL_19;
    }
    QList<QString>::~QList(&v38, a1);
  }
  else if ( *(_DWORD *)(tunDevice::mResolvConfPath + 4LL) )
  {
    v37 = (QtPrivate::RefCount *)&QArrayData::shared_null;
    QTextStream::QTextStream(&v41, &v37, 3);
    QList<QString>::detach(&v35);
    v15 = (__int64)&v35[2 * v35[2] + 4];
    QList<QString>::detach(&v35);
    for ( i = (__int64)&v35[2 * v35[3] + 4]; i != v15; v15 += 8 )
    {
      v17 = QTextStream::operator<<(&v41, "nameserver ");
      v18 = QTextStream::operator<<(v17, v15);
      QTextStream::operator<<(v18, 10);
    }
    if ( *(_DWORD *)(*(_QWORD *)a4 + 4LL) )
    {
      v27 = QTextStream::operator<<(&v41, "domain ");
      v28 = QTextStream::operator<<(v27, a4);
      QTextStream::operator<<(v28, 10);
    }
    if ( *((_DWORD *)*a5 + 3) != *((_DWORD *)*a5 + 2) )
    {
      v19 = QTextStream::operator<<(&v41, "search ");
      LOWORD(v39) = 32;
      QtPrivate::QStringList_join((QString *)&v40);
      v20 = QTextStream::operator<<(v19, &v40);
      QTextStream::operator<<(v20, 10);
      QString::~QString(&v40);
    }
    QList<QString>::append(&v36, &tunDevice::mResolvConfPath);
    QString::QString((QString *)&v38, "-a");
    QList<QString>::append(&v36, &v38);
    QString::QString((QString *)&v40, "%1.ngate");
    QString::arg(&v39, &v40, a1 + 64, 0, 32);
    QList<QString>::append(&v36, &v39);
    QString::~QString(&v39);
    QString::~QString(&v40);
    QString::~QString(&v38);
    v39 = v37;
    QtPrivate::RefCount::ref(v37);
    QList<QString>::QList(&v40, &v36);
    v11 = &v39;
    v13 = tunDevice::execCmdWithInput((QListData *)&v40, &v39, (QObject *)a1);
    QList<QString>::~QList(&v40, &v39);
    QString::~QString(&v39);
    if ( !(_BYTE)v13 )
    {
      QTextStream::~QTextStream((QTextStream *)&v41);
      QString::~QString(&v37);
      goto LABEL_19;
    }
    QTextStream::~QTextStream((QTextStream *)&v41);
    QString::~QString(&v37);
  }
  else
  {
    v41 = 2;
    v42 = 0;
    v44 = "default";
    v43 = 0;
    QMessageLogger::critical((QMessageLogger *)&v40);
    QDebug::operator<<(&v40, "Nor nmcli, nor resolvconf wasn't found. DNS options unconfigured.");
    QDebug::~QDebug((QDebug *)&v40);
  }
  if ( *((_QWORD *)a1 + 281) != *a2 )
  {
    QList<QHostAddress>::QList(&v40, a2);
    v10 = *((_DWORD **)a1 + 281);
    *((_QWORD *)a1 + 281) = v40;
    v40 = v10;
    QList<QHostAddress>::~QList(&v40);
  }
  QString::operator=(a1 + 2256, a4);
  v11 = a5;
  if ( *((QtPrivate::RefCount **)a1 + 283) == *a5 )
  {
    v13 = 1;
  }
  else
  {
    QList<QString>::QList(&v41, a5);
    v12 = *((volatile signed __int32 **)a1 + 283);
    v13 = 1;
    *((_QWORD *)a1 + 283) = v41;
    v41 = (__int64)v12;
    QList<QString>::~QList(&v41, a5);
  }
LABEL_19:
  QList<QString>::~QList(&v35, v11);
  QList<QString>::~QList(&v36, v11);
  return v13;
}
