// EA 0x4c0d1e _ZN5QListIP13dynamicTunnelED1Ev
// Alternative name is '_ZN5QListIP13dynamicTunnelED2Ev'
void __fastcall QList<dynamicTunnel *>::~QList(void **a1)
{
  int v1; // edx

  v1 = *(_DWORD *)*a1;
  if ( !v1 || v1 != -1 && !_InterlockedDecrement((volatile signed __int32 *)*a1) )
    QListData::dispose(*a1);
}
