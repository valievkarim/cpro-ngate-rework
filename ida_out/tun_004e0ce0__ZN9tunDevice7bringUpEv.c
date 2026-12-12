// EA 0x4e0ce0 _ZN9tunDevice7bringUpEv
__int64 __fastcall tunDevice::bringUp(tunDevice *this)
{
  const char *v1; // rsi
  unsigned int v2; // r13d
  int v4; // edx
  int v5; // edx
  _DWORD *v6; // [rsp+0h] [rbp-58h] BYREF
  __int64 v7; // [rsp+8h] [rbp-50h] BYREF
  _QWORD v8[9]; // [rsp+10h] [rbp-48h] BYREF

  v1 = (const char *)&tunDevice::mNetworkManagerConsolePath;
  v6 = QListData::shared_null;
  if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
  {
    if ( *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
    {
      QList<QString>::append(&v6, &tunDevice::mNetworkManagerConsolePath);
      v7 = QString::fromAscii_helper((QString *)"connection", (const char *)0xA, v4);
      QList<QString>::append(&v6, &v7);
      v8[0] = QString::fromAscii_helper((QString *)"up", (const char *)2, v5);
      QList<QString>::append(&v6, v8);
      QList<QString>::append(&v6, (char *)this + 56);
      QString::~QString(v8);
      QString::~QString(&v7);
      QList<QString>::QList(v8, &v6);
      v1 = (const char *)this;
      v2 = tunDevice::execCmd((QListData *)v8, this);
      QList<QString>::~QList(v8, this);
      goto LABEL_6;
    }
  }
  else if ( *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
  {
    v2 = 1;
    goto LABEL_6;
  }
  v8[0] = 2;
  v8[1] = 0;
  v8[2] = 0;
  v8[3] = "default";
  QMessageLogger::critical((QMessageLogger *)&v7);
  v1 = "nmlci wasn't found. Tunnel interface can't go up.";
  QDebug::operator<<(&v7, "nmlci wasn't found. Tunnel interface can't go up.");
  v2 = 0;
  QDebug::~QDebug((QDebug *)&v7);
LABEL_6:
  QList<QString>::~QList(&v6, v1);
  return v2;
}
