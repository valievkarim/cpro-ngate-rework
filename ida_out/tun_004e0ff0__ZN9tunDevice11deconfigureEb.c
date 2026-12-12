// EA 0x4e0ff0 _ZN9tunDevice11deconfigureEb
__int64 __fastcall tunDevice::deconfigure(tunDevice *this, const char *a2)
{
  char v2; // bl
  __int64 v3; // r12
  int v4; // edx
  volatile signed __int32 *v5; // rdi
  signed __int32 v6; // et0
  __int64 result; // rax
  char v8; // bp
  volatile signed __int32 *v9; // [rsp+8h] [rbp-50h] BYREF
  __int64 v10; // [rsp+10h] [rbp-48h] BYREF
  __int64 v11; // [rsp+18h] [rbp-40h]
  __int64 v12; // [rsp+20h] [rbp-38h]
  char *v13; // [rsp+28h] [rbp-30h]

  if ( *(_DWORD *)(*((_QWORD *)this + 6) + 4LL) )
    goto LABEL_14;
  if ( (_BYTE)a2 )
  {
    v2 = 0;
    if ( !(unsigned __int8)tunDevice::deconfigureDNSes(this) )
      goto LABEL_5;
  }
  else
  {
    v2 = *((_BYTE *)this + 2272);
    if ( !v2 )
    {
      if ( (unsigned __int8)tunDevice::deconfigureDNSes(this) )
        goto LABEL_6;
      goto LABEL_5;
    }
    v8 = (char)a2;
    if ( !(unsigned __int8)tunDevice::bringDown(this) )
    {
      v10 = 2;
      v11 = 0;
      v13 = "default";
      v12 = 0;
      QMessageLogger::critical((QMessageLogger *)&v9);
      a2 = "Interface can't be brought down";
      *((_BYTE *)v9 + 32) = 0;
      QDebug::operator<<(&v9, "Interface can't be brought down");
      v8 = v2;
      QDebug::~QDebug((QDebug *)&v9);
    }
    *((_BYTE *)this + 2272) = 0;
    v2 = v8;
    if ( !(unsigned __int8)tunDevice::deconfigureDNSes(this) )
    {
LABEL_5:
      v10 = 2;
      v11 = 0;
      v13 = "default";
      v12 = 0;
      QMessageLogger::critical((QMessageLogger *)&v9);
      a2 = "DNS deconfiguration failed";
      *((_BYTE *)v9 + 32) = 0;
      QDebug::operator<<(&v9, "DNS deconfiguration failed");
      v2 = 1;
      QDebug::~QDebug((QDebug *)&v9);
    }
  }
LABEL_6:
  if ( !(unsigned __int8)tunDevice::deconfigureRoutes(this, (__int64)a2) )
  {
    v10 = 2;
    v11 = 0;
    v12 = 0;
    v13 = "default";
    QMessageLogger::critical((QMessageLogger *)&v9);
    *((_BYTE *)v9 + 32) = 0;
    QDebug::operator<<(&v9, "Route deconfiguration failed");
    QDebug::~QDebug((QDebug *)&v9);
    if ( (unsigned __int8)tunDevice::deconfigureIp(this) )
      goto LABEL_8;
    goto LABEL_17;
  }
  if ( (unsigned __int8)tunDevice::deconfigureIp(this) )
  {
    if ( v2 )
      goto LABEL_8;
LABEL_14:
    result = operator new(0x18u);
    *(_WORD *)(result + 8) = 257;
    *(_QWORD *)(result + 16) = &QMapDataBase::shared_null;
    *(_QWORD *)result = off_CBCB40;
    return result;
  }
LABEL_17:
  v10 = 2;
  v11 = 0;
  v12 = 0;
  v13 = "default";
  QMessageLogger::critical((QMessageLogger *)&v9);
  *((_BYTE *)v9 + 32) = 0;
  QDebug::operator<<(&v9, "Interface deconfiguration failed");
  QDebug::~QDebug((QDebug *)&v9);
LABEL_8:
  v3 = operator new(0x18u);
  *(_QWORD *)(v3 + 16) = &QMapDataBase::shared_null;
  *(_QWORD *)v3 = off_CBCB40;
  *(_WORD *)(v3 + 8) = 513;
  QVariant::QVariant((QVariant *)&v10, "Tunnel interface deconfiguration failed");
  v9 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"ErrorInfo", (const char *)9, v4);
  QMap<QString,QVariant>::insert(v3 + 16, &v9, &v10);
  v5 = v9;
  if ( !*v9 || *v9 != -1 && (v6 = _InterlockedSub(v9, 1u), v5 = v9, !v6) )
    QArrayData::deallocate(v5, 2, 8);
  QVariant::~QVariant((QVariant *)&v10);
  return v3;
}
