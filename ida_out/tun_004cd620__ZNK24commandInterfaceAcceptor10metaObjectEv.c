// EA 0x4cd620 _ZNK24commandInterfaceAcceptor10metaObjectEv
_UNKNOWN **__fastcall commandInterfaceAcceptor::metaObject(commandInterfaceAcceptor *this)
{
  QObjectData *v1; // rdi

  v1 = *((QObjectData **)this + 1);
  if ( *((_QWORD *)v1 + 5) )
    return (_UNKNOWN **)QObjectData::dynamicMetaObject(v1);
  else
    return &commandInterfaceAcceptor::staticMetaObject;
}
