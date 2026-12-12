// EA 0x4f2000 _ZN26tunnelCommandInterfaceReal14executeCommandEP13tunnelCommandP7QObjectPKc
__int64 __fastcall tunnelCommandInterfaceReal::executeCommand(
        tunnelCommandInterfaceReal *this,
        tunnelCommand *a2,
        QObject *a3,
        const char *a4)
{
  unsigned int v6; // r12d
  int v7; // edx
  QMapDataBase *v8; // r9
  _QWORD *v9; // rcx
  _QWORD *v10; // rdi
  _QWORD *v11; // rax
  _QWORD *v12; // rdx
  _BOOL8 v13; // r8
  __m128i *Node; // rax
  volatile signed __int32 *v15; // rdx
  void **v16; // r8
  _QWORD *v18; // rdi
  __int64 Data; // rax
  QtPrivate::RefCount *v20; // rdi
  QMapDataBase *v21; // r13
  unsigned __int64 *v22; // rax
  volatile signed __int32 *v24; // [rsp+18h] [rbp-50h] BYREF
  __m128i v25; // [rsp+20h] [rbp-48h] BYREF

  v6 = *((_DWORD *)this + 24);
  *((_DWORD *)this + 24) = v6 + 1;
  QVariant::QVariant((QVariant *)&v25, v6);
  v24 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"CommandId", (const char *)9, v7);
  QMap<QString,QVariant>::insert((char *)a2 + 16, &v24, &v25);
  QString::~QString(&v24);
  QVariant::~QVariant((QVariant *)&v25);
  v25.m128i_i64[0] = (__int64)a2;
  QList<tunnelIOBlock *>::append((tunnelCommandInterfaceReal *)((char *)this + 88), &v25);
  QObject::connect(&v25, a3, "2destroyed(QObject*)", this, "1onCallbackObjectDestroyed(QObject*)", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v25);
  QByteArray::QByteArray((QByteArray *)&v24, a4, -1);
  v25.m128i_i64[0] = (__int64)a3;
  v25.m128i_i64[1] = (__int64)v24;
  if ( (unsigned int)(*v24 + 1) > 1 )
    _InterlockedAdd(v24, 1u);
  v8 = *((QMapDataBase **)this + 24);
  if ( *(_DWORD *)v8 <= 1u )
  {
    v9 = *((_QWORD **)v8 + 2);
    if ( v9 )
      goto LABEL_5;
LABEL_23:
    v9 = (_QWORD *)((char *)v8 + 8);
    LOBYTE(v13) = 1;
    goto LABEL_13;
  }
  Data = QMapDataBase::createData((QMapDataBase *)&v24);
  v20 = *((QtPrivate::RefCount **)this + 24);
  v21 = (QMapDataBase *)Data;
  if ( *((_QWORD *)v20 + 2) )
  {
    v22 = (unsigned __int64 *)QMapNode<unsigned int,QPair<QObject *,QByteArray>>::copy(*((_QWORD *)v20 + 2), Data);
    *((_QWORD *)v21 + 2) = v22;
    *v22 = ((unsigned __int64)v21 + 8) | *v22 & 3;
    v20 = *((QtPrivate::RefCount **)this + 24);
  }
  if ( !(unsigned __int8)QtPrivate::RefCount::deref(v20) )
    QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(*((QMapDataBase **)this + 24));
  *((_QWORD *)this + 24) = v21;
  QMapDataBase::recalcMostLeftNode(v21);
  v8 = *((QMapDataBase **)this + 24);
  v9 = *((_QWORD **)v8 + 2);
  if ( !v9 )
    goto LABEL_23;
LABEL_5:
  v10 = nullptr;
  while ( 1 )
  {
    v11 = (_QWORD *)v9[1];
    v12 = (_QWORD *)v9[2];
    if ( v6 > *((_DWORD *)v9 + 6) )
      break;
LABEL_9:
    v10 = v9;
    if ( !v11 )
    {
      v13 = 1;
      if ( v6 < *((_DWORD *)v9 + 6) )
        goto LABEL_13;
      goto LABEL_17;
    }
    v9 = v11;
  }
  while ( v12 )
  {
    v9 = v12;
    v11 = (_QWORD *)v12[1];
    v12 = (_QWORD *)v12[2];
    if ( v6 <= *((_DWORD *)v9 + 6) )
      goto LABEL_9;
  }
  v13 = 0;
  if ( v10 && v6 >= *((_DWORD *)v10 + 6) )
  {
LABEL_17:
    v18 = v10 + 5;
    *(v18 - 1) = v25.m128i_i64[0];
    QByteArray::operator=(v18, &v25.m128i_u64[1], v12, v9, v13);
    goto LABEL_15;
  }
LABEL_13:
  Node = (__m128i *)QMapDataBase::createNode(v8, 48, 8, (QMapNodeBase *)v9, v13);
  Node[1].m128i_i32[2] = v6;
  v15 = (volatile signed __int32 *)v25.m128i_i64[1];
  Node[2] = _mm_load_si128(&v25);
  if ( (unsigned int)(*v15 + 1) > 1 )
    _InterlockedAdd(v15, 1u);
LABEL_15:
  QByteArray::~QByteArray(&v25.m128i_u64[1]);
  QByteArray::~QByteArray(&v24);
  QMetaObject::activate(this, (QObject *)&tunnelCommandInterfaceReal::staticMetaObject, nullptr, 0, v16);
  return v6;
}
