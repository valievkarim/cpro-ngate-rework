// EA 0x4ee590 _ZNK26tunnelCommandInterfaceReal10metaObjectEv
_UNKNOWN ***__fastcall tunnelCommandInterfaceReal::metaObject(tunnelCommandInterfaceReal *this)
{
  QObjectData *v1; // rdi

  v1 = *((QObjectData **)this + 1);
  if ( *((_QWORD *)v1 + 5) )
    return (_UNKNOWN ***)QObjectData::dynamicMetaObject(v1);
  else
    return &tunnelCommandInterfaceReal::staticMetaObject;
}
