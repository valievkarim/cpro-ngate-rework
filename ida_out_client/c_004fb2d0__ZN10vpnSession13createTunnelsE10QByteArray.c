// EA 0x4fb2d0 _ZN10vpnSession13createTunnelsE10QByteArray
__int64 __fastcall vpnSession::createTunnels(__int64 a1, QByteArray *a2)
{
  __int64 v3; // rbx
  QReadWriteLock *v4; // rdi
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // rdx
  int v8; // edx
  QMetaObject::Connection *v9; // r9
  QMetaObject::Connection *v10; // rcx
  QMetaObject::Connection *v11; // rsi
  unsigned int v12; // eax
  __int64 v13; // rcx
  __int64 v14; // rdx
  QMetaObject::Connection *v15; // rdi
  __int64 v16; // rdx
  __int64 v17; // r14
  void *v18; // rdi
  int v19; // eax
  signed __int32 v20; // et0
  QtPrivate::RefCount *v21; // rdx
  void (__fastcall *v22)(__int64, QtPrivate::RefCount **); // rbx
  int v23; // edx
  _QWORD *v24; // rdi
  QMetaObject::Connection *v25; // rbx
  char *v26; // r13
  char v27; // r9
  QMetaObject::Connection *v28; // rax
  unsigned int v29; // r12d
  unsigned int v31; // eax
  unsigned int v32; // r8d
  QMetaObject::Connection *v33; // rdx
  QMetaObject::Connection *v34; // rsi
  char v35; // al
  __int64 v36; // rax
  __int64 v37; // rax
  __int64 *v38; // rbx
  void **v39; // r8
  QMapNodeBase *v40; // r13
  QMapNodeBase *v41; // rbx
  QMapNodeBase *v42; // rax
  char v43; // r8
  bool v44; // r8
  __int64 v45; // rax
  QtPrivate::RefCount *v46; // rdi
  __int64 Data; // rax
  QtPrivate::RefCount *v48; // rdi
  QMapDataBase *v49; // r13
  unsigned __int64 *v50; // rax
  void *v51; // rax
  QtPrivate::RefCount *v52; // rdi
  __int64 v53; // rax
  QtPrivate::RefCount *v54; // rdi
  QMapDataBase *v55; // r13
  unsigned __int64 *v56; // rax
  unsigned int v57; // ecx
  __int64 v58; // rdx
  void **v59; // rax
  char v60; // al
  QMetaObject::Connection *v61; // [rsp+8h] [rbp-C0h]
  bool v62; // [rsp+8h] [rbp-C0h]
  QMetaObject::Connection *v63; // [rsp+10h] [rbp-B8h]
  char v64; // [rsp+10h] [rbp-B8h]
  QMetaObject::Connection *v65; // [rsp+10h] [rbp-B8h]
  QMetaObject::Connection *Node; // [rsp+10h] [rbp-B8h]
  unsigned int v67; // [rsp+20h] [rbp-A8h]
  void **p_ptr; // [rsp+20h] [rbp-A8h]
  unsigned int v69; // [rsp+20h] [rbp-A8h]
  unsigned int v70; // [rsp+28h] [rbp-A0h]
  void *ptr; // [rsp+30h] [rbp-98h] BYREF
  QtPrivate::RefCount *v72; // [rsp+38h] [rbp-90h] BYREF
  __int64 v73; // [rsp+40h] [rbp-88h] BYREF
  __int64 v74; // [rsp+48h] [rbp-80h] BYREF
  _BYTE v75[16]; // [rsp+50h] [rbp-78h] BYREF
  void *v76[2]; // [rsp+60h] [rbp-68h] BYREF
  QtPrivate::RefCount *v77; // [rsp+70h] [rbp-58h] BYREF
  __int64 v78; // [rsp+78h] [rbp-50h]
  __int64 v79; // [rsp+80h] [rbp-48h]
  char *v80; // [rsp+88h] [rbp-40h]

  v3 = a1 + 16;
  if ( (a1 & 1) == 0 )
  {
    v3 |= 1uLL;
    QReadWriteLock::lockForWrite((QReadWriteLock *)((a1 + 16) & 0xFFFFFFFFFFFFFFFELL));
  }
  v4 = (QReadWriteLock *)(v3 & 0xFFFFFFFFFFFFFFFELL);
  if ( !(unsigned __int8)gatewayConfig::parseFromJSon((gatewayConfig *)(a1 + 272), a2) )
  {
    QReadWriteLock::unlock(v4);
    return 0;
  }
  QReadWriteLock::unlock(v4);
  v77 = (QtPrivate::RefCount *)2;
  v78 = 0;
  v80 = "default";
  v79 = 0;
  QMessageLogger::debug((QMessageLogger *)&v74);
  v5 = v74;
  if ( *(int *)(v74 + 40) > 1 )
    *(_DWORD *)(v74 + 72) |= 1u;
  *(_BYTE *)(v5 + 32) = 0;
  QString::QString((QString *)v76, "  Vx%1 ");
  QString::arg(v75, v76, a1, 16, 16, 48);
  v6 = QDebug::operator<<(&v74, v75);
  QDebug::operator<<(v6, "Gateway config parsed succesfully");
  QString::~QString(v75);
  QString::~QString(v76);
  QDebug::~QDebug((QDebug *)&v74);
  ptr = &QHashData::shared_null;
  v77 = (QtPrivate::RefCount *)QJsonArray::operator[](a1 + 312, 0);
  v78 = v7;
  QJsonValueRef::toObject((QJsonValueRef *)v76);
  QJsonObject::QJsonObject((QJsonObject *)v75);
  QJsonObject::operator=(v75, v76);
  QJsonObject::~QJsonObject((QJsonObject *)v76);
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)&v72, (__int64)v75, v8);
  v9 = (QMetaObject::Connection *)&QHashData::shared_null;
  v10 = (QMetaObject::Connection *)&QHashData::shared_null;
  if ( unk_B19620 )
  {
    v31 = qHash((const QString *)&v72, *((_DWORD *)ptr + 9));
    v9 = (QMetaObject::Connection *)ptr;
    v32 = v31;
    v10 = (QMetaObject::Connection *)ptr;
    v33 = (QMetaObject::Connection *)(*((_QWORD *)ptr + 1) + 8LL * (v31 % unk_B19620));
    v34 = *(QMetaObject::Connection **)v33;
    if ( ptr != *(void **)v33 )
    {
      while ( 1 )
      {
        if ( v32 == *((_DWORD *)v34 + 2) )
        {
          v69 = v32;
          v65 = v33;
          v35 = operator==(&v72, (char *)v34 + 16, v33, v10);
          v10 = (QMetaObject::Connection *)ptr;
          v32 = v69;
          if ( v35 )
          {
            if ( *(void **)v65 != ptr )
            {
              v77 = (QtPrivate::RefCount *)2;
              v80 = "default";
              v78 = 0;
              v79 = 0;
              QMessageLogger::critical((QMessageLogger *)&v73);
              v36 = v73;
              if ( *(int *)(v73 + 40) > 1 )
                *(_DWORD *)(v73 + 72) |= 1u;
              *(_BYTE *)(v36 + 32) = 0;
              QString::QString((QString *)v76, "  Vx%1 ");
              QString::arg(&v74, v76, a1, 16, 16, 48);
              v37 = QDebug::operator<<(&v73, &v74);
              QDebug::operator<<(v37, "Can't create multiple dynamic tunnels with the same URI");
              v29 = 0;
              QString::~QString(&v74);
              QString::~QString(v76);
              QDebug::~QDebug((QDebug *)&v73);
              QString::~QString(&v72);
              QJsonObject::~QJsonObject((QJsonObject *)v75);
              goto LABEL_45;
            }
            v9 = (QMetaObject::Connection *)ptr;
            break;
          }
          v34 = *(QMetaObject::Connection **)v65;
        }
        v33 = v34;
        v34 = *(QMetaObject::Connection **)v34;
        if ( v34 == v10 )
        {
          v9 = (QMetaObject::Connection *)ptr;
          break;
        }
      }
    }
  }
  if ( *((_DWORD *)v10 + 4) > 1u )
  {
    v63 = (QMetaObject::Connection *)QHashData::detach_helper(
                                       v9,
                                       QHash<QString,QHashDummyValue>::duplicateNode,
                                       QHash<QString,QHashDummyValue>::deleteNode2,
                                       24,
                                       8);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)((char *)ptr + 16)) )
      QHashData::free_helper(ptr);
    ptr = v63;
    v11 = v63;
  }
  else
  {
    v63 = v9;
    v11 = v9;
  }
  v67 = *((_DWORD *)v11 + 8);
  v12 = qHash((const QString *)&v72, *((_DWORD *)v11 + 9));
  v13 = v67;
  v70 = v12;
  if ( !v67 )
  {
    p_ptr = &ptr;
    goto LABEL_73;
  }
  v14 = v12 % v67;
  v15 = *(QMetaObject::Connection **)(*((_QWORD *)v63 + 1) + 8 * v14);
  p_ptr = (void **)(*((_QWORD *)v63 + 1) + 8LL * (unsigned int)v14);
  if ( v15 != v63 )
  {
    while ( 1 )
    {
      if ( v70 == *((_DWORD *)v15 + 2) )
      {
        v63 = (QMetaObject::Connection *)ptr;
        if ( (unsigned __int8)operator==(&v72, (char *)v15 + 16, v14, v13) )
        {
          if ( ptr != *p_ptr )
            goto LABEL_16;
LABEL_73:
          v15 = v63;
LABEL_74:
          LODWORD(v13) = *((_DWORD *)v15 + 8);
          break;
        }
        v15 = (QMetaObject::Connection *)*p_ptr;
      }
      p_ptr = (void **)v15;
      v15 = *(QMetaObject::Connection **)v15;
      if ( v63 == v15 )
        goto LABEL_74;
    }
  }
  if ( *((_DWORD *)v15 + 5) >= (int)v13 )
  {
    QHashData::rehash(v15, *((__int16 *)v15 + 15) + 1);
    v15 = (QMetaObject::Connection *)ptr;
    p_ptr = &ptr;
    v57 = *((_DWORD *)ptr + 8);
    if ( v57 )
    {
      v58 = v70 % v57;
      v59 = (void **)(*((_QWORD *)ptr + 1) + 8 * v58);
      while ( 1 )
      {
        p_ptr = v59;
        v59 = (void **)*v59;
        if ( v59 == (void **)v15 )
          break;
        if ( v70 == *((_DWORD *)v59 + 2) )
        {
          v60 = operator==(&v72, v59 + 2, v58, v70);
          v15 = (QMetaObject::Connection *)ptr;
          if ( v60 )
            break;
          v59 = (void **)*p_ptr;
        }
      }
    }
  }
  Node = (QMetaObject::Connection *)QHashData::allocateNode(v15, 8);
  v51 = *p_ptr;
  *((_DWORD *)Node + 2) = v70;
  *(_QWORD *)Node = v51;
  v52 = v72;
  *((_QWORD *)Node + 2) = v72;
  QtPrivate::RefCount::ref(v52);
  *p_ptr = Node;
  ++*((_DWORD *)ptr + 5);
LABEL_16:
  QString::~QString(&v72);
  QJsonObject::~QJsonObject((QJsonObject *)v75);
  v77 = (QtPrivate::RefCount *)QJsonArray::operator[](a1 + 312, 0);
  v78 = v16;
  QJsonValueRef::toObject((QJsonValueRef *)v76);
  QJsonObject::QJsonObject((QJsonObject *)v75);
  QJsonObject::operator=(v75, v76);
  QJsonObject::~QJsonObject((QJsonObject *)v76);
  QSslConfiguration::QSslConfiguration((QSslConfiguration *)&v74, (const QSslConfiguration *)(a1 + 112));
  QJsonObject::QJsonObject((QJsonObject *)&v77, (const QJsonObject *)v75);
  gatewayConfig::getGatewayAddresses((gatewayConfig *)v76);
  v17 = operator new(0x158u);
  dynamicTunnel::dynamicTunnel(v17, &v74, &v77, v76, *(_QWORD *)(a1 + 64), a1);
  v18 = v76[0];
  v19 = *((_DWORD *)v76[0] + 4);
  if ( !v19 || v19 != -1 && (v20 = _InterlockedSub((volatile signed __int32 *)v76[0] + 4, 1u), v18 = v76[0], !v20) )
    QHashData::free_helper(v18);
  QJsonObject::~QJsonObject((QJsonObject *)&v77);
  QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v74);
  if ( *(_BYTE *)(a1 + 200)
    || *(_QWORD *)(a1 + 336)
    && (QSslCertificate::digest((QCryptographicHash *)&v77),
        v64 = QList<QByteArray>::contains_impl(a1 + 208, &v77),
        QByteArray::~QByteArray(&v77),
        v64) )
  {
    *(_BYTE *)(v17 + 240) = 1;
  }
  *(_DWORD *)(v17 + 244) = *(_DWORD *)(a1 + 216);
  *(_QWORD *)(v17 + 248) = *(_QWORD *)(a1 + 228);
  *(_WORD *)(v17 + 264) = *(_WORD *)(a1 + 236);
  *(_WORD *)(v17 + 268) = *(_WORD *)(a1 + 238);
  QList<QString>::QList(v76, a1 + 72);
  if ( *(void **)(v17 + 176) != v76[0] )
  {
    QList<QString>::QList(&v77, v76);
    v21 = *(QtPrivate::RefCount **)(v17 + 176);
    *(_QWORD *)(v17 + 176) = v77;
    v77 = v21;
    QList<QString>::~QList(&v77);
  }
  QList<QString>::~QList(v76);
  v77 = *(QtPrivate::RefCount **)(a1 + 80);
  QtPrivate::RefCount::ref(v77);
  QString::operator=(v17 + 184);
  QString::~QString(&v77);
  QObject::connect(&v72, v17, "2stateChanged()", a1, "1onTunnelStatusChanged()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v72);
  QObject::connect(&v73, v17, "2destroyed(QObject*)", a1, "1onTunnelDeleted()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v73);
  QObject::connect(&v74, v17, "2openWebPage(QUrl)", a1, "1onTunnelOpenWebPage(QUrl)", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v74);
  QObject::connect(v76, v17, "2startCommand(QString)", a1, "1onTunnelStartCommand(QString)", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v76);
  v22 = *(void (__fastcall **)(__int64, QtPrivate::RefCount **))(*(_QWORD *)v17 + 120LL);
  QNetworkCookie::QNetworkCookie((QNetworkCookie *)&v77, (const QNetworkCookie *)(a1 + 256));
  v22(v17, &v77);
  QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&v77);
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)&v77, (__int64)v75, v23);
  v24 = *(_QWORD **)(a1 + 328);
  if ( *(_DWORD *)v24 > 1u )
  {
    Data = QMapDataBase::createData((QMapDataBase *)v24);
    v48 = *(QtPrivate::RefCount **)(a1 + 328);
    v49 = (QMapDataBase *)Data;
    if ( *((_QWORD *)v48 + 2) )
    {
      v50 = (unsigned __int64 *)QMapNode<QString,dynamicTunnel *>::copy(*((_QWORD *)v48 + 2), Data);
      *((_QWORD *)v49 + 2) = v50;
      *v50 = ((unsigned __int64)v49 + 8) | *v50 & 3;
      v48 = *(QtPrivate::RefCount **)(a1 + 328);
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref(v48) )
      QMapData<QString,dynamicTunnel *>::destroy(*(QMapDataBase **)(a1 + 328));
    *(_QWORD *)(a1 + 328) = v49;
    QMapDataBase::recalcMostLeftNode(v49);
    v24 = *(_QWORD **)(a1 + 328);
  }
  v61 = nullptr;
  v25 = (QMetaObject::Connection *)v24[2];
  if ( !v25 )
    goto LABEL_52;
  while ( 1 )
  {
    v26 = (char *)v25 + 24;
    v27 = operator<((char *)v25 + 24, &v77);
    v28 = *((QMetaObject::Connection **)v25 + 1);
    if ( v27 )
      break;
    if ( !v28 )
      goto LABEL_49;
    v61 = v25;
LABEL_29:
    v25 = v28;
  }
  if ( *((_QWORD *)v25 + 2) )
  {
    v28 = *((QMetaObject::Connection **)v25 + 2);
    goto LABEL_29;
  }
  if ( !v61 )
    goto LABEL_51;
  v25 = v61;
  v26 = (char *)v61 + 24;
LABEL_49:
  v38 = (__int64 *)((char *)v25 + 32);
  if ( !(unsigned __int8)operator<(&v77, v26) )
    goto LABEL_50;
LABEL_51:
  v24 = *(_QWORD **)(a1 + 328);
LABEL_52:
  if ( *(_DWORD *)v24 > 1u )
  {
    v53 = QMapDataBase::createData((QMapDataBase *)v24);
    v54 = *(QtPrivate::RefCount **)(a1 + 328);
    v55 = (QMapDataBase *)v53;
    if ( *((_QWORD *)v54 + 2) )
    {
      v56 = (unsigned __int64 *)QMapNode<QString,dynamicTunnel *>::copy(*((_QWORD *)v54 + 2), v53);
      *((_QWORD *)v55 + 2) = v56;
      *v56 = ((unsigned __int64)v55 + 8) | *v56 & 3;
      v54 = *(QtPrivate::RefCount **)(a1 + 328);
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref(v54) )
      QMapData<QString,dynamicTunnel *>::destroy(*(QMapDataBase **)(a1 + 328));
    *(_QWORD *)(a1 + 328) = v55;
    QMapDataBase::recalcMostLeftNode(v55);
    v24 = *(_QWORD **)(a1 + 328);
  }
  v40 = (QMapNodeBase *)v24[2];
  if ( !v40 )
  {
    v40 = (QMapNodeBase *)(v24 + 1);
    v44 = 1;
    goto LABEL_63;
  }
  v41 = nullptr;
  while ( 2 )
  {
    v43 = operator<((char *)v40 + 24, &v77);
    v42 = *((QMapNodeBase **)v40 + 1);
    if ( !v43 )
    {
      v41 = v40;
      if ( !v42 )
      {
        v44 = 1;
        goto LABEL_61;
      }
      goto LABEL_57;
    }
    if ( *((_QWORD *)v40 + 2) )
    {
      v42 = *((QMapNodeBase **)v40 + 2);
LABEL_57:
      v40 = v42;
      continue;
    }
    break;
  }
  v44 = 0;
  if ( !v41 )
  {
    v24 = *(_QWORD **)(a1 + 328);
    goto LABEL_63;
  }
LABEL_61:
  v62 = v44;
  if ( !(unsigned __int8)operator<(&v77, (char *)v41 + 24) )
    goto LABEL_64;
  v24 = *(_QWORD **)(a1 + 328);
  v44 = v62;
LABEL_63:
  v45 = QMapDataBase::createNode((QMapDataBase *)v24, 40, 8, v40, v44);
  v46 = v77;
  v41 = (QMapNodeBase *)v45;
  *(_QWORD *)(v45 + 24) = v77;
  QtPrivate::RefCount::ref(v46);
LABEL_64:
  *((_QWORD *)v41 + 4) = 0;
  v38 = (__int64 *)((char *)v41 + 32);
LABEL_50:
  *v38 = v17;
  QString::~QString(&v77);
  QJsonObject::~QJsonObject((QJsonObject *)v75);
  QMetaObject::activate((QMetaObject *)a1, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)7, 0, v39);
  v29 = 1;
LABEL_45:
  if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)((char *)ptr + 16)) )
    QHashData::free_helper(ptr);
  return v29;
}
