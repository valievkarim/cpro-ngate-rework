// EA 0x51f4c0 dynamicTunnelConfig::getTunnelDNSes(void)
dynamicTunnelConfig *__fastcall dynamicTunnelConfig::getTunnelDNSes(dynamicTunnelConfig *this, __int64 a2, int a3)
{
  __int64 v4; // rdx
  volatile signed __int32 *v5; // rdi
  signed __int32 v6; // et0
  int i; // ebx
  signed __int32 v8; // et0
  volatile signed __int32 *v9; // rdi
  volatile signed __int32 *v10; // rdx
  volatile signed __int32 *v12; // [rsp+8h] [rbp-80h] BYREF
  _BYTE v13[16]; // [rsp+10h] [rbp-78h] BYREF
  volatile signed __int32 *v14[2]; // [rsp+20h] [rbp-68h] BYREF
  _QWORD v15[11]; // [rsp+30h] [rbp-58h] BYREF

  *(_QWORD *)this = QListData::shared_null;
  v14[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"DNSs", (const char *)4, a3);
  v15[0] = QJsonObject::operator[](a2, v14);
  v15[1] = v4;
  QJsonValueRef::toArray((QJsonValueRef *)v13);
  v5 = v14[0];
  if ( !*v14[0] || *v14[0] != -1 && (v6 = _InterlockedSub(v14[0], 1u), v5 = v14[0], !v6) )
    QArrayData::deallocate(v5, 2, 8);
  for ( i = 0; i < (int)QJsonArray::size((QJsonArray *)v13); ++i )
  {
    v14[0] = (volatile signed __int32 *)QJsonArray::operator[](v13, (unsigned int)i);
    v14[1] = v10;
    QJsonValueRef::toValue((QJsonValueRef *)v15);
    QJsonValue::toString((QJsonValue *)&v12);
    QJsonValue::~QJsonValue((QJsonValue *)v15);
    QHostAddress::QHostAddress((QHostAddress *)v15, (const QString *)&v12);
    QList<QHostAddress>::append(this, v15);
    QHostAddress::~QHostAddress((QHostAddress *)v15);
    v9 = v12;
    if ( *v12 )
    {
      if ( *v12 == -1 )
        continue;
      v8 = _InterlockedSub(v12, 1u);
      v9 = v12;
      if ( v8 )
        continue;
    }
    QArrayData::deallocate(v9, 2, 8);
  }
  QJsonArray::~QJsonArray((QJsonArray *)v13);
  return this;
}
