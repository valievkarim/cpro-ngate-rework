// EA 0x4e0e70 _ZN9tunDevice9bringDownEv
__int64 __fastcall tunDevice::bringDown(tunDevice *this)
{
  const char *v1; // rsi
  unsigned int v2; // r12d
  int v4; // edx
  int v5; // edx
  _DWORD *v6; // [rsp+0h] [rbp-58h] BYREF
  __int64 v7; // [rsp+8h] [rbp-50h] BYREF
  _QWORD v8[9]; // [rsp+10h] [rbp-48h] BYREF

  v1 = (const char *)&tunDevice::mNetworkManagerConsolePath;
  v6 = QListData::shared_null;
  if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
  {
    QList<QString>::append(&v6, &tunDevice::mNetworkManagerConsolePath);
    v7 = QString::fromAscii_helper((QString *)"connection", (const char *)0xA, v4);
    QList<QString>::append(&v6, &v7);
    v8[0] = QString::fromAscii_helper((QString *)"down", (const char *)4, v5);
    QList<QString>::append(&v6, v8);
    QList<QString>::append(&v6, (char *)this + 56);
    QString::~QString(v8);
    QString::~QString(&v7);
    QList<QString>::QList(v8, &v6);
    v1 = (const char *)this;
    v2 = tunDevice::execCmd((QListData *)v8, this);
    QList<QString>::~QList(v8, this);
  }
  else
  {
    v2 = 1;
    if ( !*(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
    {
      v8[0] = 2;
      v8[1] = 0;
      v8[2] = 0;
      v8[3] = "default";
      QMessageLogger::critical((QMessageLogger *)&v7);
      v1 = "nmlci wasn't found. Tunnel interface can't go down.";
      QDebug::operator<<(&v7, "nmlci wasn't found. Tunnel interface can't go down.");
      v2 = 0;
      QDebug::~QDebug((QDebug *)&v7);
    }
  }
  QList<QString>::~QList(&v6, v1);
  return v2;
}
