// EA 0x4cd640 _ZNK24commandInterfaceInstance10metaObjectEv
_UNKNOWN **__fastcall commandInterfaceInstance::metaObject(commandInterfaceInstance *this)
{
  QObjectData *v1; // rdi

  v1 = *((QObjectData **)this + 1);
  if ( *((_QWORD *)v1 + 5) )
    return (_UNKNOWN **)QObjectData::dynamicMetaObject(v1);
  else
    return &commandInterfaceInstance::staticMetaObject;
}
