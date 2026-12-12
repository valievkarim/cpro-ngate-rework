// EA 0x4dc350 _ZN9tunDevice11configureIpER5tunIPttb
__int64 __fastcall tunDevice::configureIp(__int64 a1, char *a2, unsigned __int16 a3, int a4, char a5)
{
  int v5; // ebx
  int v6; // eax
  int v7; // edx
  __int64 v8; // rsi
  __int64 v9; // r9
  __int64 v10; // rcx
  __int64 v11; // rdx
  __int64 v12; // rdx
  __int64 v13; // rax
  __int64 v14; // rax
  bool v15; // cc
  __int64 v16; // r12
  __int64 v17; // rax
  __int64 v18; // r12
  __int64 v19; // rax
  const char *v20; // rsi
  _DWORD *v22; // rax
  unsigned __int8 v23; // bl
  __int64 v24; // rax
  _DWORD *v25; // rax
  unsigned __int8 isNull; // [rsp+10h] [rbp-1A8h]
  char *v28; // [rsp+28h] [rbp-190h]
  char v29; // [rsp+30h] [rbp-188h]
  char v31; // [rsp+48h] [rbp-170h]
  __int64 v32; // [rsp+54h] [rbp-164h]
  __int64 v34; // [rsp+68h] [rbp-150h]
  char v35[8]; // [rsp+A8h] [rbp-110h] BYREF
  char v36[8]; // [rsp+B0h] [rbp-108h] BYREF
  _DWORD *v37; // [rsp+B8h] [rbp-100h] BYREF
  char v38[8]; // [rsp+C0h] [rbp-F8h] BYREF
  char v39[8]; // [rsp+C8h] [rbp-F0h] BYREF
  char v40[8]; // [rsp+D0h] [rbp-E8h] BYREF
  char v41[8]; // [rsp+D8h] [rbp-E0h] BYREF
  char v42[8]; // [rsp+E0h] [rbp-D8h] BYREF
  char v43[8]; // [rsp+E8h] [rbp-D0h] BYREF
  char v44[8]; // [rsp+F0h] [rbp-C8h] BYREF
  __int64 v45; // [rsp+F8h] [rbp-C0h] BYREF
  __int64 v46; // [rsp+100h] [rbp-B8h] BYREF
  __int64 v47; // [rsp+108h] [rbp-B0h] BYREF
  char v48[8]; // [rsp+110h] [rbp-A8h] BYREF
  unsigned int v49; // [rsp+118h] [rbp-A0h]
  __m128i v50; // [rsp+120h] [rbp-98h] BYREF
  __int64 v51; // [rsp+130h] [rbp-88h]
  _QWORD v52[4]; // [rsp+140h] [rbp-78h] BYREF
  __int64 v53; // [rsp+160h] [rbp-58h] BYREF
  __int64 v54; // [rsp+168h] [rbp-50h]
  __int64 v55; // [rsp+170h] [rbp-48h]
  char *v56; // [rsp+178h] [rbp-40h]

  HIDWORD(v32) = a4;
  WORD1(v32) = a3;
  v37 = QListData::shared_null;
  v5 = QHostAddress::toIPv4Address((QHostAddress *)a2);
  v28 = a2 + 8;
  v6 = QHostAddress::toIPv4Address((QHostAddress *)(a2 + 8));
  QHostAddress::QHostAddress((QHostAddress *)v36, v6 & v5);
  v45 = QString::fromAscii_helper((QString *)"%1/%2", (const char *)5, v7);
  QHostAddress::toString((QHostAddress *)&v46);
  QHostAddress::toString((QHostAddress *)&v47);
  v8 = *(int *)(v45 + 4);
  v9 = *(_QWORD *)(v45 + 16) + v45;
  v10 = *(int *)(v46 + 4);
  v11 = *(_QWORD *)(v46 + 16) + v46;
  LOBYTE(v53) = 2;
  v55 = v11;
  v54 = v10;
  v12 = *(int *)(v47 + 4);
  v13 = *(_QWORD *)(v47 + 16) + v47;
  LOBYTE(v52[0]) = 2;
  v52[1] = v12;
  v52[2] = v13;
  v51 = 0;
  v50 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v52, (__m128i)(unsigned __int64)&v53);
  QtPrivate::argToQString(v44, v8, v9, 2, &v50);
  QHostAddress::parseSubnet((QHostAddress *)v48, (const QString *)v44);
  QString::~QString(v44);
  QString::~QString(&v47);
  QString::~QString(&v46);
  QString::~QString(&v45);
  isNull = QHostAddress::isNull((QHostAddress *)v48);
  if ( !isNull && v49 <= 0x20 )
  {
    QString::QString((QString *)v52, "%1/%2");
    QHostAddress::toString((QHostAddress *)&v53);
    QString::arg(&v50, v52, &v53, 0, 32);
    QString::arg(v35, &v50, (int)v49, 0, 10, 32);
    QString::~QString(&v50);
    QString::~QString(&v53);
    QString::~QString(v52);
    if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
    {
      if ( *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
      {
        QList<QString>::append(&v37, &tunDevice::mIpRoute2Path);
        QString::QString((QString *)&v46, "link");
        QList<QString>::append(&v37, &v46);
        QString::QString((QString *)&v47, "set");
        QList<QString>::append(&v37, &v47);
        QString::QString((QString *)&v50, "dev");
        QList<QString>::append(&v37, &v50);
        v34 = a1 + 64;
        QList<QString>::append(&v37, a1 + 64);
        QString::QString((QString *)v52, "mtu");
        QList<QString>::append(&v37, v52);
        QString::number((QString *)&v53, a3, 10);
        QList<QString>::append(&v37, &v53);
        QString::~QString(&v53);
        QString::~QString(v52);
        QString::~QString(&v50);
        QString::~QString(&v47);
        QString::~QString(&v46);
        QList<QString>::QList(&v53, &v37);
        v20 = (const char *)a1;
        v31 = tunDevice::execCmd((QListData *)&v53, (QObject *)a1);
        QList<QString>::~QList(&v53, a1);
        if ( v31 )
        {
          v24 = QMap<QString,QString>::operator[](v34);
          QString::operator=(v24, a1 + 56);
          v25 = v37;
          v53 = (__int64)QListData::shared_null;
          v37 = QListData::shared_null;
          v52[0] = v25;
          QList<QString>::~QList(v52, a1 + 56);
          QList<QString>::~QList(&v53, a1 + 56);
          QList<QString>::append(&v37, &tunDevice::mNetworkManagerConsolePath);
          QString::QString((QString *)v38, "connection");
          QList<QString>::append(&v37, v38);
          QString::QString((QString *)v39, "add");
          QList<QString>::append(&v37, v39);
          QString::QString((QString *)v40, "save");
          QList<QString>::append(&v37, v40);
          QString::QString((QString *)v41, "no");
          QList<QString>::append(&v37, v41);
          QString::QString((QString *)v42, "type");
          QList<QString>::append(&v37, v42);
          QString::QString((QString *)v43, "tun");
          QList<QString>::append(&v37, v43);
          QString::QString((QString *)v44, "ifname");
          QList<QString>::append(&v37, v44);
          QList<QString>::append(&v37, v34);
          QString::QString((QString *)&v45, "con-name");
          QList<QString>::append(&v37, &v45);
          QList<QString>::append(&v37, a1 + 56);
          QString::QString((QString *)&v46, "mode");
          QList<QString>::append(&v37, &v46);
          QString::QString((QString *)&v47, "tun");
          QList<QString>::append(&v37, &v47);
          QString::QString((QString *)&v50, "pi");
          QList<QString>::append(&v37, &v50);
          QString::QString((QString *)v52, "no");
          QList<QString>::append(&v37, v52);
          QString::QString((QString *)&v53, "ip4");
          QList<QString>::append(&v37, &v53);
          QList<QString>::append(&v37, v35);
          QString::~QString(&v53);
          QString::~QString(v52);
          QString::~QString(&v50);
          QString::~QString(&v47);
          QString::~QString(&v46);
          QString::~QString(&v45);
          QString::~QString(v44);
          QString::~QString(v43);
          QString::~QString(v42);
          QString::~QString(v41);
          QString::~QString(v40);
          QString::~QString(v39);
          QString::~QString(v38);
LABEL_11:
          QList<QString>::QList(&v53, &v37);
          v20 = (const char *)a1;
          v23 = tunDevice::execCmd((QListData *)&v53, (QObject *)a1);
          QList<QString>::~QList(&v53, a1);
          if ( v23 )
          {
            QHostAddress::operator=(a1 + 2192, a2);
            QHostAddress::operator=(a1 + 2200, v28);
            v20 = a2 + 16;
            QHostAddress::operator=(a1 + 2208, a2 + 16);
            isNull = v23;
            *(_DWORD *)(a1 + 2216) = v32 >> 16;
            *(_BYTE *)(a1 + 2220) = a5;
          }
        }
LABEL_13:
        QString::~QString(v35);
        goto LABEL_6;
      }
    }
    else if ( *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
    {
      QList<QString>::append(&v37, &tunDevice::mIpRoute2Path);
      QString::QString((QString *)&v45, "link");
      QList<QString>::append(&v37, &v45);
      QString::QString((QString *)&v46, "set");
      QList<QString>::append(&v37, &v46);
      QString::QString((QString *)&v47, "dev");
      QList<QString>::append(&v37, &v47);
      QList<QString>::append(&v37, a1 + 64);
      QString::QString((QString *)&v50, "mtu");
      QList<QString>::append(&v37, &v50);
      QString::number((QString *)v52, a3, 10);
      QList<QString>::append(&v37, v52);
      QString::QString((QString *)&v53, "up");
      QList<QString>::append(&v37, &v53);
      QString::~QString(&v53);
      QString::~QString(v52);
      QString::~QString(&v50);
      QString::~QString(&v47);
      QString::~QString(&v46);
      QString::~QString(&v45);
      QList<QString>::QList(&v53, &v37);
      v20 = (const char *)a1;
      v29 = tunDevice::execCmd((QListData *)&v53, (QObject *)a1);
      QList<QString>::~QList(&v53, a1);
      if ( v29 )
      {
        v53 = (__int64)QListData::shared_null;
        v22 = v37;
        v37 = QListData::shared_null;
        v52[0] = v22;
        QList<QString>::~QList(v52, a1);
        QList<QString>::~QList(&v53, a1);
        QList<QString>::append(&v37, &tunDevice::mIpRoute2Path);
        QString::QString((QString *)&v47, "addr");
        QList<QString>::append(&v37, &v47);
        QString::QString((QString *)&v50, "add");
        QList<QString>::append(&v37, &v50);
        QString::QString((QString *)v52, "dev");
        QList<QString>::append(&v37, v52);
        QList<QString>::append(&v37, a1 + 64);
        QString::QString((QString *)&v53, "local");
        QList<QString>::append(&v37, &v53);
        QList<QString>::append(&v37, v35);
        QString::~QString(&v53);
        QString::~QString(v52);
        QString::~QString(&v50);
        QString::~QString(&v47);
        goto LABEL_11;
      }
      goto LABEL_13;
    }
    v53 = 2;
    v56 = "default";
    v54 = 0;
    v55 = 0;
    QMessageLogger::critical((QMessageLogger *)v52);
    v20 = "nmlci and iproute2 wasn't found. Tunnel interface wasn't created/configured.";
    QDebug::operator<<(v52, "nmlci and iproute2 wasn't found. Tunnel interface wasn't created/configured.");
    QDebug::~QDebug((QDebug *)v52);
    goto LABEL_13;
  }
  v53 = 2;
  v54 = 0;
  v55 = 0;
  v56 = "default";
  QMessageLogger::critical((QMessageLogger *)&v47);
  v14 = v47;
  v15 = *(_DWORD *)(v47 + 40) <= 1;
  *(_BYTE *)(v47 + 32) = 0;
  if ( !v15 )
    *(_DWORD *)(v14 + 72) |= 1u;
  v16 = QDebug::operator<<(&v47, "Bad interface address or netmask (");
  QHostAddress::toString((QHostAddress *)&v50);
  v17 = QDebug::operator<<(v16, v50.m128i_i64[0]);
  v18 = QDebug::operator<<(v17, "/");
  QHostAddress::toString((QHostAddress *)v52);
  v19 = QDebug::operator<<(v18, v52[0]);
  v20 = ")";
  QDebug::operator<<(v19, ")");
  QString::~QString(v52);
  QString::~QString(&v50);
  QDebug::~QDebug((QDebug *)&v47);
  isNull = 0;
LABEL_6:
  QHostAddress::~QHostAddress((QHostAddress *)v48);
  QHostAddress::~QHostAddress((QHostAddress *)v36);
  QList<QString>::~QList(&v37, v20);
  return isNull;
}
