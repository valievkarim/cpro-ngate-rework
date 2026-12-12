// EA 0x4f1760 _ZN17QtMetaTypePrivate23QMetaTypeFunctionHelperI14tunnelResponseLb1EE8DestructEPv
__int64 __fastcall QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelResponse,true>::Destruct(
        __int64 a1,
        QMapNodeBase *a2)
{
  __int64 (*v2)(void); // rax
  unsigned int *v3; // rbp
  __int64 result; // rax
  _QWORD *v5; // rbx
  _QWORD *v6; // r12
  _QWORD *v7; // rbx

  v2 = **(__int64 (***)(void))a1;
  if ( (char *)v2 != (char *)tunnelResponse::~tunnelResponse )
    return v2();
  v3 = *(unsigned int **)(a1 + 16);
  *(_QWORD *)a1 = off_DD7178;
  result = *v3;
  if ( (_DWORD)result )
  {
    if ( (_DWORD)result == -1 || _InterlockedSub((volatile signed __int32 *)v3, 1u) )
      return result;
    v3 = *(unsigned int **)(a1 + 16);
  }
  v5 = *((_QWORD **)v3 + 2);
  if ( v5 )
  {
    QString::~QString(v5 + 3);
    QVariant::~QVariant((QVariant *)(v5 + 4));
    v6 = (_QWORD *)v5[1];
    if ( v6 )
    {
      QString::~QString(v6 + 3);
      QVariant::~QVariant((QVariant *)(v6 + 4));
      if ( v6[1] )
        QMapNode<QString,QVariant>::destroySubTree();
      if ( v6[2] )
        QMapNode<QString,QVariant>::destroySubTree();
    }
    v7 = (_QWORD *)v5[2];
    if ( v7 )
    {
      QString::~QString(v7 + 3);
      QVariant::~QVariant((QVariant *)(v7 + 4));
      if ( v7[1] )
        QMapNode<QString,QVariant>::destroySubTree();
      if ( v7[2] )
        QMapNode<QString,QVariant>::destroySubTree();
    }
    a2 = *((QMapNodeBase **)v3 + 2);
    QMapDataBase::freeTree((QMapDataBase *)v3, a2, 8);
  }
  return QMapDataBase::freeData((QMapDataBase *)v3, a2);
}
