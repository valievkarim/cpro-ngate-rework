// EA 0x51f650 _ZN13gatewayConfig19getGatewayAddressesEv
void **__fastcall gatewayConfig::getGatewayAddresses(void **this, __int64 a2, int a3)
{
  __int64 v4; // rdx
  unsigned int v5; // eax
  __int64 v6; // rbx
  unsigned int v7; // eax
  __int16 *v8; // rdi
  unsigned int v9; // ebx
  unsigned int v10; // ecx
  void **v11; // rbp
  void **v12; // rsi
  char v13; // al
  volatile signed __int32 *v14; // rdi
  signed __int32 v15; // et0
  __int64 Node; // rcx
  void *v18; // rax
  void *v19; // rbx
  volatile signed __int32 *v20; // rdx
  unsigned int v21; // ecx
  void **v22; // rsi
  char v23; // al
  __int64 v24; // [rsp+8h] [rbp-A0h]
  __int64 v25; // [rsp+18h] [rbp-90h]
  char v26[8]; // [rsp+28h] [rbp-80h] BYREF
  volatile signed __int32 *v27; // [rsp+30h] [rbp-78h] BYREF
  int v28; // [rsp+38h] [rbp-70h]
  _BYTE v29[16]; // [rsp+40h] [rbp-68h] BYREF
  _QWORD v30[11]; // [rsp+50h] [rbp-58h] BYREF

  *this = &QHashData::shared_null;
  v27 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"GateAddresses", (const char *)0xD, a3);
  v30[0] = QJsonObject::operator[](a2 + 8, &v27);
  v30[1] = v4;
  QJsonValueRef::toArray((QJsonValueRef *)v29);
  QString::~QString(&v27);
  QJsonArray::detach2((QJsonArray *)v29, 0);
  QJsonArray::detach2((QJsonArray *)v29, 0);
  v5 = QJsonArray::size((QJsonArray *)v29);
  v24 = 0;
  v25 = v5;
  if ( v5 )
  {
    do
    {
      v27 = (volatile signed __int32 *)v29;
      v28 = 2 * v24;
      QJsonValueRef::toValue((QJsonValueRef *)v30);
      QJsonValue::toString((QJsonValue *)&v27);
      QHostAddress::QHostAddress((QHostAddress *)v26, (const QString *)&v27);
      v6 = (__int64)*this;
      if ( *((_DWORD *)*this + 4) > 1u )
      {
        v6 = QHashData::detach_helper(
               *this,
               QHash<QHostAddress,QHashDummyValue>::duplicateNode,
               QHash<QHostAddress,QHashDummyValue>::deleteNode2,
               24,
               8);
        v20 = (volatile signed __int32 *)((char *)*this + 16);
        if ( !*v20 || *v20 != -1 && !_InterlockedSub(v20, 1u) )
          QHashData::free_helper(*this);
        *this = (void *)v6;
      }
      v7 = qHash((const QHostAddress *)v26, *(_DWORD *)(v6 + 36));
      v8 = (__int16 *)*this;
      v9 = v7;
      v10 = *((_DWORD *)*this + 8);
      if ( v10 )
      {
        v11 = (void **)(*((_QWORD *)v8 + 1) + 8LL * (v7 % v10));
        v12 = (void **)*v11;
        if ( *v11 == v8 )
          goto LABEL_17;
        while ( 1 )
        {
          if ( v9 == *((_DWORD *)v12 + 2) )
          {
            v13 = QHostAddress::operator==(v26, v12 + 2);
            v12 = (void **)*v11;
            v8 = (__int16 *)*this;
            if ( v13 )
              break;
          }
          v11 = v12;
          v12 = (void **)*v12;
          if ( v12 == (void **)v8 )
            goto LABEL_16;
        }
        if ( v12 != (void **)v8 )
          goto LABEL_10;
      }
      else
      {
        v11 = this;
      }
LABEL_16:
      v10 = *((_DWORD *)v8 + 8);
LABEL_17:
      if ( *((_DWORD *)v8 + 5) >= (signed int)v10 )
      {
        QHashData::rehash((QHashData *)v8, v8[15] + 1);
        v8 = (__int16 *)*this;
        v21 = *((_DWORD *)*this + 8);
        if ( v21 )
        {
          v11 = (void **)(*((_QWORD *)v8 + 1) + 8LL * (v9 % v21));
          v22 = (void **)*v11;
          if ( v8 != *v11 )
          {
            do
            {
              if ( v9 == *((_DWORD *)v22 + 2) )
              {
                v23 = QHostAddress::operator==(v26, v22 + 2);
                v8 = (__int16 *)*this;
                if ( v23 )
                  break;
                v22 = (void **)*v11;
              }
              v11 = v22;
              v22 = (void **)*v22;
            }
            while ( v22 != (void **)v8 );
          }
        }
        else
        {
          v11 = this;
        }
      }
      Node = QHashData::allocateNode((QHashData *)v8, 8);
      v18 = *v11;
      *(_DWORD *)(Node + 8) = v9;
      v19 = (void *)Node;
      *(_QWORD *)Node = v18;
      QHostAddress::QHostAddress((QHostAddress *)(Node + 16), (const QHostAddress *)v26);
      *v11 = v19;
      ++*((_DWORD *)*this + 5);
LABEL_10:
      QHostAddress::~QHostAddress((QHostAddress *)v26);
      v14 = v27;
      if ( !*v27 || *v27 != -1 && (v15 = _InterlockedSub(v27, 1u), v14 = v27, !v15) )
        QArrayData::deallocate(v14, 2, 8);
      QJsonValue::~QJsonValue((QJsonValue *)v30);
      ++v24;
    }
    while ( v25 != v24 );
  }
  QJsonArray::~QJsonArray((QJsonArray *)v29);
  return this;
}
