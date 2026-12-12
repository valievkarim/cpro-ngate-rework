// EA 0x50b760 _ZNK8QMapNodeI7QStringP13dynamicTunnelE4copyEP8QMapDataIS0_S2_E
unsigned __int64 *__fastcall QMapNode<QString,dynamicTunnel *>::copy(__int64 a1, QMapDataBase *a2)
{
  unsigned __int64 *Node; // rax
  volatile signed __int32 *v4; // rdx
  unsigned __int64 *v5; // r12
  unsigned __int64 v6; // rax
  __int64 v7; // rdi
  unsigned __int64 *v8; // rax
  __int64 v9; // rdi
  unsigned __int64 *v10; // rax

  Node = (unsigned __int64 *)QMapDataBase::createNode(a2, 40, 8, nullptr, 0);
  v4 = *(volatile signed __int32 **)(a1 + 24);
  v5 = Node;
  Node[3] = (unsigned __int64)v4;
  if ( (unsigned int)(*v4 + 1) > 1 )
    _InterlockedAdd(v4, 1u);
  Node[4] = *(_QWORD *)(a1 + 32);
  v6 = *Node & 0xFFFFFFFFFFFFFFFELL;
  if ( (*(_BYTE *)a1 & 1) != 0 )
    v6 = *v5 | 1;
  *v5 = v6;
  v7 = *(_QWORD *)(a1 + 8);
  if ( v7 )
  {
    v8 = (unsigned __int64 *)QMapNode<QString,dynamicTunnel *>::copy(v7, a2);
    v5[1] = (unsigned __int64)v8;
    *v8 = (unsigned __int64)v5 | *v8 & 3;
    v9 = *(_QWORD *)(a1 + 16);
    if ( v9 )
    {
LABEL_7:
      v10 = (unsigned __int64 *)QMapNode<QString,dynamicTunnel *>::copy(v9, a2);
      v5[2] = (unsigned __int64)v10;
      *v10 = (unsigned __int64)v5 | *v10 & 3;
      return v5;
    }
  }
  else
  {
    v5[1] = 0;
    v9 = *(_QWORD *)(a1 + 16);
    if ( v9 )
      goto LABEL_7;
  }
  v5[2] = 0;
  return v5;
}
