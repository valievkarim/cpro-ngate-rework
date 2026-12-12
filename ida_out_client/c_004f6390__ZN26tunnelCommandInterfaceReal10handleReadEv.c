// EA 0x4f6390 _ZN26tunnelCommandInterfaceReal10handleReadEv
__int64 __fastcall tunnelCommandInterfaceReal::handleRead(tunnelCommandInterfaceReal *this)
{
  QLocalSocket *v1; // r12
  __int64 result; // rax
  __int64 v4; // rax
  QtPrivate::RefCount *v5; // rdi
  signed __int32 v6; // et0
  QtPrivate::RefCount *v7; // rdi
  QtPrivate::RefCount *v8; // rdi
  signed __int32 v9; // et0
  QtPrivate::RefCount *v10; // rdi
  volatile signed __int32 *v11; // rdi
  signed __int32 v12; // et0
  bool v13; // zf
  char v14; // al
  const QVariant *v15; // rax
  void **v16; // r8
  void (__fastcall *v17)(tunnelPacket *__hidden); // rax
  const QVariant *v18; // rax
  QMapDataBase *v19; // r15
  __int64 v20; // rax
  QMapDataBase *v21; // rdi
  __int64 v22; // rsi
  __int64 v23; // rcx
  __int64 v24; // rdx
  __m128i *v25; // rax
  __m128i *v26; // rsi
  __m128i *v27; // rcx
  __m128i *v28; // rdx
  __m128i *v29; // r13
  __int64 v30; // r13
  __int64 v31; // rax
  __int64 v32; // rsi
  __int64 v33; // rcx
  __int64 v34; // rdx
  QMapDataBase **v35; // r9
  QMapDataBase *v36; // rdi
  QMapDataBase *v37; // r15
  __int64 v38; // r13
  __int64 v39; // rcx
  __int64 v40; // rdx
  __int64 v41; // rax
  QMapNodeBase *v42; // rcx
  __m128i *Node; // r13
  __int64 v44; // rdx
  QMapNodeBase *v45; // rax
  QMapNodeBase *v46; // rcx
  QMapNodeBase *v47; // r9
  __int64 v48; // rdx
  QMapNodeBase *v49; // rax
  __int64 v50; // rax
  QtPrivate::RefCount *v51; // rdi
  QMapDataBase *v52; // r15
  unsigned __int64 *v53; // rax
  __int64 Data; // rax
  QtPrivate::RefCount *v55; // rdi
  QMapDataBase *v56; // r13
  unsigned __int64 *v57; // rax
  __int64 v58; // rax
  QtPrivate::RefCount *v59; // rdi
  QMapDataBase *v60; // r13
  unsigned __int64 *v61; // rax
  __int64 v62; // rax
  QtPrivate::RefCount *v63; // rdi
  QMapDataBase *v64; // r15
  unsigned __int64 *v65; // rax
  __int64 v66; // rax
  QtPrivate::RefCount *v67; // rdi
  QMapDataBase *v68; // r13
  unsigned __int64 *v69; // rax
  _BOOL8 v70; // r8
  QtPrivate::RefCount *v71; // rdi
  __m128i *v72; // r9
  _BOOL8 v73; // r8
  QtPrivate::RefCount *v74; // rdi
  __m128i v75; // [rsp+0h] [rbp-B0h]
  __m128i *v76; // [rsp+10h] [rbp-A0h]
  QMapDataBase **v77; // [rsp+10h] [rbp-A0h]
  __m128i *v78; // [rsp+10h] [rbp-A0h]
  QDataStream *v79; // [rsp+20h] [rbp-90h]
  __int64 ptr; // [rsp+28h] [rbp-88h]
  QtPrivate::RefCount *ptra; // [rsp+28h] [rbp-88h]
  _BYTE *ptrb; // [rsp+28h] [rbp-88h]
  unsigned __int32 ptrc; // [rsp+28h] [rbp-88h]
  volatile signed __int32 *v84; // [rsp+38h] [rbp-78h] BYREF
  QtPrivate::RefCount *v85; // [rsp+40h] [rbp-70h] BYREF
  QtPrivate::RefCount *v86; // [rsp+48h] [rbp-68h] BYREF
  QtPrivate::RefCount *v87[2]; // [rsp+50h] [rbp-60h] BYREF
  _QWORD v88[10]; // [rsp+60h] [rbp-50h] BYREF

  v1 = (tunnelCommandInterfaceReal *)((char *)this + 16);
  v75 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)&v85, (__m128i)(unsigned __int64)"tunnelResponse *");
  while ( 1 )
  {
    if ( !*((_QWORD *)this + 13) )
    {
      result = QLocalSocket::bytesAvailable(v1);
      if ( result <= 7 )
        return result;
      QIODevice::read(v1, (char *)this + 104, 8);
      *((_QWORD *)this + 14) = 0;
    }
    result = QLocalSocket::bytesAvailable(v1);
    if ( !result )
      return result;
    v4 = QLocalSocket::bytesAvailable(v1);
    ptr = *((_QWORD *)this + 13);
    if ( ptr > v4 )
      ptr = QLocalSocket::bytesAvailable(v1);
    QIODevice::read((QIODevice *)&v84, v1);
    if ( *((_DWORD *)v84 + 1) != ptr )
    {
      v88[0] = 2;
      v88[3] = "default";
      v88[1] = 0;
      v88[2] = 0;
      QMessageLogger::critical((QMessageLogger *)&v86);
      v79 = v86;
      QString::fromUtf8_helper((QString *)v87, "Error occured while reading block. Unable to read ", 50);
      QTextStream::operator<<(v79, v87);
      v5 = v87[0];
      if ( *(_DWORD *)v87[0]
        && (*(_DWORD *)v87[0] == -1 || (v6 = _InterlockedSub((volatile signed __int32 *)v87[0], 1u), v5 = v87[0], v6)) )
      {
        v7 = v86;
        if ( !*((_BYTE *)v86 + 32) )
          goto LABEL_13;
LABEL_33:
        QTextStream::operator<<(v7, 32);
        v7 = v86;
      }
      else
      {
        QArrayData::deallocate(v5, 2, 8);
        v7 = v86;
        if ( *((_BYTE *)v86 + 32) )
          goto LABEL_33;
      }
LABEL_13:
      QTextStream::operator<<(v7, ptr);
      ptra = v86;
      if ( *((_BYTE *)v86 + 32) )
      {
        QTextStream::operator<<(v86, 32);
        ptra = v86;
      }
      QString::fromUtf8_helper((QString *)v87, " from local socket (pipe)", 25);
      QTextStream::operator<<(ptra, v87);
      v8 = v87[0];
      if ( *(_DWORD *)v87[0]
        && (*(_DWORD *)v87[0] == -1 || (v9 = _InterlockedSub((volatile signed __int32 *)v87[0], 1u), v8 = v87[0], v9)) )
      {
        v10 = v86;
        if ( !*((_BYTE *)v86 + 32) )
        {
LABEL_19:
          QDebug::~QDebug((QDebug *)&v86);
          goto LABEL_20;
        }
      }
      else
      {
        QArrayData::deallocate(v8, 2, 8);
        v10 = v86;
        if ( !*((_BYTE *)v86 + 32) )
          goto LABEL_19;
      }
      QTextStream::operator<<(v10, 32);
      goto LABEL_19;
    }
    QByteArray::append((tunnelCommandInterfaceReal *)((char *)this + 120), (const QByteArray *)&v84);
    *((_QWORD *)this + 14) += ptr;
    v13 = *((_QWORD *)this + 13) == ptr;
    *((_QWORD *)this + 13) -= ptr;
    if ( !v13 )
      goto LABEL_20;
    QDataStream::QDataStream(v88, (char *)this + 120, 1);
    ptrb = (_BYTE *)getIOBlockFromDataStream((QDataStream *)v88);
    QByteArray::clear((tunnelCommandInterfaceReal *)((char *)this + 120));
    *((_QWORD *)this + 14) = 0;
    if ( !ptrb )
      goto LABEL_31;
    v14 = ptrb[8];
    if ( v14 != 1 )
    {
      if ( v14 == 2 )
      {
        QString::QString((QString *)&v86, "PacketBody");
        v15 = (const QVariant *)QMap<QString,QVariant>::operator[](ptrb + 16, &v86);
        QVariant::QVariant((QVariant *)v87, v15);
        QVariant::toByteArray((QVariant *)&v85);
        QVariant::~QVariant((QVariant *)v87);
        QString::~QString(&v86);
        v86 = v85;
        QtPrivate::RefCount::ref(v85);
        v87[0] = nullptr;
        v87[1] = (QtPrivate::RefCount *)&v86;
        QMetaObject::activate(
          this,
          (QObject *)&tunnelCommandInterface::staticMetaObject,
          (const QMetaObject *)2,
          (int)v87,
          v16);
        QByteArray::~QByteArray(&v86);
        v17 = *(void (__fastcall **)(tunnelPacket *__hidden))(*(_QWORD *)ptrb + 8LL);
        if ( v17 == tunnelPacket::~tunnelPacket )
        {
          *(_QWORD *)ptrb = off_DD7178;
          QMap<QString,QVariant>::~QMap(ptrb + 16, &tunnelCommandInterface::staticMetaObject);
          operator delete(ptrb);
        }
        else
        {
          v17((tunnelPacket *)ptrb);
        }
        QByteArray::~QByteArray(&v85);
      }
      goto LABEL_31;
    }
    v85 = (QtPrivate::RefCount *)ptrb;
    QString::QString((QString *)&v86, "CommandId");
    v18 = (const QVariant *)QMap<QString,QVariant>::operator[](ptrb + 16, &v86);
    QVariant::QVariant((QVariant *)v87, v18);
    ptrc = QVariant::toUInt((QVariant *)v87, nullptr);
    QVariant::~QVariant((QVariant *)v87);
    QString::~QString(&v86);
    v19 = *((QMapDataBase **)this + 24);
    v20 = *((_QWORD *)v19 + 2);
    if ( !v20 )
      goto LABEL_31;
    v21 = (QMapDataBase *)ptrc;
    v22 = 0;
    while ( 1 )
    {
      v23 = *(_QWORD *)(v20 + 8);
      v24 = *(_QWORD *)(v20 + 16);
      if ( ptrc <= *(_DWORD *)(v20 + 24) )
        break;
LABEL_42:
      if ( !v24 )
      {
        if ( !v22 )
          goto LABEL_31;
        v20 = v22;
        goto LABEL_46;
      }
      v20 = v24;
    }
    while ( v23 )
    {
      v22 = v20;
      v20 = v23;
      v23 = *(_QWORD *)(v23 + 8);
      v24 = *(_QWORD *)(v20 + 16);
      if ( ptrc > *(_DWORD *)(v20 + 24) )
        goto LABEL_42;
    }
LABEL_46:
    if ( ptrc < *(_DWORD *)(v20 + 24) )
      goto LABEL_31;
    if ( *(_DWORD *)v19 > 1u )
    {
      Data = QMapDataBase::createData((QMapDataBase *)ptrc);
      v55 = *((QtPrivate::RefCount **)this + 24);
      v56 = (QMapDataBase *)Data;
      if ( *((_QWORD *)v55 + 2) )
      {
        v57 = (unsigned __int64 *)QMapNode<unsigned int,QPair<QObject *,QByteArray>>::copy(*((_QWORD *)v55 + 2), Data);
        *((_QWORD *)v56 + 2) = v57;
        *v57 = ((unsigned __int64)v56 + 8) | *v57 & 3;
        v55 = *((QtPrivate::RefCount **)this + 24);
      }
      if ( !(unsigned __int8)QtPrivate::RefCount::deref(v55) )
        QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(*((QMapDataBase **)this + 24));
      *((_QWORD *)this + 24) = v56;
      v21 = v56;
      QMapDataBase::recalcMostLeftNode(v56);
      v19 = *((QMapDataBase **)this + 24);
    }
    v25 = *((__m128i **)v19 + 2);
    if ( v25 )
    {
      v21 = (QMapDataBase *)ptrc;
      v26 = nullptr;
      while ( 1 )
      {
        v27 = (__m128i *)v25->m128i_i64[1];
        v28 = (__m128i *)v25[1].m128i_i64[0];
        if ( ptrc <= v25[1].m128i_i32[2] )
        {
          while ( v27 )
          {
            v26 = v25;
            v25 = v27;
            v27 = (__m128i *)v27->m128i_i64[1];
            v28 = (__m128i *)v25[1].m128i_i64[0];
            if ( ptrc > v25[1].m128i_i32[2] )
              goto LABEL_53;
          }
          goto LABEL_58;
        }
LABEL_53:
        if ( !v28 )
          break;
        v25 = v28;
      }
      if ( !v26 )
        goto LABEL_83;
      v25 = v26;
LABEL_58:
      v29 = v25 + 2;
      if ( ptrc >= v25[1].m128i_i32[2] )
        goto LABEL_59;
    }
LABEL_83:
    v87[0] = nullptr;
    v87[1] = (QtPrivate::RefCount *)&QArrayData::shared_null;
    if ( *(_DWORD *)v19 > 1u )
    {
      v66 = QMapDataBase::createData(v21);
      v67 = *((QtPrivate::RefCount **)this + 24);
      v68 = (QMapDataBase *)v66;
      if ( *((_QWORD *)v67 + 2) )
      {
        v69 = (unsigned __int64 *)QMapNode<unsigned int,QPair<QObject *,QByteArray>>::copy(*((_QWORD *)v67 + 2), v66);
        *((_QWORD *)v68 + 2) = v69;
        *v69 = ((unsigned __int64)v68 + 8) | *v69 & 3;
        v67 = *((QtPrivate::RefCount **)this + 24);
      }
      if ( !(unsigned __int8)QtPrivate::RefCount::deref(v67) )
        QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(*((QMapDataBase **)this + 24));
      *((_QWORD *)this + 24) = v68;
      QMapDataBase::recalcMostLeftNode(v68);
      v19 = *((QMapDataBase **)this + 24);
    }
    v42 = *((QMapNodeBase **)v19 + 2);
    if ( !v42 )
    {
      v42 = (QMapDataBase *)((char *)v19 + 8);
      LOBYTE(v73) = 1;
LABEL_132:
      Node = (__m128i *)QMapDataBase::createNode(v19, 48, 8, v42, v73);
      Node[1].m128i_i32[2] = ptrc;
      v74 = v87[1];
      Node[2] = _mm_load_si128((const __m128i *)v87);
      QtPrivate::RefCount::ref(v74);
      goto LABEL_133;
    }
    Node = nullptr;
    while ( 1 )
    {
      v44 = *((_QWORD *)v42 + 1);
      v45 = *((QMapNodeBase **)v42 + 2);
      if ( ptrc > *((_DWORD *)v42 + 6) )
        break;
      if ( !v44 )
      {
        Node = (__m128i *)v42;
        v73 = 1;
        goto LABEL_131;
      }
      v45 = *((QMapNodeBase **)v42 + 1);
      Node = (__m128i *)v42;
LABEL_87:
      v42 = v45;
    }
    if ( v45 )
      goto LABEL_87;
    v73 = 0;
    if ( !Node )
      goto LABEL_132;
LABEL_131:
    if ( ptrc < Node[1].m128i_i32[2] )
      goto LABEL_132;
    Node[2].m128i_i64[0] = (__int64)v87[0];
    QByteArray::operator=(&Node[2].m128i_u64[1], &v87[1], v44, v42, v73);
LABEL_133:
    v21 = (QMapDataBase *)&v87[1];
    v29 = Node + 2;
    QByteArray::~QByteArray(&v87[1]);
    v19 = *((QMapDataBase **)this + 24);
LABEL_59:
    v30 = *(_QWORD *)(v29->m128i_i64[1] + 16) + v29->m128i_i64[1];
    if ( *(_DWORD *)v19 > 1u )
    {
      v50 = QMapDataBase::createData(v21);
      v51 = *((QtPrivate::RefCount **)this + 24);
      v52 = (QMapDataBase *)v50;
      if ( *((_QWORD *)v51 + 2) )
      {
        v53 = (unsigned __int64 *)QMapNode<unsigned int,QPair<QObject *,QByteArray>>::copy(*((_QWORD *)v51 + 2), v50);
        *((_QWORD *)v52 + 2) = v53;
        *v53 = ((unsigned __int64)v52 + 8) | *v53 & 3;
        v51 = *((QtPrivate::RefCount **)this + 24);
      }
      if ( !(unsigned __int8)QtPrivate::RefCount::deref(v51) )
        QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(*((QMapDataBase **)this + 24));
      *((_QWORD *)this + 24) = v52;
      v21 = v52;
      QMapDataBase::recalcMostLeftNode(v52);
      v19 = *((QMapDataBase **)this + 24);
    }
    v31 = *((_QWORD *)v19 + 2);
    if ( v31 )
    {
      v21 = (QMapDataBase *)ptrc;
      v32 = 0;
      while ( 1 )
      {
        v33 = *(_QWORD *)(v31 + 8);
        v34 = *(_QWORD *)(v31 + 16);
        if ( ptrc <= *(_DWORD *)(v31 + 24) )
        {
          while ( v33 )
          {
            v32 = v31;
            v31 = v33;
            v33 = *(_QWORD *)(v33 + 8);
            v34 = *(_QWORD *)(v31 + 16);
            if ( ptrc > *(_DWORD *)(v31 + 24) )
              goto LABEL_65;
          }
          goto LABEL_69;
        }
LABEL_65:
        if ( !v34 )
          break;
        v31 = v34;
      }
      if ( !v32 )
        goto LABEL_91;
      v31 = v32;
LABEL_69:
      v35 = (QMapDataBase **)(v31 + 32);
      if ( ptrc >= *(_DWORD *)(v31 + 24) )
        goto LABEL_70;
    }
LABEL_91:
    v87[0] = nullptr;
    v87[1] = (QtPrivate::RefCount *)&QArrayData::shared_null;
    if ( *(_DWORD *)v19 > 1u )
    {
      v62 = QMapDataBase::createData(v21);
      v63 = *((QtPrivate::RefCount **)this + 24);
      v64 = (QMapDataBase *)v62;
      if ( *((_QWORD *)v63 + 2) )
      {
        v65 = (unsigned __int64 *)QMapNode<unsigned int,QPair<QObject *,QByteArray>>::copy(*((_QWORD *)v63 + 2), v62);
        *((_QWORD *)v64 + 2) = v65;
        *v65 = ((unsigned __int64)v64 + 8) | *v65 & 3;
        v63 = *((QtPrivate::RefCount **)this + 24);
      }
      if ( !(unsigned __int8)QtPrivate::RefCount::deref(v63) )
        QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(*((QMapDataBase **)this + 24));
      *((_QWORD *)this + 24) = v64;
      QMapDataBase::recalcMostLeftNode(v64);
      v19 = *((QMapDataBase **)this + 24);
    }
    v46 = *((QMapNodeBase **)v19 + 2);
    if ( !v46 )
    {
      v46 = (QMapDataBase *)((char *)v19 + 8);
      LOBYTE(v70) = 1;
LABEL_126:
      v76 = (__m128i *)QMapDataBase::createNode(v19, 48, 8, v46, v70);
      v76[1].m128i_i32[2] = ptrc;
      v71 = v87[1];
      v76[2] = _mm_load_si128((const __m128i *)v87);
      QtPrivate::RefCount::ref(v71);
      v72 = v76;
      goto LABEL_127;
    }
    v47 = nullptr;
    while ( 2 )
    {
      v48 = *((_QWORD *)v46 + 1);
      v49 = *((QMapNodeBase **)v46 + 2);
      if ( ptrc <= *((_DWORD *)v46 + 6) )
      {
        if ( !v48 )
        {
          v47 = v46;
          v70 = 1;
          goto LABEL_125;
        }
        v49 = *((QMapNodeBase **)v46 + 1);
        v47 = v46;
        goto LABEL_95;
      }
      if ( v49 )
      {
LABEL_95:
        v46 = v49;
        continue;
      }
      break;
    }
    v70 = 0;
    if ( !v47 )
      goto LABEL_126;
LABEL_125:
    if ( ptrc < *((_DWORD *)v47 + 6) )
      goto LABEL_126;
    v78 = (__m128i *)v47;
    *((QtPrivate::RefCount **)v47 + 4) = v87[0];
    QByteArray::operator=((char *)v47 + 40, &v87[1], v48, v46, v70);
    v72 = v78;
LABEL_127:
    v77 = (QMapDataBase **)&v72[2];
    QByteArray::~QByteArray(&v87[1]);
    v35 = v77;
LABEL_70:
    v36 = *v35;
    QMetaObject::invokeMethod(
      *v35,
      v30,
      0,
      0,
      0,
      v35,
      v75.m128i_i64[0],
      v75.m128i_i64[1],
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0);
    v37 = *((QMapDataBase **)this + 24);
    if ( *(_DWORD *)v37 > 1u )
    {
      v58 = QMapDataBase::createData(v36);
      v59 = *((QtPrivate::RefCount **)this + 24);
      v60 = (QMapDataBase *)v58;
      if ( *((_QWORD *)v59 + 2) )
      {
        v61 = (unsigned __int64 *)QMapNode<unsigned int,QPair<QObject *,QByteArray>>::copy(*((_QWORD *)v59 + 2), v58);
        *((_QWORD *)v60 + 2) = v61;
        *v61 = ((unsigned __int64)v60 + 8) | *v61 & 3;
        v59 = *((QtPrivate::RefCount **)this + 24);
      }
      if ( !(unsigned __int8)QtPrivate::RefCount::deref(v59) )
        QMapData<unsigned int,QPair<QObject *,QByteArray>>::destroy(*((QMapDataBase **)this + 24));
      *((_QWORD *)this + 24) = v60;
      QMapDataBase::recalcMostLeftNode(v60);
      goto LABEL_82;
    }
    while ( 2 )
    {
      v38 = *((_QWORD *)v37 + 2);
      if ( v38 )
      {
        v39 = 0;
        while ( 1 )
        {
          v40 = *(_QWORD *)(v38 + 8);
          v41 = *(_QWORD *)(v38 + 16);
          if ( ptrc <= *(_DWORD *)(v38 + 24) )
          {
            while ( v40 )
            {
              v39 = v38;
              v38 = v40;
              v40 = *(_QWORD *)(v40 + 8);
              v41 = *(_QWORD *)(v38 + 16);
              if ( ptrc > *(_DWORD *)(v38 + 24) )
                goto LABEL_76;
            }
            goto LABEL_80;
          }
LABEL_76:
          if ( !v41 )
            break;
          v38 = v41;
        }
        if ( !v39 )
          break;
        v38 = v39;
LABEL_80:
        if ( ptrc >= *(_DWORD *)(v38 + 24) )
        {
          QByteArray::~QByteArray((void *)(v38 + 40));
          QMapDataBase::freeNodeAndRebalance(v37, (QMapNodeBase *)v38);
LABEL_82:
          v37 = *((QMapDataBase **)this + 24);
          continue;
        }
      }
      break;
    }
LABEL_31:
    QDataStream::~QDataStream((QDataStream *)v88);
LABEL_20:
    v11 = v84;
    if ( *v84 )
    {
      if ( *v84 == -1 )
        continue;
      v12 = _InterlockedSub(v84, 1u);
      v11 = v84;
      if ( v12 )
        continue;
    }
    QArrayData::deallocate(v11, 1, 8);
  }
}
