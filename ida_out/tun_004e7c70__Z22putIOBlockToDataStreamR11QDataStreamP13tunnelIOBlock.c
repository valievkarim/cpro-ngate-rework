// EA 0x4e7c70 _Z22putIOBlockToDataStreamR11QDataStreamP13tunnelIOBlock
__int64 __fastcall putIOBlockToDataStream(QDataStream *this, tunnelIOBlock *a2)
{
  QMapNodeBase *v4; // rsi
  QMapDataBase *v5; // r12
  QMapNodeBase *v6; // rax
  QMapNodeBase *v7; // rbx
  QDataStream *v8; // rax
  _QWORD *v10; // rbx
  _QWORD *v11; // r12
  _QWORD *v12; // rbx
  __int64 v13; // rdi
  QMapDataBase *Data; // [rsp+0h] [rbp-38h]
  __m128i v15; // [rsp+8h] [rbp-30h]

  QDataStream::operator<<(this, (unsigned int)*((char *)a2 + 8));
  v4 = (QMapNodeBase *)(unsigned int)*((char *)a2 + 9);
  QDataStream::operator<<(this, v4);
  v5 = *((QMapDataBase **)a2 + 2);
  if ( *(_DWORD *)v5 )
  {
    if ( *(_DWORD *)v5 != -1 )
    {
      _InterlockedAdd((volatile signed __int32 *)v5, 1u);
      v5 = *((QMapDataBase **)a2 + 2);
    }
    Data = v5;
  }
  else
  {
    Data = (QMapDataBase *)QMapDataBase::createData(this);
    v5 = Data;
    v13 = *(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL);
    if ( v13 )
    {
      v4 = Data;
      *((_QWORD *)Data + 2) = QMapNode<QString,QVariant>::copy(v13, Data);
      **((_QWORD **)Data + 2) = ((unsigned __int64)Data + 8) | **((_QWORD **)Data + 2) & 3LL;
      QMapDataBase::recalcMostLeftNode(Data);
      v5 = Data;
    }
  }
  v6 = (QMapDataBase *)((char *)v5 + 8);
  v7 = (QMapDataBase *)((char *)v5 + 8);
  if ( *((_QWORD *)v5 + 2) )
    v7 = *((QMapNodeBase **)v5 + 4);
  while ( v7 != v6 )
  {
    v15 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)QMapNodeBase::nextNode(v7), (__m128i)(unsigned __int64)v7);
    v8 = (QDataStream *)operator<<(this);
    v4 = (QMapNodeBase *)(v15.m128i_i64[1] + 32);
    operator<<(v8, (QVariant *)(v15.m128i_i64[1] + 32));
    v5 = Data;
    v7 = (QMapNodeBase *)v15.m128i_i64[0];
    v6 = (QMapDataBase *)((char *)Data + 8);
  }
  if ( *(_DWORD *)v5 && (*(_DWORD *)v5 == -1 || _InterlockedSub((volatile signed __int32 *)v5, 1u)) )
    return 1;
  v10 = *((_QWORD **)Data + 2);
  if ( v10 )
  {
    QString::~QString(v10 + 3);
    QVariant::~QVariant((QVariant *)(v10 + 4));
    v11 = (_QWORD *)v10[1];
    if ( v11 )
    {
      QString::~QString(v11 + 3);
      QVariant::~QVariant((QVariant *)(v11 + 4));
      if ( v11[1] )
        QMapNode<QString,QVariant>::destroySubTree();
      if ( v11[2] )
        QMapNode<QString,QVariant>::destroySubTree();
    }
    v12 = (_QWORD *)v10[2];
    if ( v12 )
    {
      QString::~QString(v12 + 3);
      QVariant::~QVariant((QVariant *)(v12 + 4));
      if ( v12[1] )
        QMapNode<QString,QVariant>::destroySubTree();
      if ( v12[2] )
        QMapNode<QString,QVariant>::destroySubTree();
    }
    v4 = *((QMapNodeBase **)Data + 2);
    QMapDataBase::freeTree(Data, v4, 8);
  }
  QMapDataBase::freeData(Data, v4);
  return 1;
}
