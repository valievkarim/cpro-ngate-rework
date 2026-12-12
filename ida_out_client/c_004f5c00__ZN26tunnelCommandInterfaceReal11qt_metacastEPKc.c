// EA 0x4f5c00 _ZN26tunnelCommandInterfaceReal11qt_metacastEPKc
tunnelCommandInterfaceReal *__fastcall tunnelCommandInterfaceReal::qt_metacast(
        tunnelCommandInterfaceReal *this,
        const char *a2)
{
  tunnelCommandInterfaceReal *v2; // r13

  if ( !a2 )
    return nullptr;
  v2 = this;
  if ( !strcmp(a2, "tunnelCommandInterfaceReal") || !strcmp(a2, "tunnelCommandInterface") )
    return v2;
  return (tunnelCommandInterfaceReal *)QObject::qt_metacast(this, a2);
}
