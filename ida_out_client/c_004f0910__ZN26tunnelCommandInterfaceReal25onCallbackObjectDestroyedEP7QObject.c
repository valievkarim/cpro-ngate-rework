// EA 0x4f0910 _ZN26tunnelCommandInterfaceReal25onCallbackObjectDestroyedEP7QObject
__int64 __fastcall tunnelCommandInterfaceReal::onCallbackObjectDestroyed(tunnelCommandInterfaceReal *this, QObject *a2)
{
  QMapDataBase *v4; // rdi
  __int64 Node; // rbp
  QMapNodeBase *v6; // r12
  __int64 result; // rax
  __int64 v8; // rax
  QMapDataBase *v9; // rdi
  QMapDataBase *v10; // r12
  unsigned __int64 *v11; // rax
  QMapNodeBase *v12; // r15
  int v13; // ebx
  _QWORD *v14; // r12
  unsigned int v15; // ecx
  _QWORD *v16; // rsi
  QMapNodeBase *v17; // rdi
  __int64 v18; // rax
  QMapDataBase *v19; // r15
  __int64 v20; // rax
  __int64 v21; // rax
  QtPrivate::RefCount *v22; // rdi
  QMapDataBase *v23; // rbp
  unsigned __int64 *v24; // rax
  __int64 Data; // rax
  QtPrivate::RefCount *v26; // rdi
  QMapDataBase *v27; // rbp
  unsigned __int64 *v28; // rax

  v4 = *((QMapDataBase **)this + 24);
  if ( *(_DWORD *)v4 > 1u )
  {
    Data = QMapDataBase::createData(v4);
    v26 = *((QtPrivate::RefCount **)this + 24);
    v27 = (QMapDataBase *)Data;
    if ( *((_QWORD *)v26 + 2) )
    {
      v28 = (unsigned __int64 *)QMapNode<unsigned int,QPair<QObject *,QByteArray>>::copy(*((_QWORD *)v26 + 2), Data);
      *((_QWORD *)v27 + 2) = v28;
      *v28 = ((unsigned __int64)v27 + 8) | *v28 & 3;
      v26 = *((QtPrivate::RefCount **)this + 24);
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref(v26) )
      QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(*((QMapDataBase **)this + 24));
    *((_QWORD *)this + 24) = v27;
    QMapDataBase::recalcMostLeftNode(v27);
    v4 = *((QMapDataBase **)this + 24);
  }
  Node = (__int64)v4 + 8;
  if ( *((_QWORD *)v4 + 2) )
    Node = *((_QWORD *)v4 + 4);
  while ( 1 )
  {
    result = *(unsigned int *)v4;
    if ( (unsigned int)result > 1 )
      break;
    v6 = (QMapDataBase *)((char *)v4 + 8);
    if ( (QMapDataBase *)Node == (QMapDataBase *)((char *)v4 + 8) )
      return result;
LABEL_5:
    if ( *(QObject **)(Node + 32) != a2 )
    {
      Node = QMapNodeBase::nextNode((QMapNodeBase *)Node);
      goto LABEL_7;
    }
    if ( *(_DWORD *)v4 > 1u )
    {
      if ( *((_QWORD *)v4 + 2) )
        v6 = *((QMapNodeBase **)v4 + 4);
      v12 = (QMapNodeBase *)Node;
      v13 = 0;
      if ( (QMapNodeBase *)Node != v6 )
      {
        do
        {
          v12 = (QMapNodeBase *)QMapNodeBase::previousNode(v12);
          if ( *((_DWORD *)v12 + 6) < *(_DWORD *)(Node + 24) )
            break;
          ++v13;
        }
        while ( v6 != v12 );
        v4 = *((QMapDataBase **)this + 24);
      }
      if ( *(_DWORD *)v4 > 1u )
      {
        v21 = QMapDataBase::createData(v4);
        v22 = *((QtPrivate::RefCount **)this + 24);
        v23 = (QMapDataBase *)v21;
        if ( *((_QWORD *)v22 + 2) )
        {
          v24 = (unsigned __int64 *)QMapNode<unsigned int,QPair<QObject *,QByteArray>>::copy(*((_QWORD *)v22 + 2), v21);
          *((_QWORD *)v23 + 2) = v24;
          *v24 = ((unsigned __int64)v23 + 8) | *v24 & 3;
          v22 = *((QtPrivate::RefCount **)this + 24);
        }
        if ( !(unsigned __int8)QtPrivate::RefCount::deref(v22) )
          QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(*((QMapDataBase **)this + 24));
        *((_QWORD *)this + 24) = v23;
        QMapDataBase::recalcMostLeftNode(v23);
        v4 = *((QMapDataBase **)this + 24);
        v14 = *((_QWORD **)v4 + 2);
        if ( v14 )
          goto LABEL_26;
      }
      else
      {
        v14 = *((_QWORD **)v4 + 2);
        if ( v14 )
        {
LABEL_26:
          v15 = *((_DWORD *)v12 + 6);
          v16 = nullptr;
          while ( 1 )
          {
            while ( v15 <= *((_DWORD *)v14 + 6) )
            {
              if ( !v14[1] )
                goto LABEL_38;
              v16 = v14;
              v14 = (_QWORD *)v14[1];
            }
            if ( !v14[2] )
              break;
            v14 = (_QWORD *)v14[2];
          }
          if ( !v16 )
            goto LABEL_47;
          v14 = v16;
LABEL_38:
          if ( v15 >= *((_DWORD *)v14 + 6) )
            goto LABEL_39;
        }
      }
LABEL_47:
      v14 = (_QWORD *)((char *)v4 + 8);
LABEL_39:
      v17 = (QMapNodeBase *)v14;
      if ( v13 )
      {
        do
        {
          v20 = QMapNodeBase::nextNode((QMapNodeBase *)v14);
          v14 = (_QWORD *)v20;
          --v13;
        }
        while ( v13 );
        v17 = (QMapNodeBase *)v20;
      }
      goto LABEL_35;
    }
    v17 = (QMapNodeBase *)Node;
    v14 = (_QWORD *)Node;
LABEL_35:
    v18 = QMapNodeBase::nextNode(v17);
    v19 = *((QMapDataBase **)this + 24);
    Node = v18;
    QByteArray::~QByteArray(v14 + 5);
    QMapDataBase::freeNodeAndRebalance(v19, (QMapNodeBase *)v14);
LABEL_7:
    v4 = *((QMapDataBase **)this + 24);
  }
  v8 = QMapDataBase::createData(v4);
  v9 = *((QMapDataBase **)this + 24);
  v10 = (QMapDataBase *)v8;
  if ( *((_QWORD *)v9 + 2) )
  {
    v11 = (unsigned __int64 *)QMapNode<unsigned int,QPair<QObject *,QByteArray>>::copy(*((_QWORD *)v9 + 2), v8);
    *((_QWORD *)v10 + 2) = v11;
    *v11 = ((unsigned __int64)v10 + 8) | *v11 & 3;
    v9 = *((QMapDataBase **)this + 24);
  }
  if ( !*(_DWORD *)v9 )
    goto LABEL_33;
  if ( *(_DWORD *)v9 != -1 && !_InterlockedSub((volatile signed __int32 *)v9, 1u) )
  {
    v9 = *((QMapDataBase **)this + 24);
LABEL_33:
    QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(v9);
  }
  *((_QWORD *)this + 24) = v10;
  result = QMapDataBase::recalcMostLeftNode(v10);
  v4 = *((QMapDataBase **)this + 24);
  v6 = (QMapDataBase *)((char *)v4 + 8);
  if ( (QMapDataBase *)Node != (QMapDataBase *)((char *)v4 + 8) )
    goto LABEL_5;
  return result;
}
