// EA 0x4e46a0 _ZN14tunnelResponseD1Ev
// Alternative name is '_ZN14tunnelResponseD2Ev'
void __fastcall tunnelResponse::~tunnelResponse(tunnelResponse *this, QMapNodeBase *a2)
{
  __int64 v2; // rbp
  _QWORD *v3; // rbx
  _QWORD *v4; // r12
  _QWORD *v5; // rbx

  v2 = *((_QWORD *)this + 2);
  *(_QWORD *)this = off_CBCB68;
  if ( *(_DWORD *)v2 )
  {
    if ( *(_DWORD *)v2 == -1 || _InterlockedSub((volatile signed __int32 *)v2, 1u) )
      return;
    v2 = *((_QWORD *)this + 2);
  }
  v3 = *(_QWORD **)(v2 + 16);
  if ( v3 )
  {
    QString::~QString(v3 + 3);
    QVariant::~QVariant((QVariant *)(v3 + 4));
    v4 = (_QWORD *)v3[1];
    if ( v4 )
    {
      QString::~QString(v4 + 3);
      QVariant::~QVariant((QVariant *)(v4 + 4));
      if ( v4[1] )
        QMapNode<QString,QVariant>::destroySubTree();
      if ( v4[2] )
        QMapNode<QString,QVariant>::destroySubTree();
    }
    v5 = (_QWORD *)v3[2];
    if ( v5 )
    {
      QString::~QString(v5 + 3);
      QVariant::~QVariant((QVariant *)(v5 + 4));
      if ( v5[1] )
        QMapNode<QString,QVariant>::destroySubTree();
      if ( v5[2] )
        QMapNode<QString,QVariant>::destroySubTree();
    }
    a2 = *(QMapNodeBase **)(v2 + 16);
    QMapDataBase::freeTree((QMapDataBase *)v2, a2, 8);
  }
  QMapDataBase::freeData((QMapDataBase *)v2, a2);
}
