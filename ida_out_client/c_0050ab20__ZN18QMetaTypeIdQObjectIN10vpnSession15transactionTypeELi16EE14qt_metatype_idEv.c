// EA 0x50ab20 _ZN18QMetaTypeIdQObjectIN10vpnSession15transactionTypeELi16EE14qt_metatype_idEv
// write access to const memory has been detected, the output may be wrong!
__int64 QMetaTypeIdQObject<vpnSession::transactionType,16>::qt_metatype_id()
{
  const char *v1; // r12
  int v2; // eax
  unsigned int v3; // esi
  QByteArray *v4; // rax
  QByteArray *v5; // rax
  unsigned int v6; // r12d
  _QWORD v7[6]; // [rsp+8h] [rbp-30h] BYREF

  if ( QMetaTypeIdQObject<vpnSession::transactionType,16>::qt_metatype_id(void)::metatype_id )
    return QMetaTypeIdQObject<vpnSession::transactionType,16>::qt_metatype_id(void)::metatype_id;
  v1 = (const char *)QMetaObject::className((QMetaObject *)&vpnSession::staticMetaObject);
  v7[0] = QArrayData::shared_null;
  v2 = strlen(v1);
  v3 = v2 + 17;
  if ( QArrayData::shared_null[0] > 1u || v2 + 18 > (QArrayData::shared_null[2] & 0x7FFFFFFFu) )
  {
    if ( QArrayData::shared_null[1] >= v3 )
      v3 = QArrayData::shared_null[1];
    QByteArray::reallocData(v7, v3 + 1, 1);
  }
  else
  {
    HIBYTE(QArrayData::shared_null[2]) |= 0x80u;
  }
  v4 = (QByteArray *)QByteArray::append((QByteArray *)v7, v1);
  v5 = (QByteArray *)QByteArray::append(v4, "::");
  QByteArray::append(v5, "transactionType");
  v6 = QMetaType::registerNormalizedType(
         v7,
         QtMetaTypePrivate::QMetaTypeFunctionHelper<vpnSession::transactionType,true>::Destruct,
         QtMetaTypePrivate::QMetaTypeFunctionHelper<vpnSession::transactionType,true>::Construct,
         4,
         276,
         &vpnSession::staticMetaObject);
  QMetaTypeIdQObject<vpnSession::transactionType,16>::qt_metatype_id(void)::metatype_id = v6;
  QByteArray::~QByteArray(v7);
  return v6;
}
