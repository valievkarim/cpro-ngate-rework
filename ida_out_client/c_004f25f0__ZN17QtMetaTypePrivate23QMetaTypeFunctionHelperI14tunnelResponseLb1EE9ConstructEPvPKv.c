// EA 0x4f25f0 _ZN17QtMetaTypePrivate23QMetaTypeFunctionHelperI14tunnelResponseLb1EE9ConstructEPvPKv
__int64 __fastcall QtMetaTypePrivate::QMetaTypeFunctionHelper<tunnelResponse,true>::Construct(__int64 a1, __int64 a2)
{
  volatile signed __int32 *v3; // rax
  __int64 Data; // rax
  __int64 v6; // rbp
  __int64 v7; // rdi
  __int64 v8; // rax
  QMapDataBase *v9; // rdi

  if ( a2 )
  {
    *(_QWORD *)a1 = off_DD7178;
    *(_WORD *)(a1 + 8) = *(_WORD *)(a2 + 8);
    v3 = *(volatile signed __int32 **)(a2 + 16);
    if ( *v3 )
    {
      if ( *v3 != -1 )
      {
        _InterlockedAdd(v3, 1u);
        v3 = *(volatile signed __int32 **)(a2 + 16);
      }
      *(_QWORD *)(a1 + 16) = v3;
    }
    else
    {
      Data = QMapDataBase::createData((QMapDataBase *)a1);
      *(_QWORD *)(a1 + 16) = Data;
      v6 = Data;
      v7 = *(_QWORD *)(*(_QWORD *)(a2 + 16) + 16LL);
      if ( v7 )
      {
        v8 = QMapNode<QString,QVariant>::copy(v7, Data);
        v9 = *(QMapDataBase **)(a1 + 16);
        *(_QWORD *)(v6 + 16) = v8;
        **((_QWORD **)v9 + 2) = ((unsigned __int64)v9 + 8) | **((_QWORD **)v9 + 2) & 3LL;
        QMapDataBase::recalcMostLeftNode(v9);
      }
    }
    *(_QWORD *)a1 = off_DD7128;
    return a1;
  }
  else
  {
    *(_QWORD *)(a1 + 16) = QMapDataBase::shared_null;
    *(_QWORD *)a1 = off_DD7128;
    *(_WORD *)(a1 + 8) = 1;
    return a1;
  }
}
