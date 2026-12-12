// EA 0x4fb2d0 vpnSession::createTunnels(QByteArray)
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
  QtPrivate::RefCount **v23; // rsi
  int v24; // edx
  _QWORD *v25; // rdi
  QMetaObject::Connection *v26; // rbx
  QtPrivate::RefCount **v27; // r13
  char v28; // r9
  QMetaObject::Connection *v29; // rax
  unsigned int v30; // r12d
  unsigned int v32; // eax
  unsigned int v33; // r8d
  QMetaObject::Connection *v34; // rdx
  QMetaObject::Connection *v35; // rsi
  char v36; // al
  __int64 v37; // rax
  __int64 v38; // rax
  __int64 *v39; // rbx
  void **v40; // r8
  QMapNodeBase *v41; // r13
  QMapNodeBase *v42; // rbx
  QMapNodeBase *v43; // rax
  char v44; // r8
  bool v45; // r8
  __int64 v46; // rax
  QtPrivate::RefCount *v47; // rdi
  QMapDataBase *Data; // rax
  __int64 *v49; // rdi
  QMapDataBase *v50; // r13
  unsigned __int64 *v51; // rax
  void *v52; // rax
  QtPrivate::RefCount *v53; // rdi
  QMapDataBase *v54; // rax
  __int64 *v55; // rdi
  QMapDataBase *v56; // r13
  unsigned __int64 *v57; // rax
  unsigned int v58; // ecx
  __int64 v59; // rdx
  void **v60; // rax
  char v61; // al
  QMetaObject::Connection *v62; // [rsp+8h] [rbp-C0h]
  bool v63; // [rsp+8h] [rbp-C0h]
  QMetaObject::Connection *v64; // [rsp+10h] [rbp-B8h]
  char v65; // [rsp+10h] [rbp-B8h]
  QMetaObject::Connection *v66; // [rsp+10h] [rbp-B8h]
  QMetaObject::Connection *Node; // [rsp+10h] [rbp-B8h]
  unsigned int v68; // [rsp+20h] [rbp-A8h]
  void **p_ptr; // [rsp+20h] [rbp-A8h]
  unsigned int v70; // [rsp+20h] [rbp-A8h]
  unsigned int v71; // [rsp+28h] [rbp-A0h]
  void *ptr; // [rsp+30h] [rbp-98h] BYREF
  QtPrivate::RefCount *v73; // [rsp+38h] [rbp-90h] BYREF
  __int64 v74; // [rsp+40h] [rbp-88h] BYREF
  __int64 v75; // [rsp+48h] [rbp-80h] BYREF
  _BYTE v76[16]; // [rsp+50h] [rbp-78h] BYREF
  void *v77[2]; // [rsp+60h] [rbp-68h] BYREF
  QtPrivate::RefCount *v78; // [rsp+70h] [rbp-58h] BYREF
  __int64 v79; // [rsp+78h] [rbp-50h]
  __int64 v80; // [rsp+80h] [rbp-48h]
  char *v81; // [rsp+88h] [rbp-40h]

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
  v78 = (QtPrivate::RefCount *)2;
  v79 = 0;
  v81 = "default";
  v80 = 0;
  QMessageLogger::debug((QMessageLogger *)&v75);
  v5 = v75;
  if ( *(int *)(v75 + 40) > 1 )
    *(_DWORD *)(v75 + 72) |= 1u;
  *(_BYTE *)(v5 + 32) = 0;
  QString::QString((QString *)v77, "  Vx%1 ");
  QString::arg(v76, v77, a1, 16, 16, 48);
  v6 = QDebug::operator<<(&v75, v76);
  QDebug::operator<<(v6, "Gateway config parsed succesfully");
  QString::~QString(v76);
  QString::~QString(v77);
  QDebug::~QDebug((QDebug *)&v75);
  ptr = &QHashData::shared_null;
  v78 = (QtPrivate::RefCount *)QJsonArray::operator[](a1 + 312, 0);
  v79 = v7;
  QJsonValueRef::toObject((QJsonValueRef *)v77);
  QJsonObject::QJsonObject((QJsonObject *)v76);
  QJsonObject::operator=(v76, v77);
  QJsonObject::~QJsonObject((QJsonObject *)v77);
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)&v73, (__int64)v76, v8);
  v9 = (QMetaObject::Connection *)&QHashData::shared_null;
  v10 = (QMetaObject::Connection *)&QHashData::shared_null;
  if ( unk_B19620 )
  {
    v32 = qHash((const QString *)&v73, *((_DWORD *)ptr + 9));
    v9 = (QMetaObject::Connection *)ptr;
    v33 = v32;
    v10 = (QMetaObject::Connection *)ptr;
    v34 = (QMetaObject::Connection *)(*((_QWORD *)ptr + 1) + 8LL * (v32 % unk_B19620));
    v35 = *(QMetaObject::Connection **)v34;
    if ( ptr != *(void **)v34 )
    {
      while ( 1 )
      {
        if ( v33 == *((_DWORD *)v35 + 2) )
        {
          v70 = v33;
          v66 = v34;
          v36 = operator==(&v73, (char *)v35 + 16, v34, v10);
          v10 = (QMetaObject::Connection *)ptr;
          v33 = v70;
          if ( v36 )
          {
            if ( *(void **)v66 != ptr )
            {
              v78 = (QtPrivate::RefCount *)2;
              v81 = "default";
              v79 = 0;
              v80 = 0;
              QMessageLogger::critical((QMessageLogger *)&v74);
              v37 = v74;
              if ( *(int *)(v74 + 40) > 1 )
                *(_DWORD *)(v74 + 72) |= 1u;
              *(_BYTE *)(v37 + 32) = 0;
              QString::QString((QString *)v77, "  Vx%1 ");
              QString::arg(&v75, v77, a1, 16, 16, 48);
              v38 = QDebug::operator<<(&v74, &v75);
              QDebug::operator<<(v38, "Can't create multiple dynamic tunnels with the same URI");
              v30 = 0;
              QString::~QString(&v75);
              QString::~QString(v77);
              QDebug::~QDebug((QDebug *)&v74);
              QString::~QString(&v73);
              QJsonObject::~QJsonObject((QJsonObject *)v76);
              goto LABEL_45;
            }
            v9 = (QMetaObject::Connection *)ptr;
            break;
          }
          v35 = *(QMetaObject::Connection **)v66;
        }
        v34 = v35;
        v35 = *(QMetaObject::Connection **)v35;
        if ( v35 == v10 )
        {
          v9 = (QMetaObject::Connection *)ptr;
          break;
        }
      }
    }
  }
  if ( *((_DWORD *)v10 + 4) > 1u )
  {
    v64 = (QMetaObject::Connection *)QHashData::detach_helper(
                                       v9,
                                       QHash<QString,QHashDummyValue>::duplicateNode,
                                       QHash<QString,QHashDummyValue>::deleteNode2,
                                       24,
                                       8);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)((char *)ptr + 16)) )
      QHashData::free_helper(ptr);
    ptr = v64;
    v11 = v64;
  }
  else
  {
    v64 = v9;
    v11 = v9;
  }
  v68 = *((_DWORD *)v11 + 8);
  v12 = qHash((const QString *)&v73, *((_DWORD *)v11 + 9));
  v13 = v68;
  v71 = v12;
  if ( !v68 )
  {
    p_ptr = &ptr;
    goto LABEL_73;
  }
  v14 = v12 % v68;
  v15 = *(QMetaObject::Connection **)(*((_QWORD *)v64 + 1) + 8 * v14);
  p_ptr = (void **)(*((_QWORD *)v64 + 1) + 8LL * (unsigned int)v14);
  if ( v15 != v64 )
  {
    while ( 1 )
    {
      if ( v71 == *((_DWORD *)v15 + 2) )
      {
        v64 = (QMetaObject::Connection *)ptr;
        if ( (unsigned __int8)operator==(&v73, (char *)v15 + 16, v14, v13) )
        {
          if ( ptr != *p_ptr )
            goto LABEL_16;
LABEL_73:
          v15 = v64;
LABEL_74:
          LODWORD(v13) = *((_DWORD *)v15 + 8);
          break;
        }
        v15 = (QMetaObject::Connection *)*p_ptr;
      }
      p_ptr = (void **)v15;
      v15 = *(QMetaObject::Connection **)v15;
      if ( v64 == v15 )
        goto LABEL_74;
    }
  }
  if ( *((_DWORD *)v15 + 5) >= (int)v13 )
  {
    QHashData::rehash(v15, *((__int16 *)v15 + 15) + 1);
    v15 = (QMetaObject::Connection *)ptr;
    p_ptr = &ptr;
    v58 = *((_DWORD *)ptr + 8);
    if ( v58 )
    {
      v59 = v71 % v58;
      v60 = (void **)(*((_QWORD *)ptr + 1) + 8 * v59);
      while ( 1 )
      {
        p_ptr = v60;
        v60 = (void **)*v60;
        if ( v60 == (void **)v15 )
          break;
        if ( v71 == *((_DWORD *)v60 + 2) )
        {
          v61 = operator==(&v73, v60 + 2, v59, v71);
          v15 = (QMetaObject::Connection *)ptr;
          if ( v61 )
            break;
          v60 = (void **)*p_ptr;
        }
      }
    }
  }
  Node = (QMetaObject::Connection *)QHashData::allocateNode(v15, 8);
  v52 = *p_ptr;
  *((_DWORD *)Node + 2) = v71;
  *(_QWORD *)Node = v52;
  v53 = v73;
  *((_QWORD *)Node + 2) = v73;
  QtPrivate::RefCount::ref(v53);
  *p_ptr = Node;
  ++*((_DWORD *)ptr + 5);
LABEL_16:
  QString::~QString(&v73);
  QJsonObject::~QJsonObject((QJsonObject *)v76);
  v78 = (QtPrivate::RefCount *)QJsonArray::operator[](a1 + 312, 0);
  v79 = v16;
  QJsonValueRef::toObject((QJsonValueRef *)v77);
  QJsonObject::QJsonObject((QJsonObject *)v76);
  QJsonObject::operator=(v76, v77);
  QJsonObject::~QJsonObject((QJsonObject *)v77);
  QSslConfiguration::QSslConfiguration((QSslConfiguration *)&v75, (const QSslConfiguration *)(a1 + 112));
  QJsonObject::QJsonObject((QJsonObject *)&v78, (const QJsonObject *)v76);
  gatewayConfig::getGatewayAddresses((gatewayConfig *)v77);
  v17 = operator new(0x158u);
  dynamicTunnel::dynamicTunnel(
    v17,
    (const QSslConfiguration *)&v75,
    (const QJsonObject *)&v78,
    (__int64 *)v77,
    *(_QWORD *)(a1 + 64),
    a1);
  v18 = v77[0];
  v19 = *((_DWORD *)v77[0] + 4);
  if ( !v19 || v19 != -1 && (v20 = _InterlockedSub((volatile signed __int32 *)v77[0] + 4, 1u), v18 = v77[0], !v20) )
    QHashData::free_helper(v18);
  QJsonObject::~QJsonObject((QJsonObject *)&v78);
  QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v75);
  if ( *(_BYTE *)(a1 + 200)
    || *(_QWORD *)(a1 + 336)
    && (QSslCertificate::digest((QCryptographicHash *)&v78),
        v65 = QList<QByteArray>::contains_impl(a1 + 208, &v78),
        QByteArray::~QByteArray(&v78),
        v65) )
  {
    *(_BYTE *)(v17 + 240) = 1;
  }
  *(_DWORD *)(v17 + 244) = *(_DWORD *)(a1 + 216);
  *(_QWORD *)(v17 + 248) = *(_QWORD *)(a1 + 228);
  *(_WORD *)(v17 + 264) = *(_WORD *)(a1 + 236);
  *(_WORD *)(v17 + 268) = *(_WORD *)(a1 + 238);
  QList<QString>::QList(v77, a1 + 72);
  if ( *(void **)(v17 + 176) != v77[0] )
  {
    QList<QString>::QList(&v78, v77);
    v21 = *(QtPrivate::RefCount **)(v17 + 176);
    *(_QWORD *)(v17 + 176) = v78;
    v78 = v21;
    QList<QString>::~QList(&v78);
  }
  QList<QString>::~QList(v77);
  v78 = *(QtPrivate::RefCount **)(a1 + 80);
  QtPrivate::RefCount::ref(v78);
  QString::operator=(v17 + 184);
  QString::~QString(&v78);
  QObject::connect(&v73, v17, "2stateChanged()", a1, "1onTunnelStatusChanged()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v73);
  QObject::connect(&v74, v17, "2destroyed(QObject*)", a1, "1onTunnelDeleted()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v74);
  QObject::connect(&v75, v17, "2openWebPage(QUrl)", a1, "1onTunnelOpenWebPage(QUrl)", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v75);
  QObject::connect(v77, v17, "2startCommand(QString)", a1, "1onTunnelStartCommand(QString)", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v77);
  v22 = *(void (__fastcall **)(__int64, QtPrivate::RefCount **))(*(_QWORD *)v17 + 120LL);
  QNetworkCookie::QNetworkCookie((QNetworkCookie *)&v78, (const QNetworkCookie *)(a1 + 256));
  v22(v17, &v78);
  QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&v78);
  v23 = (QtPrivate::RefCount **)v76;
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)&v78, (__int64)v76, v24);
  v25 = *(_QWORD **)(a1 + 328);
  if ( *(_DWORD *)v25 > 1u )
  {
    Data = (QMapDataBase *)QMapDataBase::createData((QMapDataBase *)v25);
    v49 = *(__int64 **)(a1 + 328);
    v50 = Data;
    if ( v49[2] )
    {
      v23 = (QtPrivate::RefCount **)Data;
      v51 = QMapNode<QString,dynamicTunnel *>::copy(v49[2], Data);
      *((_QWORD *)v50 + 2) = v51;
      *v51 = ((unsigned __int64)v50 + 8) | *v51 & 3;
      v49 = *(__int64 **)(a1 + 328);
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v49) )
      QMapData<QString,dynamicTunnel *>::destroy(*(QMapDataBase **)(a1 + 328), (QMapNodeBase *)v23);
    *(_QWORD *)(a1 + 328) = v50;
    QMapDataBase::recalcMostLeftNode(v50);
    v25 = *(_QWORD **)(a1 + 328);
  }
  v62 = nullptr;
  v26 = (QMetaObject::Connection *)v25[2];
  if ( !v26 )
    goto LABEL_52;
  while ( 1 )
  {
    v27 = (QtPrivate::RefCount **)((char *)v26 + 24);
    v23 = &v78;
    v28 = operator<((char *)v26 + 24, &v78);
    v29 = *((QMetaObject::Connection **)v26 + 1);
    if ( v28 )
      break;
    if ( !v29 )
      goto LABEL_49;
    v62 = v26;
LABEL_29:
    v26 = v29;
  }
  if ( *((_QWORD *)v26 + 2) )
  {
    v29 = *((QMetaObject::Connection **)v26 + 2);
    goto LABEL_29;
  }
  if ( !v62 )
    goto LABEL_51;
  v26 = v62;
  v27 = (QtPrivate::RefCount **)((char *)v62 + 24);
LABEL_49:
  v23 = v27;
  v39 = (__int64 *)((char *)v26 + 32);
  if ( !(unsigned __int8)operator<(&v78, v27) )
    goto LABEL_50;
LABEL_51:
  v25 = *(_QWORD **)(a1 + 328);
LABEL_52:
  if ( *(_DWORD *)v25 > 1u )
  {
    v54 = (QMapDataBase *)QMapDataBase::createData((QMapDataBase *)v25);
    v55 = *(__int64 **)(a1 + 328);
    v56 = v54;
    if ( v55[2] )
    {
      v23 = (QtPrivate::RefCount **)v54;
      v57 = QMapNode<QString,dynamicTunnel *>::copy(v55[2], v54);
      *((_QWORD *)v56 + 2) = v57;
      *v57 = ((unsigned __int64)v56 + 8) | *v57 & 3;
      v55 = *(__int64 **)(a1 + 328);
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v55) )
      QMapData<QString,dynamicTunnel *>::destroy(*(QMapDataBase **)(a1 + 328), (QMapNodeBase *)v23);
    *(_QWORD *)(a1 + 328) = v56;
    QMapDataBase::recalcMostLeftNode(v56);
    v25 = *(_QWORD **)(a1 + 328);
  }
  v41 = (QMapNodeBase *)v25[2];
  if ( !v41 )
  {
    v41 = (QMapNodeBase *)(v25 + 1);
    v45 = 1;
    goto LABEL_63;
  }
  v42 = nullptr;
  while ( 2 )
  {
    v44 = operator<((char *)v41 + 24, &v78);
    v43 = *((QMapNodeBase **)v41 + 1);
    if ( !v44 )
    {
      v42 = v41;
      if ( !v43 )
      {
        v45 = 1;
        goto LABEL_61;
      }
      goto LABEL_57;
    }
    if ( *((_QWORD *)v41 + 2) )
    {
      v43 = *((QMapNodeBase **)v41 + 2);
LABEL_57:
      v41 = v43;
      continue;
    }
    break;
  }
  v45 = 0;
  if ( !v42 )
  {
    v25 = *(_QWORD **)(a1 + 328);
    goto LABEL_63;
  }
LABEL_61:
  v63 = v45;
  if ( !(unsigned __int8)operator<(&v78, (char *)v42 + 24) )
    goto LABEL_64;
  v25 = *(_QWORD **)(a1 + 328);
  v45 = v63;
LABEL_63:
  v46 = QMapDataBase::createNode((QMapDataBase *)v25, 40, 8, v41, v45);
  v47 = v78;
  v42 = (QMapNodeBase *)v46;
  *(_QWORD *)(v46 + 24) = v78;
  QtPrivate::RefCount::ref(v47);
LABEL_64:
  *((_QWORD *)v42 + 4) = 0;
  v39 = (__int64 *)((char *)v42 + 32);
LABEL_50:
  *v39 = v17;
  QString::~QString(&v78);
  QJsonObject::~QJsonObject((QJsonObject *)v76);
  QMetaObject::activate((QMetaObject *)a1, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)7, 0, v40);
  v30 = 1;
LABEL_45:
  if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)((char *)ptr + 16)) )
    QHashData::free_helper(ptr);
  return v30;
}
