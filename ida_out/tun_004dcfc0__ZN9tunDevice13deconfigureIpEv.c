// EA 0x4dcfc0 _ZN9tunDevice13deconfigureIpEv
__int64 __fastcall tunDevice::deconfigureIp(tunDevice *this)
{
  unsigned int isNull; // r15d
  tunDevice *v2; // rsi
  const char *v3; // rsi
  char *v5; // rbx
  QMapNodeBase *v6; // r12
  QMapNodeBase *v7; // rbp
  _QWORD *v8; // r15
  char v9; // r10
  QMapNodeBase *v10; // rax
  volatile signed __int32 *v11; // rdi
  QMapDataBase *v12; // rbp
  volatile signed __int32 *v13; // rdi
  _DWORD *v14; // rax
  int v15; // edx
  int v16; // edx
  int v17; // edx
  int v18; // edx
  char v19; // bl
  QHostAddress *v21; // [rsp+10h] [rbp-B8h]
  _DWORD *v22; // [rsp+38h] [rbp-90h] BYREF
  char v23[8]; // [rsp+40h] [rbp-88h] BYREF
  char v24[8]; // [rsp+48h] [rbp-80h] BYREF
  char v25[8]; // [rsp+50h] [rbp-78h] BYREF
  __int64 v26; // [rsp+58h] [rbp-70h] BYREF
  __int64 v27; // [rsp+60h] [rbp-68h] BYREF
  __int64 v28; // [rsp+68h] [rbp-60h] BYREF
  _QWORD v29[11]; // [rsp+70h] [rbp-58h] BYREF

  v21 = (tunDevice *)((char *)this + 2192);
  isNull = QHostAddress::isNull((tunDevice *)((char *)this + 2192));
  if ( !(_BYTE)isNull )
  {
    v2 = (tunDevice *)&tunDevice::mNetworkManagerConsolePath;
    v22 = QListData::shared_null;
    if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
    {
      QList<QString>::append(&v22, &tunDevice::mNetworkManagerConsolePath);
      QString::QString((QString *)&v28, "connection");
      QList<QString>::append(&v22, &v28);
      QString::QString((QString *)v29, "del");
      QList<QString>::append(&v22, v29);
      QList<QString>::append(&v22, (char *)this + 56);
      v5 = (char *)this + 64;
      QString::~QString(v29);
      QString::~QString(&v28);
      if ( *tunDevice::mNetworkManagerDeviceToConnection > 1u )
        QMap<QString,QString>::detach_helper(&tunDevice::mNetworkManagerDeviceToConnection);
LABEL_12:
      v6 = *((QMapNodeBase **)tunDevice::mNetworkManagerDeviceToConnection + 2);
      if ( !v6 )
        goto LABEL_6;
      v7 = nullptr;
      while ( 1 )
      {
        v8 = (_QWORD *)((char *)v6 + 24);
        v9 = operator<((char *)v6 + 24, v5);
        v10 = *((QMapNodeBase **)v6 + 1);
        if ( v9 )
        {
          if ( !*((_QWORD *)v6 + 2) )
          {
            if ( !v7 )
              goto LABEL_6;
            v6 = v7;
            v8 = (_QWORD *)((char *)v7 + 24);
LABEL_22:
            if ( !(unsigned __int8)operator<(v5, v8) )
            {
              v11 = *((volatile signed __int32 **)v6 + 3);
              v12 = (QMapDataBase *)tunDevice::mNetworkManagerDeviceToConnection;
              if ( *v11 )
              {
                if ( *v11 == -1 || _InterlockedSub(v11, 1u) )
                {
LABEL_26:
                  v13 = *((volatile signed __int32 **)v6 + 4);
                  if ( *v13 )
                  {
                    if ( *v13 == -1 || _InterlockedSub(v13, 1u) )
                    {
LABEL_29:
                      QMapDataBase::freeNodeAndRebalance(v12, v6);
                      goto LABEL_12;
                    }
                    v13 = *((volatile signed __int32 **)v6 + 4);
                  }
                  QArrayData::deallocate(v13, 2, 8);
                  goto LABEL_29;
                }
                v11 = *((volatile signed __int32 **)v6 + 3);
              }
              QArrayData::deallocate(v11, 2, 8);
              goto LABEL_26;
            }
LABEL_6:
            QList<QString>::QList(v29, &v22);
            v3 = (const char *)this;
            isNull = tunDevice::execCmd((QListData *)v29, this);
            QList<QString>::~QList(v29, this);
LABEL_7:
            *((_BYTE *)this + 2221) = 0;
            QHostAddress::clear(v21);
            QHostAddress::clear((tunDevice *)((char *)this + 2200));
            QHostAddress::clear((tunDevice *)((char *)this + 2208));
            goto LABEL_8;
          }
          v10 = *((QMapNodeBase **)v6 + 2);
        }
        else
        {
          if ( !v10 )
            goto LABEL_22;
          v7 = v6;
        }
        v6 = v10;
      }
    }
    if ( *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
    {
      isNull = QHostAddress::isNull(v21);
      if ( !(_BYTE)isNull )
      {
        QList<QString>::append(&v22, &tunDevice::mIpRoute2Path);
        QString::QString((QString *)v23, "addr");
        QList<QString>::append(&v22, v23);
        QString::QString((QString *)v24, "del");
        QList<QString>::append(&v22, v24);
        QString::QString((QString *)v25, "dev");
        QList<QString>::append(&v22, v25);
        QList<QString>::append(&v22, (char *)this + 64);
        QString::QString((QString *)&v26, "local");
        QList<QString>::append(&v22, &v26);
        QHostAddress::toString((QHostAddress *)&v27);
        QList<QString>::append(&v22, &v27);
        QString::QString((QString *)&v28, "peer");
        QList<QString>::append(&v22, &v28);
        QHostAddress::toString((QHostAddress *)v29);
        QList<QString>::append(&v22, v29);
        QString::~QString(v29);
        QString::~QString(&v28);
        QString::~QString(&v27);
        QString::~QString(&v26);
        QString::~QString(v25);
        QString::~QString(v24);
        QString::~QString(v23);
        QList<QString>::QList(v29, &v22);
        v2 = this;
        isNull = tunDevice::execCmd((QListData *)v29, this);
        QList<QString>::~QList(v29, this);
      }
      v29[0] = QListData::shared_null;
      v14 = v22;
      v22 = QListData::shared_null;
      v28 = (__int64)v14;
      QList<QString>::~QList(&v28, v2);
      QList<QString>::~QList(v29, v2);
      QList<QString>::append(&v22, &tunDevice::mIpRoute2Path);
      v26 = QString::fromAscii_helper((QString *)"link", (const char *)4, v15);
      QList<QString>::append(&v22, &v26);
      v27 = QString::fromAscii_helper((QString *)"set", (const char *)3, v16);
      QList<QString>::append(&v22, &v27);
      v28 = QString::fromAscii_helper((QString *)"dev", (const char *)3, v17);
      QList<QString>::append(&v22, &v28);
      QList<QString>::append(&v22, (char *)this + 64);
      v29[0] = QString::fromAscii_helper((QString *)"down", (const char *)4, v18);
      QList<QString>::append(&v22, v29);
      QString::~QString(v29);
      QString::~QString(&v28);
      QString::~QString(&v27);
      QString::~QString(&v26);
      QList<QString>::QList(v29, &v22);
      v3 = (const char *)this;
      v19 = tunDevice::execCmd((QListData *)v29, this);
      QList<QString>::~QList(v29, this);
      if ( !v19 )
        isNull = 0;
      goto LABEL_7;
    }
    v29[0] = 2;
    v29[1] = 0;
    v29[2] = 0;
    v29[3] = "default";
    QMessageLogger::critical((QMessageLogger *)&v28);
    v3 = "nmlci and iproute2 wasn't found. Tunnel interface wasn't deconfigured.";
    QDebug::operator<<(&v28, "nmlci and iproute2 wasn't found. Tunnel interface wasn't deconfigured.");
    QDebug::~QDebug((QDebug *)&v28);
LABEL_8:
    QList<QString>::~QList(&v22, v3);
  }
  return isNull;
}
