// EA 0x50b850 _ZN4QMapI7QStringP13dynamicTunnelEixERKS0_
char *__fastcall QMap<QString,dynamicTunnel *>::operator[](QMapDataBase **a1, QMapNodeBase *a2)
{
  QtPrivate::RefCount **v3; // rbp
  QMapDataBase *v4; // rdi
  _QWORD *v5; // rbx
  _QWORD *v6; // r14
  QMapNodeBase *v7; // r13
  char v8; // r8
  _QWORD *v9; // rax
  char v10; // r8
  char *result; // rax
  QMapNodeBase *v12; // r13
  QMapNodeBase *v13; // rbx
  QMapNodeBase *v14; // rax
  char v15; // r8
  __int64 Node; // rax
  QtPrivate::RefCount *v17; // rdi
  QMapDataBase *Data; // rax
  QtPrivate::RefCount *v19; // rdi
  QMapDataBase *v20; // r13
  unsigned __int64 *v21; // rax
  QMapDataBase *v22; // rax
  QtPrivate::RefCount *v23; // rdi
  QMapDataBase *v24; // r13
  unsigned __int64 *v25; // rax
  bool v26; // r14

  v3 = (QtPrivate::RefCount **)a2;
  v4 = *a1;
  if ( *(_DWORD *)v4 > 1u )
  {
    Data = (QMapDataBase *)QMapDataBase::createData(v4);
    v19 = *a1;
    v20 = Data;
    if ( *((_QWORD *)*a1 + 2) )
    {
      a2 = Data;
      v21 = QMapNode<QString,dynamicTunnel *>::copy(*((_QWORD *)*a1 + 2), Data);
      *((_QWORD *)v20 + 2) = v21;
      *v21 = ((unsigned __int64)v20 + 8) | *v21 & 3;
      v19 = *a1;
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref(v19) )
      QMapData<QString,dynamicTunnel *>::destroy(*a1, a2);
    *a1 = v20;
    QMapDataBase::recalcMostLeftNode(v20);
    v4 = *a1;
  }
  v5 = *((_QWORD **)v4 + 2);
  v6 = nullptr;
  if ( !v5 )
    goto LABEL_14;
  while ( 1 )
  {
    v7 = (QMapNodeBase *)(v5 + 3);
    a2 = (QMapNodeBase *)v3;
    v8 = operator<(v5 + 3, v3);
    v9 = (_QWORD *)v5[1];
    if ( v8 )
      break;
    if ( !v9 )
      goto LABEL_12;
    v6 = v5;
LABEL_6:
    v5 = v9;
  }
  if ( v5[2] )
  {
    v9 = (_QWORD *)v5[2];
    goto LABEL_6;
  }
  if ( !v6 )
    goto LABEL_13;
  v5 = v6;
  v7 = (QMapNodeBase *)(v6 + 3);
LABEL_12:
  a2 = v7;
  v10 = operator<(v3, v7);
  result = (char *)(v5 + 4);
  if ( !v10 )
    return result;
LABEL_13:
  v4 = *a1;
LABEL_14:
  if ( *(_DWORD *)v4 > 1u )
  {
    v22 = (QMapDataBase *)QMapDataBase::createData(v4);
    v23 = *a1;
    v24 = v22;
    if ( *((_QWORD *)*a1 + 2) )
    {
      a2 = v22;
      v25 = QMapNode<QString,dynamicTunnel *>::copy(*((_QWORD *)*a1 + 2), v22);
      *((_QWORD *)v24 + 2) = v25;
      *v25 = ((unsigned __int64)v24 + 8) | *v25 & 3;
      v23 = *a1;
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref(v23) )
      QMapData<QString,dynamicTunnel *>::destroy(*a1, a2);
    *a1 = v24;
    QMapDataBase::recalcMostLeftNode(v24);
    v4 = *a1;
  }
  v12 = *((QMapNodeBase **)v4 + 2);
  v13 = nullptr;
  if ( !v12 )
  {
    v12 = (QMapDataBase *)((char *)v4 + 8);
    v26 = 1;
    goto LABEL_25;
  }
  while ( 2 )
  {
    v15 = operator<((char *)v12 + 24, v3);
    v14 = *((QMapNodeBase **)v12 + 1);
    if ( !v15 )
    {
      v13 = v12;
      if ( !v14 )
      {
        v26 = 1;
        goto LABEL_23;
      }
      goto LABEL_19;
    }
    if ( *((_QWORD *)v12 + 2) )
    {
      v14 = *((QMapNodeBase **)v12 + 2);
LABEL_19:
      v12 = v14;
      continue;
    }
    break;
  }
  v26 = 0;
  if ( !v13 )
  {
    v4 = *a1;
    v26 = 0;
    goto LABEL_25;
  }
LABEL_23:
  if ( !(unsigned __int8)operator<(v3, (char *)v13 + 24) )
    goto LABEL_26;
  v4 = *a1;
LABEL_25:
  Node = QMapDataBase::createNode(v4, 40, 8, v12, v26);
  v17 = *v3;
  v13 = (QMapNodeBase *)Node;
  *(_QWORD *)(Node + 24) = *v3;
  QtPrivate::RefCount::ref(v17);
LABEL_26:
  *((_QWORD *)v13 + 4) = 0;
  return (char *)v13 + 32;
}
