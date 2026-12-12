// EA 0x4b3000 _ZN5QListIP24commandInterfaceInstanceED2Ev
// Alternative name is '_ZN5QListIP24commandInterfaceInstanceED1Ev'
void __fastcall QList<commandInterfaceInstance *>::~QList(void **a1)
{
  int v1; // edx

  v1 = *(_DWORD *)*a1;
  if ( !v1 || v1 != -1 && !_InterlockedDecrement((volatile signed __int32 *)*a1) )
    QListData::dispose(*a1);
}
