// EA 0x512b20 _ZN13dynamicTunnel25constructConfigurationCmdEv
__int64 __fastcall dynamicTunnel::constructConfigurationCmd(dynamicTunnel *this)
{
  QJsonValueRef *v1; // r12
  __int64 v2; // rdx
  __int64 v3; // rdx
  unsigned __int16 v4; // ax
  __int64 v5; // rdx
  unsigned __int16 v6; // bx
  unsigned __int16 TunnelInterfaceMetric; // ax
  unsigned __int16 TunnelRouteMetric; // ax
  __int64 v9; // rdx
  dynamicTunnel *v10; // r14
  unsigned int *v11; // rbx
  unsigned int v12; // eax
  dynamicTunnel *v13; // r14
  unsigned int v14; // ebx
  unsigned int v15; // ecx
  dynamicTunnel **v16; // r15
  dynamicTunnel *v17; // rax
  char v18; // r8
  __int64 v19; // rdx
  __int64 *v20; // rax
  __int64 *v21; // rdx
  __int64 v22; // r15
  unsigned int v23; // ebx
  int v24; // edx
  __int64 v25; // rdx
  unsigned int v26; // ebx
  int v27; // edx
  int v28; // edx
  __int64 v29; // rdx
  __int64 v30; // rdx
  __int64 v31; // rdx
  int v32; // edx
  __int64 v33; // rax
  QMapDataBase *v34; // rbx
  __int64 v35; // rbx
  __int64 v36; // r12
  __int64 v37; // rbx
  char v38; // r9
  __int64 v39; // rax
  __int64 Node; // r14
  dynamicTunnel *v41; // rax
  __int64 v42; // r8
  __int64 v43; // rbx
  int v44; // eax
  int v45; // edx
  int v46; // edx
  __int64 v47; // rdx
  __int64 v48; // rdx
  __int64 v49; // rdx
  int v50; // edx
  __int64 v51; // rax
  QMapDataBase *v52; // rbx
  __int64 v53; // r14
  __int64 v54; // rbx
  __int64 v55; // r15
  char v56; // r8
  __int64 v57; // rax
  __int64 v58; // r14
  int v59; // eax
  int v60; // edx
  QMapNodeBase *v61; // rsi
  QMapDataBase *v62; // rbx
  signed __int32 v63; // et0
  __int64 v64; // rdx
  int v65; // r15d
  __int64 v66; // rbx
  int v67; // edx
  __int64 v68; // rdx
  __int64 v69; // rdx
  int v70; // edx
  __int64 v71; // rdx
  __int64 v72; // rdx
  int v73; // r15d
  __int64 v74; // rbx
  int v75; // edx
  __int64 v76; // rdx
  __int64 v77; // rdx
  int v78; // edx
  dynamicTunnel *v79; // rdi
  int v80; // eax
  signed __int32 v81; // et0
  _QWORD *v83; // r15
  _QWORD *v84; // r14
  _QWORD *v85; // r14
  unsigned int v86; // ecx
  dynamicTunnel *v87; // rax
  char v88; // al
  QHostAddress *v89; // [rsp+10h] [rbp-148h]
  __int64 v90; // [rsp+18h] [rbp-140h]
  dynamicTunnelConfig *v91; // [rsp+20h] [rbp-138h]
  __int64 v92; // [rsp+28h] [rbp-130h]
  QVariant *v93; // [rsp+60h] [rbp-F8h]
  __int64 v94; // [rsp+68h] [rbp-F0h]
  __int64 v95; // [rsp+78h] [rbp-E0h]
  dynamicTunnel *v96; // [rsp+80h] [rbp-D8h] BYREF
  QMapDataBase *v97; // [rsp+88h] [rbp-D0h] BYREF
  char v98[8]; // [rsp+90h] [rbp-C8h] BYREF
  __int64 v99; // [rsp+98h] [rbp-C0h] BYREF
  __int64 v100; // [rsp+A0h] [rbp-B8h] BYREF
  char v101[8]; // [rsp+A8h] [rbp-B0h] BYREF
  __int64 v102; // [rsp+B0h] [rbp-A8h] BYREF
  __int64 v103; // [rsp+B8h] [rbp-A0h]
  _QWORD v104[2]; // [rsp+C0h] [rbp-98h] BYREF
  __int64 v105; // [rsp+D0h] [rbp-88h] BYREF
  __int64 v106; // [rsp+D8h] [rbp-80h]
  _QWORD v107[2]; // [rsp+E0h] [rbp-78h] BYREF
  __int64 v108; // [rsp+F0h] [rbp-68h] BYREF
  __int64 v109; // [rsp+F8h] [rbp-60h]
  __int64 v110; // [rsp+100h] [rbp-58h] BYREF
  __int64 v111; // [rsp+108h] [rbp-50h]

  v95 = operator new(0x18u);
  *(_QWORD *)(v95 + 16) = QMapDataBase::shared_null;
  *(_QWORD *)v95 = off_DD7150;
  *(_WORD *)(v95 + 8) = 768;
  v91 = (dynamicTunnel *)((char *)this + 128);
  QString::QString((QString *)v107, "ClientAddress");
  v1 = (QJsonValueRef *)&v110;
  v110 = QJsonObject::operator[]((char *)this + 128, v107);
  v111 = v2;
  QJsonValueRef::toString((QJsonValueRef *)&v108);
  QHostAddress::QHostAddress((QHostAddress *)&v105, (const QString *)&v108);
  QString::~QString(&v108);
  QString::~QString(v107);
  QHostAddress::toString((QHostAddress *)v107);
  QVariant::QVariant((QVariant *)&v110, (const QString *)v107);
  QString::QString((QString *)&v108, "ClientAddress");
  v92 = v95 + 16;
  QMap<QString,QVariant>::insert(v95 + 16, &v108, &v110);
  QString::~QString(&v108);
  QVariant::~QVariant((QVariant *)&v110);
  QString::~QString(v107);
  QHostAddress::~QHostAddress((QHostAddress *)&v105);
  QString::QString((QString *)v107, "Netmask");
  v110 = QJsonObject::operator[]((char *)this + 128, v107);
  v111 = v3;
  QJsonValueRef::toString((QJsonValueRef *)&v108);
  QHostAddress::QHostAddress((QHostAddress *)&v105, (const QString *)&v108);
  QString::~QString(&v108);
  QString::~QString(v107);
  QHostAddress::toString((QHostAddress *)v107);
  QVariant::QVariant((QVariant *)&v110, (const QString *)v107);
  QString::QString((QString *)&v108, "Netmask");
  QMap<QString,QVariant>::insert(v95 + 16, &v108, &v110);
  QString::~QString(&v108);
  QVariant::~QVariant((QVariant *)&v110);
  QString::~QString(v107);
  QHostAddress::~QHostAddress((QHostAddress *)&v105);
  v4 = *((_WORD *)this + 132);
  if ( v4 )
  {
    QVariant::QVariant((QVariant *)&v110, v4);
  }
  else
  {
    QString::QString((QString *)&v108, "MTU");
    v110 = QJsonObject::operator[](v91, &v108);
    v111 = v5;
    v6 = QJsonValueRef::toInt((QJsonValueRef *)&v110);
    QString::~QString(&v108);
    QVariant::QVariant((QVariant *)&v110, v6);
  }
  QString::QString((QString *)&v108, "MTU");
  QMap<QString,QVariant>::insert(v92, &v108, &v110);
  QString::~QString(&v108);
  QVariant::~QVariant((QVariant *)&v110);
  TunnelInterfaceMetric = *((_WORD *)this + 133);
  if ( !TunnelInterfaceMetric )
    TunnelInterfaceMetric = dynamicTunnelConfig::getTunnelInterfaceMetric(v91);
  QVariant::QVariant((QVariant *)&v110, TunnelInterfaceMetric);
  QString::QString((QString *)&v108, "InterfaceMetric");
  QMap<QString,QVariant>::insert(v92, &v108, &v110);
  QString::~QString(&v108);
  QVariant::~QVariant((QVariant *)&v110);
  TunnelRouteMetric = dynamicTunnelConfig::getTunnelRouteMetric(v91);
  QVariant::QVariant((QVariant *)&v110, TunnelRouteMetric);
  QString::QString((QString *)&v108, "RouteMetric");
  QMap<QString,QVariant>::insert(v92, &v108, &v110);
  QString::~QString(&v108);
  QVariant::~QVariant((QVariant *)&v110);
  QString::QString((QString *)v107, "GatewayAddress");
  v110 = QJsonObject::operator[](v91, v107);
  v111 = v9;
  QJsonValueRef::toString((QJsonValueRef *)&v108);
  QHostAddress::QHostAddress((QHostAddress *)&v105, (const QString *)&v108);
  QString::~QString(&v108);
  QString::~QString(v107);
  QHostAddress::toString((QHostAddress *)v107);
  QVariant::QVariant((QVariant *)&v110, (const QString *)v107);
  QString::QString((QString *)&v108, "GatewayAddress");
  QMap<QString,QVariant>::insert(v92, &v108, &v110);
  QString::~QString(&v108);
  QVariant::~QVariant((QVariant *)&v110);
  QString::~QString(v107);
  QHostAddress::~QHostAddress((QHostAddress *)&v105);
  v96 = *((dynamicTunnel **)this + 24);
  QtPrivate::RefCount::ref((dynamicTunnel *)((char *)v96 + 16));
  v10 = v96;
  if ( (*((_BYTE *)v96 + 40) & 1) == 0 && *((_DWORD *)v96 + 4) > 1u )
  {
    v10 = (dynamicTunnel *)QHashData::detach_helper(
                             v96,
                             QHash<QHostAddress,QHashDummyValue>::duplicateNode,
                             QHash<QHostAddress,QHashDummyValue>::deleteNode2,
                             24,
                             8);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((dynamicTunnel *)((char *)v96 + 16)) )
      QHashData::free_helper(v96);
    v96 = v10;
  }
  v89 = (dynamicTunnel *)((char *)this + 160);
  if ( *((_DWORD *)v10 + 4) > 1u )
  {
    v11 = (unsigned int *)QHashData::detach_helper(
                            v96,
                            QHash<QHostAddress,QHashDummyValue>::duplicateNode,
                            QHash<QHostAddress,QHashDummyValue>::deleteNode2,
                            24,
                            8);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((dynamicTunnel *)((char *)v96 + 16)) )
      QHashData::free_helper(v96);
    v96 = (dynamicTunnel *)v11;
  }
  else
  {
    v11 = (unsigned int *)v96;
  }
  v12 = qHash(v89, v11[9]);
  v13 = v96;
  v14 = v12;
  v15 = *((_DWORD *)v96 + 8);
  if ( v15 )
  {
    v16 = (dynamicTunnel **)(*((_QWORD *)v96 + 1) + 8LL * (v12 % v15));
    v17 = *v16;
    if ( v96 != *v16 )
    {
      if ( v14 == *((_DWORD *)v17 + 2) )
        goto LABEL_13;
      while ( 1 )
      {
        v16 = (dynamicTunnel **)v17;
        v17 = *(dynamicTunnel **)v17;
        if ( v13 == v17 )
          break;
        if ( v14 == *((_DWORD *)v17 + 2) )
        {
LABEL_13:
          v18 = QHostAddress::operator==(v89, (char *)v17 + 16);
          v13 = v96;
          v17 = *v16;
          if ( v18 )
          {
            if ( v17 != v96 )
              goto LABEL_15;
            break;
          }
        }
      }
      v15 = *((_DWORD *)v13 + 8);
    }
  }
  else
  {
    v16 = &v96;
  }
  if ( (signed int)v15 <= *((_DWORD *)v13 + 5) )
  {
    QHashData::rehash(v13, *((__int16 *)v13 + 15) + 1);
    v13 = v96;
    v86 = *((_DWORD *)v96 + 8);
    if ( v86 )
    {
      v16 = (dynamicTunnel **)(*((_QWORD *)v96 + 1) + 8LL * (v14 % v86));
      v87 = *v16;
      if ( *v16 != v96 )
      {
        do
        {
          if ( v14 == *((_DWORD *)v87 + 2) )
          {
            v88 = QHostAddress::operator==(v89, (char *)v87 + 16);
            v13 = v96;
            if ( v88 )
              break;
            v87 = *v16;
          }
          v16 = (dynamicTunnel **)v87;
          v87 = *(dynamicTunnel **)v87;
        }
        while ( v13 != v87 );
      }
    }
    else
    {
      v16 = &v96;
    }
  }
  Node = QHashData::allocateNode(v13, 8);
  v41 = *v16;
  *(_DWORD *)(Node + 8) = v14;
  *(_QWORD *)Node = v41;
  QHostAddress::QHostAddress((QHostAddress *)(Node + 16), v89);
  *v16 = (dynamicTunnel *)Node;
  v13 = v96;
  ++*((_DWORD *)v96 + 5);
LABEL_15:
  v19 = *((unsigned int *)v13 + 8);
  v20 = *((__int64 **)v13 + 1);
  if ( (_DWORD)v19 )
  {
    v21 = &v20[v19];
    while ( 1 )
    {
      v22 = *v20;
      if ( (dynamicTunnel *)*v20 != v13 )
        break;
      if ( ++v20 == v21 )
        goto LABEL_21;
    }
    v23 = 0;
    do
    {
      QHostAddress::toString((QHostAddress *)&v105);
      QVariant::QVariant((QVariant *)&v110, (const QString *)&v105);
      v108 = QString::fromAscii_helper((QString *)"ExcludeAddress%1", (const char *)0x10, v24);
      QString::arg(v107, &v108, v23, 0, 10, 32);
      QMap<QString,QVariant>::insert(v92, v107, &v110);
      ++v23;
      QString::~QString(v107);
      QString::~QString(&v108);
      QVariant::~QVariant((QVariant *)&v110);
      QString::~QString(&v105);
      v22 = QHashData::nextNode(v22);
    }
    while ( (dynamicTunnel *)v22 != v13 );
  }
LABEL_21:
  QString::QString((QString *)v107, "Subnets");
  v108 = QJsonObject::operator[](v91, v107);
  v109 = v25;
  QJsonValueRef::toArray((QJsonValueRef *)&v110);
  v26 = QJsonArray::size((QJsonArray *)&v110);
  QJsonArray::~QJsonArray((QJsonArray *)&v110);
  QString::~QString(v107);
  v90 = 0;
  v94 = v26;
  if ( !v26 )
    goto LABEL_56;
  do
  {
    v97 = (QMapDataBase *)QMapDataBase::shared_null;
    v100 = QString::fromAscii_helper((QString *)"Network", (const char *)7, v27);
    v99 = QString::fromAscii_helper((QString *)"Subnets", (const char *)7, v28);
    v102 = QJsonObject::operator[](v91, &v99);
    v103 = v29;
    QJsonValueRef::toArray((QJsonValueRef *)v104);
    v105 = QJsonArray::operator[](v104, (unsigned int)v90);
    v106 = v30;
    QJsonValueRef::toObject((QJsonValueRef *)v107);
    v108 = QJsonObject::operator[](v107, &v100);
    v109 = v31;
    QJsonValueRef::toValue(v1);
    QJsonValue::toString((QJsonValue *)v101);
    QJsonValue::~QJsonValue(v1);
    QHostAddress::QHostAddress((QHostAddress *)v98, (const QString *)v101);
    QString::~QString(v101);
    QJsonObject::~QJsonObject((QJsonObject *)v107);
    QJsonArray::~QJsonArray((QJsonArray *)v104);
    QString::~QString(&v99);
    QString::~QString(&v100);
    QHostAddress::toString((QHostAddress *)&v105);
    QVariant::QVariant((QVariant *)&v108, (const QString *)&v105);
    v33 = QString::fromAscii_helper((QString *)"Network", (const char *)7, v32);
    v34 = v97;
    v107[0] = v33;
    if ( *(_DWORD *)v97 > 1u )
    {
      QMap<QString,QVariant>::detach_helper(&v97);
      v34 = v97;
    }
    v35 = *((_QWORD *)v34 + 2);
    if ( !v35 )
      goto LABEL_37;
    v93 = v1;
    v36 = v35;
    v37 = 0;
    while ( 1 )
    {
      v38 = operator<(v36 + 24, v107);
      v39 = *(_QWORD *)(v36 + 8);
      if ( v38 )
        break;
      v37 = v36;
      if ( !v39 )
      {
        v42 = v36 + 24;
        v1 = v93;
        goto LABEL_36;
      }
LABEL_27:
      v36 = v39;
    }
    if ( *(_QWORD *)(v36 + 16) )
    {
      v39 = *(_QWORD *)(v36 + 16);
      goto LABEL_27;
    }
    v1 = v93;
    v42 = v37 + 24;
    if ( !v37 )
      goto LABEL_37;
LABEL_36:
    v43 = v37 + 32;
    if ( (unsigned __int8)operator<(v107, v42) )
    {
LABEL_37:
      v110 = 0;
      v111 = 0x80000000LL;
      v43 = QMap<QString,QVariant>::insert(&v97, v107, v1) + 32;
      QVariant::~QVariant(v1);
    }
    v110 = *(_QWORD *)v43;
    v44 = *(_DWORD *)(v43 + 8);
    *(_QWORD *)v43 = v108;
    *(_DWORD *)(v43 + 8) = v109;
    LODWORD(v111) = v44;
    v108 = v110;
    LODWORD(v109) = v44;
    QString::~QString(v107);
    QVariant::~QVariant((QVariant *)&v108);
    QString::~QString(&v105);
    QHostAddress::~QHostAddress((QHostAddress *)v98);
    v100 = QString::fromAscii_helper((QString *)"Netmask", (const char *)7, v45);
    v99 = QString::fromAscii_helper((QString *)"Subnets", (const char *)7, v46);
    v102 = QJsonObject::operator[](v91, &v99);
    v103 = v47;
    QJsonValueRef::toArray((QJsonValueRef *)v104);
    v105 = QJsonArray::operator[](v104, (unsigned int)v90);
    v106 = v48;
    QJsonValueRef::toObject((QJsonValueRef *)v107);
    v108 = QJsonObject::operator[](v107, &v100);
    v109 = v49;
    QJsonValueRef::toValue(v1);
    QJsonValue::toString((QJsonValue *)v101);
    QJsonValue::~QJsonValue(v1);
    QHostAddress::QHostAddress((QHostAddress *)v98, (const QString *)v101);
    QString::~QString(v101);
    QJsonObject::~QJsonObject((QJsonObject *)v107);
    QJsonArray::~QJsonArray((QJsonArray *)v104);
    QString::~QString(&v99);
    QString::~QString(&v100);
    QHostAddress::toString((QHostAddress *)&v105);
    QVariant::QVariant((QVariant *)&v108, (const QString *)&v105);
    v51 = QString::fromAscii_helper((QString *)"Netmask", (const char *)7, v50);
    v52 = v97;
    v107[0] = v51;
    if ( *(_DWORD *)v97 > 1u )
    {
      QMap<QString,QVariant>::detach_helper(&v97);
      v52 = v97;
    }
    v53 = *((_QWORD *)v52 + 2);
    v54 = 0;
    if ( !v53 )
      goto LABEL_51;
    while ( 2 )
    {
      v55 = v53 + 24;
      v56 = operator<(v53 + 24, v107);
      v57 = *(_QWORD *)(v53 + 8);
      if ( !v56 )
      {
        if ( !v57 )
          goto LABEL_50;
        v54 = v53;
        goto LABEL_44;
      }
      if ( *(_QWORD *)(v53 + 16) )
      {
        v57 = *(_QWORD *)(v53 + 16);
LABEL_44:
        v53 = v57;
        continue;
      }
      break;
    }
    if ( !v54 )
      goto LABEL_51;
    v53 = v54;
    v55 = v54 + 24;
LABEL_50:
    v58 = v53 + 32;
    if ( (unsigned __int8)operator<(v107, v55) )
    {
LABEL_51:
      v110 = 0;
      v111 = 0x80000000LL;
      v58 = QMap<QString,QVariant>::insert(&v97, v107, v1) + 32;
      QVariant::~QVariant(v1);
    }
    v110 = *(_QWORD *)v58;
    v59 = *(_DWORD *)(v58 + 8);
    *(_QWORD *)v58 = v108;
    *(_DWORD *)(v58 + 8) = v109;
    LODWORD(v111) = v59;
    v108 = v110;
    LODWORD(v109) = v59;
    QString::~QString(v107);
    QVariant::~QVariant((QVariant *)&v108);
    QString::~QString(&v105);
    QHostAddress::~QHostAddress((QHostAddress *)v98);
    QVariant::QVariant(v1, &v97);
    v108 = QString::fromAscii_helper((QString *)"Resource%1", (const char *)0xA, v60);
    QString::arg(v107, &v108, v90, 0, 10, 32);
    v61 = (QMapNodeBase *)v107;
    QMap<QString,QVariant>::insert(v92, v107, v1);
    QString::~QString(v107);
    QString::~QString(&v108);
    QVariant::~QVariant(v1);
    v62 = v97;
    if ( !*(_DWORD *)v97
      || *(_DWORD *)v97 != -1 && (v63 = _InterlockedSub((volatile signed __int32 *)v97, 1u), v62 = v97, !v63) )
    {
      v83 = *((_QWORD **)v62 + 2);
      if ( v83 )
      {
        QString::~QString(v83 + 3);
        QVariant::~QVariant((QVariant *)(v83 + 4));
        v84 = (_QWORD *)v83[1];
        if ( v84 )
        {
          QString::~QString(v84 + 3);
          QVariant::~QVariant((QVariant *)(v84 + 4));
          if ( v84[1] )
            QMapNode<QString,QVariant>::destroySubTree();
          if ( v84[2] )
            QMapNode<QString,QVariant>::destroySubTree();
        }
        v85 = (_QWORD *)v83[2];
        if ( v85 )
        {
          QString::~QString(v85 + 3);
          QVariant::~QVariant((QVariant *)(v85 + 4));
          if ( v85[1] )
            QMapNode<QString,QVariant>::destroySubTree();
          if ( v85[2] )
            QMapNode<QString,QVariant>::destroySubTree();
        }
        v61 = *((QMapNodeBase **)v62 + 2);
        QMapDataBase::freeTree(v62, v61, 8);
      }
      QMapDataBase::freeData(v62, v61);
    }
    ++v90;
  }
  while ( v94 != v90 );
LABEL_56:
  QString::QString((QString *)v107, "DNSs");
  v108 = QJsonObject::operator[](v91, v107);
  v109 = v64;
  QJsonValueRef::toArray(v1);
  v65 = QJsonArray::size(v1);
  v66 = 0;
  QJsonArray::~QJsonArray(v1);
  QString::~QString(v107);
  if ( v65 )
  {
    do
    {
      v102 = QString::fromAscii_helper((QString *)"DNSs", (const char *)4, v67);
      v105 = QJsonObject::operator[](v91, &v102);
      v106 = v68;
      QJsonValueRef::toArray((QJsonValueRef *)v107);
      v108 = QJsonArray::operator[](v107, (unsigned int)v66);
      v109 = v69;
      QJsonValueRef::toValue(v1);
      QJsonValue::toString((QJsonValue *)v104);
      QJsonValue::~QJsonValue(v1);
      QHostAddress::QHostAddress((QHostAddress *)v101, (const QString *)v104);
      QString::~QString(v104);
      QJsonArray::~QJsonArray((QJsonArray *)v107);
      QString::~QString(&v102);
      QHostAddress::toString((QHostAddress *)&v105);
      QVariant::QVariant(v1, (const QString *)&v105);
      v108 = QString::fromAscii_helper((QString *)"Dns%1", (const char *)5, v70);
      QString::arg(v107, &v108, v66, 0, 10, 32);
      QMap<QString,QVariant>::insert(v92, v107, v1);
      ++v66;
      QString::~QString(v107);
      QString::~QString(&v108);
      QVariant::~QVariant(v1);
      QString::~QString(&v105);
      QHostAddress::~QHostAddress((QHostAddress *)v101);
    }
    while ( v65 != v66 );
  }
  QString::QString((QString *)&v108, "DomainName");
  v110 = QJsonObject::operator[](v91, &v108);
  v111 = v71;
  QJsonValueRef::toString((QJsonValueRef *)v107);
  QString::~QString(&v108);
  QVariant::QVariant(v1, (const QString *)v107);
  QString::QString((QString *)&v108, "DomainName");
  QMap<QString,QVariant>::insert(v92, &v108, v1);
  QString::~QString(&v108);
  QVariant::~QVariant(v1);
  QString::~QString(v107);
  QString::QString((QString *)v107, "SearchDomains");
  v108 = QJsonObject::operator[](v91, v107);
  v109 = v72;
  QJsonValueRef::toArray(v1);
  v73 = QJsonArray::size(v1);
  v74 = 0;
  QJsonArray::~QJsonArray(v1);
  QString::~QString(v107);
  if ( v73 )
  {
    do
    {
      v104[0] = QString::fromAscii_helper((QString *)"SearchDomains", (const char *)0xD, v75);
      v105 = QJsonObject::operator[](v91, v104);
      v106 = v76;
      QJsonValueRef::toArray((QJsonValueRef *)v107);
      v108 = QJsonArray::operator[](v107, (unsigned int)v74);
      v109 = v77;
      QJsonValueRef::toValue(v1);
      QJsonValue::toString((QJsonValue *)&v102);
      QJsonValue::~QJsonValue(v1);
      QJsonArray::~QJsonArray((QJsonArray *)v107);
      QString::~QString(v104);
      QVariant::QVariant(v1, (const QString *)&v102);
      v108 = QString::fromAscii_helper((QString *)"SearchDomain%1", (const char *)0xE, v78);
      QString::arg(v107, &v108, v74, 0, 10, 32);
      QMap<QString,QVariant>::insert(v92, v107, v1);
      ++v74;
      QString::~QString(v107);
      QString::~QString(&v108);
      QVariant::~QVariant(v1);
      QString::~QString(&v102);
    }
    while ( v73 != v74 );
  }
  QVariant::QVariant(v1, *((_BYTE *)this + 268));
  QString::QString((QString *)&v108, "OverridePrimaryInterface");
  QMap<QString,QVariant>::insert(v92, &v108, v1);
  QString::~QString(&v108);
  QVariant::~QVariant(v1);
  v79 = v96;
  v80 = *((_DWORD *)v96 + 4);
  if ( !v80 || v80 != -1 && (v81 = _InterlockedSub((volatile signed __int32 *)v96 + 4, 1u), v79 = v96, !v81) )
    QHashData::free_helper(v79);
  return v95;
}
