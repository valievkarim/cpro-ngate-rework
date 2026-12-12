// EA 0x4e3670 _ZNK9tunDevice10metaObjectEv
_UNKNOWN ***__fastcall tunDevice::metaObject(tunDevice *this)
{
  QObjectData *v1; // rdi

  v1 = *((QObjectData **)this + 1);
  if ( *((_QWORD *)v1 + 5) )
    return (_UNKNOWN ***)QObjectData::dynamicMetaObject(v1);
  else
    return &tunDevice::staticMetaObject;
}
