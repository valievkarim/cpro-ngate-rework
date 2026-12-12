// EA 0x4d3d30 _ZN9tunDevice9configureEP13tunnelCommand
__int64 __fastcall tunDevice::configure(tunDevice *this, tunnelCommand *a2)
{
  const QVariant *v3; // rax
  __int64 v4; // r12
  const QVariant *v6; // rax
  __int64 v7; // rax
  QtPrivate::RefCount *v8; // rax
  bool v9; // cc
  QtPrivate::RefCount *v10; // rax
  const QVariant *v11; // rax
  __int64 Node; // rbx
  int v13; // edx
  const QVariant *v14; // rax
  unsigned int v15; // r15d
  __int64 v16; // rbx
  int v17; // edx
  const QVariant *v18; // rax
  char v19; // bl
  __int64 v20; // rdi
  __int64 v21; // rbx
  unsigned int v22; // eax
  __int64 v23; // rdi
  unsigned int v24; // ebx
  unsigned int v25; // ecx
  __int64 **v26; // rbp
  __int64 *v27; // rsi
  char v28; // al
  __int64 v29; // r12
  __int64 *v30; // rax
  unsigned int v31; // ecx
  __int64 *i; // rax
  char v33; // al
  const QVariant *v34; // rax
  const QVariant *v35; // rax
  const QVariant *v36; // rax
  __int64 v37; // rbx
  const QVariant *v38; // rax
  const QVariant *v39; // rax
  char v40; // bl
  __int64 v41; // rdi
  __int64 v42; // r15
  __int64 v43; // rax
  __int64 *v44; // rdx
  __int64 *v45; // rax
  __int64 v46; // rbp
  __int64 v47; // rbx
  int v48; // r12d
  int v49; // r12d
  int v50; // ebx
  __int64 v51; // rbx
  QtPrivate::RefCount *v52; // rdi
  signed __int32 v53; // et0
  __int64 v54; // rcx
  int v55; // ebx
  __int64 v56; // r15
  __int64 j; // rdi
  __int64 v58; // rdi
  __int64 v59; // rbp
  _DWORD *v60; // r12
  _QWORD **v61; // rdx
  _QWORD *k; // rax
  __int64 v63; // rbx
  const QVariant *v64; // rax
  const QVariant *v65; // rax
  char v66; // bl
  _DWORD *v67; // rax
  QHostAddress **v68; // rbp
  unsigned int v69; // ebx
  int v70; // r12d
  int v71; // r12d
  int v72; // ebx
  unsigned int v73; // ebx
  int v74; // r12d
  int v75; // r12d
  int v76; // ebx
  __int64 v77; // rax
  __int64 v78; // r12
  __int64 v79; // rax
  __int64 v80; // r12
  __int64 v81; // rax
  __int64 v82; // r12
  __int64 v83; // rax
  __int64 v84; // r12
  __int64 v85; // rax
  QHostAddress *v86; // r12
  QtPrivate::RefCount *v87; // rax
  _QWORD *v88; // rbp
  __int64 v89; // rax
  __int64 v90; // r12
  __int64 v91; // rax
  __int64 v92; // r12
  __int64 v93; // rax
  __int64 v94; // r12
  __int64 v95; // rax
  __int64 v96; // r12
  __int64 v97; // rax
  __int64 v98; // rax
  __int64 v99; // rbp
  __int64 v100; // rax
  __int64 v101; // rbp
  QtPrivate::RefCount *v102; // rax
  __int64 v103; // rax
  __int64 v104; // rax
  _DWORD *v105; // rax
  __int64 v106; // rbx
  __int64 v107; // rax
  __int64 v108; // rax
  __int64 v109; // rbp
  unsigned int v110; // ebx
  const QVariant *v111; // rax
  char v112; // r15
  __int64 v113; // r15
  __int64 v114; // rbx
  const QVariant *v115; // rax
  QtPrivate::RefCount *v116; // rax
  unsigned int v117; // ebx
  const QVariant *v118; // rax
  __int64 v119; // r15
  _DWORD *v120; // rax
  __int64 v121; // rsi
  __int64 v122; // rdi
  __int64 v123; // rcx
  _DWORD *v124; // rdx
  __int64 v125; // rdi
  __int64 v126; // rcx
  char v127; // bl
  int *v128; // rsi
  int v129; // r8d
  int v130; // r9d
  int v131; // ecx
  char v132; // bl
  __int64 v133; // rbp
  unsigned int v134; // r12d
  int v135; // r8d
  int v136; // r9d
  int v137; // ecx
  char v138; // bl
  QHostAddress *v139; // r12
  __int64 v140; // rbp
  __int64 v141; // rbx
  _DWORD *v142; // rax
  _QWORD *v143; // rbp
  _QWORD *v144; // rbx
  _QWORD *v145; // r12
  QtPrivate::RefCount **v146; // rbx
  int v147; // [rsp+0h] [rbp-1B8h]
  QHostAddress *v148; // [rsp+8h] [rbp-1B0h]
  QHostAddress *v149; // [rsp+10h] [rbp-1A8h]
  QtPrivate::RefCount **v150; // [rsp+10h] [rbp-1A8h]
  QHostAddress *v151; // [rsp+18h] [rbp-1A0h]
  QHostAddress *v152; // [rsp+20h] [rbp-198h]
  QVariant *v153; // [rsp+28h] [rbp-190h]
  char *v155; // [rsp+40h] [rbp-178h]
  QString *v156; // [rsp+50h] [rbp-168h]
  _DWORD **v157; // [rsp+58h] [rbp-160h]
  QListData *v158; // [rsp+68h] [rbp-150h]
  unsigned int v159; // [rsp+78h] [rbp-140h]
  int v160; // [rsp+80h] [rbp-138h]
  unsigned int v161; // [rsp+84h] [rbp-134h]
  QHostAddress *v162; // [rsp+88h] [rbp-130h]
  QHostAddress *v163; // [rsp+90h] [rbp-128h]
  QHostAddress *v164; // [rsp+98h] [rbp-120h]
  int v165; // [rsp+A0h] [rbp-118h]
  unsigned int v166; // [rsp+A4h] [rbp-114h]
  _BYTE v167[6]; // [rsp+A8h] [rbp-110h]
  _DWORD *v168; // [rsp+B0h] [rbp-108h] BYREF
  int v169; // [rsp+B8h] [rbp-100h] BYREF
  int v170; // [rsp+C0h] [rbp-F8h] BYREF
  int v171; // [rsp+C8h] [rbp-F0h] BYREF
  _DWORD *v172; // [rsp+D0h] [rbp-E8h] BYREF
  QtPrivate::RefCount *v173; // [rsp+D8h] [rbp-E0h] BYREF
  _DWORD *v174; // [rsp+E0h] [rbp-D8h] BYREF
  int v175; // [rsp+E8h] [rbp-D0h] BYREF
  __int64 v176; // [rsp+F0h] [rbp-C8h] BYREF
  __int64 v177; // [rsp+F8h] [rbp-C0h] BYREF
  __int64 v178; // [rsp+100h] [rbp-B8h] BYREF
  __int64 v179; // [rsp+108h] [rbp-B0h] BYREF
  QtPrivate::RefCount *v180; // [rsp+110h] [rbp-A8h] BYREF
  int v181; // [rsp+118h] [rbp-A0h]
  int v182; // [rsp+120h] [rbp-98h] BYREF
  int v183; // [rsp+128h] [rbp-90h] BYREF
  int v184; // [rsp+130h] [rbp-88h] BYREF
  int v185; // [rsp+138h] [rbp-80h]
  QtPrivate::RefCount *v186; // [rsp+140h] [rbp-78h] BYREF
  QtPrivate::RefCount *v187; // [rsp+148h] [rbp-70h] BYREF
  char v188[8]; // [rsp+150h] [rbp-68h] BYREF
  QtPrivate::RefCount *v189; // [rsp+158h] [rbp-60h]
  __int64 v190; // [rsp+160h] [rbp-58h] BYREF
  __int64 v191; // [rsp+168h] [rbp-50h] BYREF
  __int64 v192; // [rsp+170h] [rbp-48h] BYREF
  QtPrivate::RefCount *v193; // [rsp+178h] [rbp-40h]

  BYTE1(v165) = *((_BYTE *)this + 2272);
  if ( BYTE1(v165) )
  {
    v190 = 2;
    v193 = (QtPrivate::RefCount *)"default";
    v191 = 0;
    v192 = 0;
    QMessageLogger::debug((QMessageLogger *)&v186);
    v10 = v186;
    v9 = *((_DWORD *)v186 + 10) <= 1;
    *((_BYTE *)v186 + 32) = 0;
    if ( !v9 )
      *((_DWORD *)v10 + 18) |= 1u;
    QDebug::operator<<(
      &v186,
      "Interface already configured. Trying reconfiguration for changed par configured tunnel interface");
    QDebug::~QDebug((QDebug *)&v186);
  }
  if ( *(_DWORD *)(*((_QWORD *)this + 6) + 4LL) )
  {
    v7 = operator new(0x18u);
    v190 = 2;
    v191 = 0;
    v4 = v7;
    *(_WORD *)(v7 + 8) = 257;
    *(_QWORD *)(v7 + 16) = &QMapDataBase::shared_null;
    v192 = 0;
    *(_QWORD *)v7 = off_CBCB40;
    v193 = (QtPrivate::RefCount *)"default";
    QMessageLogger::debug((QMessageLogger *)&v186);
    v8 = v186;
    v9 = *((_DWORD *)v186 + 10) <= 1;
    *((_BYTE *)v186 + 32) = 0;
    if ( !v9 )
      *((_DWORD *)v8 + 18) |= 1u;
    QDebug::operator<<(&v186, "External tun name set. Let external party do all configuration");
    QDebug::~QDebug((QDebug *)&v186);
    return v4;
  }
  v163 = (QHostAddress *)&v182;
  QHostAddress::QHostAddress((QHostAddress *)&v182);
  v164 = (QHostAddress *)&v183;
  QHostAddress::QHostAddress((QHostAddress *)&v183);
  v162 = (QHostAddress *)&v184;
  QHostAddress::QHostAddress((QHostAddress *)&v184);
  QString::QString((QString *)&v175, "ClientAddress");
  v155 = (char *)a2 + 16;
  v3 = (const QVariant *)QMap<QString,QVariant>::operator[]((char *)a2 + 16, &v175);
  v153 = (QVariant *)&v180;
  QVariant::QVariant((QVariant *)&v180, v3);
  v156 = (QString *)&v174;
  QVariant::toString((QVariant *)&v174);
  if ( !(unsigned __int8)QHostAddress::setAddress((QHostAddress *)&v182, (const QString *)&v174) )
    goto LABEL_4;
  QString::QString((QString *)&v177, "Netmask");
  v6 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v177);
  v148 = (QHostAddress *)&v186;
  QVariant::QVariant((QVariant *)&v186, v6);
  QVariant::toString((QVariant *)&v176);
  if ( !(unsigned __int8)QHostAddress::setAddress((QHostAddress *)&v183, (const QString *)&v176) )
  {
    QString::~QString(&v176);
    QVariant::~QVariant((QVariant *)&v186);
    QString::~QString(&v177);
LABEL_4:
    QString::~QString(&v174);
    QVariant::~QVariant((QVariant *)&v180);
    QString::~QString(&v175);
LABEL_5:
    v4 = operator new(0x18u);
    *(_WORD *)(v4 + 8) = 513;
    *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
    *(_QWORD *)v4 = off_CBCB40;
    QVariant::QVariant((QVariant *)&v190, "Supplied client address, netmask or gateway address is incorrect");
    QString::QString((QString *)&v186, "ErrorInfo");
    QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
LABEL_6:
    QString::~QString(&v186);
    QVariant::~QVariant((QVariant *)&v190);
    goto LABEL_7;
  }
  QString::QString((QString *)&v179, "GatewayAddress");
  v11 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v179);
  QVariant::QVariant((QVariant *)&v190, v11);
  v151 = (QHostAddress *)&v178;
  QVariant::toString((QVariant *)&v178);
  BYTE2(v165) = QHostAddress::setAddress((QHostAddress *)&v184, (const QString *)&v178);
  QString::~QString(&v178);
  QVariant::~QVariant((QVariant *)&v190);
  QString::~QString(&v179);
  QString::~QString(&v176);
  QVariant::~QVariant((QVariant *)&v186);
  QString::~QString(&v177);
  QString::~QString(&v174);
  QVariant::~QVariant((QVariant *)&v180);
  QString::~QString(&v175);
  if ( !BYTE2(v165) )
    goto LABEL_5;
  QString::QString((QString *)&v175, "OverridePrimaryInterface");
  Node = QMapData<QString,QVariant>::findNode(*(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL), &v175);
  QString::~QString(&v175);
  if ( Node )
  {
    QString::QString((QString *)&v186, "OverridePrimaryInterface");
    v14 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v186);
    QVariant::QVariant((QVariant *)&v190, v14);
    HIBYTE(v165) = QVariant::toBool((QVariant *)&v190);
    QVariant::~QVariant((QVariant *)&v190);
    QString::~QString(&v186);
  }
  else
  {
    HIBYTE(v165) = BYTE2(v165);
  }
  v15 = 0;
  v149 = (tunDevice *)((char *)this + 2224);
  while ( 1 )
  {
    v190 = QString::fromAscii_helper((QString *)"ExcludeAddress%1", (const char *)0x10, v13);
    QString::arg(&v176, &v190, v15, 0, 10, 32);
    v16 = QMapData<QString,QVariant>::findNode(*(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL), &v176);
    QString::~QString(&v176);
    QString::~QString(&v190);
    if ( !v16 )
      break;
    QHostAddress::QHostAddress((QHostAddress *)&v178);
    v186 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"ExcludeAddress%1", (const char *)0x10, v17);
    QString::arg(&v180, &v186, v15, 0, 10, 32);
    v18 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v180);
    QVariant::QVariant((QVariant *)&v190, v18);
    QVariant::toString((QVariant *)&v179);
    v19 = QHostAddress::setAddress((QHostAddress *)&v178, (const QString *)&v179);
    QString::~QString(&v179);
    QVariant::~QVariant((QVariant *)&v190);
    QString::~QString(&v180);
    QString::~QString(&v186);
    if ( !v19 )
    {
      v4 = operator new(0x18u);
      *(_WORD *)(v4 + 8) = 513;
      *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
      *(_QWORD *)v4 = off_CBCB40;
      QVariant::QVariant((QVariant *)&v190, "Supplied exclusion address is incorrect");
      QString::QString((QString *)&v186, "ErrorInfo");
      QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
      QString::~QString(&v186);
      QVariant::~QVariant((QVariant *)&v190);
      QHostAddress::~QHostAddress((QHostAddress *)&v178);
      goto LABEL_7;
    }
    v20 = *((_QWORD *)this + 278);
    v21 = v20;
    if ( *(_DWORD *)(v20 + 16) > 1u )
    {
      v21 = QHashData::detach_helper(
              v20,
              QHash<QHostAddress,QHashDummyValue>::duplicateNode,
              QHash<QHostAddress,QHashDummyValue>::deleteNode2,
              24,
              8);
      if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)(*((_QWORD *)this + 278) + 16LL)) )
        QHashData::free_helper(*((void **)this + 278));
      *((_QWORD *)this + 278) = v21;
    }
    v22 = qHash((const QHostAddress *)&v178, *(_DWORD *)(v21 + 36));
    v23 = *((_QWORD *)this + 278);
    v24 = v22;
    v25 = *(_DWORD *)(v23 + 32);
    if ( !v25 )
    {
      v26 = (__int64 **)v149;
LABEL_33:
      v25 = *(_DWORD *)(v23 + 32);
LABEL_34:
      if ( *(_DWORD *)(v23 + 20) >= (signed int)v25 )
      {
        QHashData::rehash((QHashData *)v23, *(__int16 *)(v23 + 30) + 1);
        v23 = *((_QWORD *)this + 278);
        v31 = *(_DWORD *)(v23 + 32);
        if ( v31 )
        {
          v26 = (__int64 **)(*(_QWORD *)(v23 + 8) + 8LL * (v24 % v31));
          for ( i = *v26; (__int64 *)v23 != i; i = (__int64 *)*i )
          {
            if ( v24 == *((_DWORD *)i + 2) )
            {
              v33 = QHostAddress::operator==(&v178, i + 2);
              v23 = *((_QWORD *)this + 278);
              if ( v33 )
                break;
              i = *v26;
            }
            v26 = (__int64 **)i;
          }
        }
        else
        {
          v26 = (__int64 **)v149;
        }
      }
      v29 = QHashData::allocateNode((QHashData *)v23, 8);
      v30 = *v26;
      *(_DWORD *)(v29 + 8) = v24;
      *(_QWORD *)v29 = v30;
      QHostAddress::QHostAddress((QHostAddress *)(v29 + 16), (const QHostAddress *)&v178);
      *v26 = (__int64 *)v29;
      ++*(_DWORD *)(*((_QWORD *)this + 278) + 20LL);
      goto LABEL_31;
    }
    v26 = (__int64 **)(*(_QWORD *)(v23 + 8) + 8LL * (v22 % v25));
    v27 = *v26;
    if ( (__int64 *)v23 == *v26 )
      goto LABEL_34;
    while ( 1 )
    {
      if ( v24 == *((_DWORD *)v27 + 2) )
      {
        v28 = QHostAddress::operator==(&v178, v27 + 2);
        v27 = *v26;
        v23 = *((_QWORD *)this + 278);
        if ( v28 )
          break;
      }
      v26 = (__int64 **)v27;
      v27 = (__int64 *)*v27;
      if ( v27 == (__int64 *)v23 )
        goto LABEL_33;
    }
    if ( (__int64 *)v23 == v27 )
      goto LABEL_33;
LABEL_31:
    ++v15;
    QHostAddress::~QHostAddress((QHostAddress *)&v178);
  }
  QString::QString((QString *)&v186, "MTU");
  v34 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v186);
  QVariant::QVariant((QVariant *)&v190, v34);
  v166 = QVariant::toUInt((QVariant *)&v190, nullptr);
  QVariant::~QVariant((QVariant *)&v190);
  QString::~QString(&v186);
  if ( v166 - 68 > 0xFFBB )
  {
    v190 = 2;
    v191 = 0;
    v192 = 0;
    v193 = (QtPrivate::RefCount *)"default";
    QMessageLogger::critical((QMessageLogger *)&v186);
    v87 = v186;
    v9 = *((_DWORD *)v186 + 10) <= 1;
    *((_BYTE *)v186 + 32) = 0;
    if ( !v9 )
      *((_DWORD *)v87 + 18) |= 1u;
    v88 = (_QWORD *)QDebug::operator<<(&v186, "Bad MTU (");
    QTextStream::operator<<(*v88, v166);
    if ( *(_BYTE *)(*v88 + 32LL) )
      QTextStream::operator<<(*v88, 32);
    QDebug::operator<<(v88, ")");
    QDebug::~QDebug((QDebug *)&v186);
    v4 = operator new(0x18u);
    *(_WORD *)(v4 + 8) = 513;
    *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
    *(_QWORD *)v4 = off_CBCB40;
    QVariant::QVariant((QVariant *)&v190, "Supplied MTU value is incorrect");
    QString::QString((QString *)&v186, "ErrorInfo");
    QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
    goto LABEL_6;
  }
  QString::QString((QString *)&v186, "InterfaceMetric");
  v35 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v186);
  QVariant::QVariant((QVariant *)&v190, v35);
  *(_DWORD *)v167 = QVariant::toUInt((QVariant *)&v190, nullptr);
  QVariant::~QVariant((QVariant *)&v190);
  QString::~QString(&v186);
  QString::QString((QString *)&v186, "RouteMetric");
  v36 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v186);
  QVariant::QVariant((QVariant *)&v190, v36);
  *(_WORD *)&v167[4] = QVariant::toUInt((QVariant *)&v190, nullptr);
  QVariant::~QVariant((QVariant *)&v190);
  QString::~QString(&v186);
  v161 = 0;
  v168 = QListData::shared_null;
  v158 = (QListData *)&v168;
  v152 = (QHostAddress *)&v170;
  while ( 2 )
  {
    QString::QString((QString *)&v190, "Resource%1");
    QString::arg(&v177, &v190, v161, 0, 10, 32);
    v37 = QMapData<QString,QVariant>::findNode(*(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL), &v177);
    QString::~QString(&v177);
    QString::~QString(&v190);
    if ( v37 )
    {
      QHostAddress::QHostAddress((QHostAddress *)&v170);
      QHostAddress::QHostAddress((QHostAddress *)&v169);
      QString::QString((QString *)&v172, "Network");
      QString::QString((QString *)&v175, "Resource%1");
      QString::arg(&v174, &v175, v161, 0, 10, 32);
      v38 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v174);
      QVariant::QVariant((QVariant *)&v186, v38);
      QVariant::toMap((QVariant *)&v173);
      QMap<QString,QVariant>::operator[](&v173, &v172);
      QVariant::toString((QVariant *)&v171);
      if ( !(unsigned __int8)QHostAddress::setAddress((QHostAddress *)&v170, (const QString *)&v171) )
      {
        QString::~QString(&v171);
        QMap<QString,QVariant>::~QMap(&v173, &v171);
        QVariant::~QVariant((QVariant *)&v186);
        QString::~QString(&v174);
        QString::~QString(&v175);
        QString::~QString(&v172);
        goto LABEL_51;
      }
      QString::QString((QString *)&v177, "Netmask");
      QString::QString((QString *)&v180, "Resource%1");
      QString::arg(&v179, &v180, v161, 0, 10, 32);
      v39 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v179);
      QVariant::QVariant((QVariant *)&v190, v39);
      QVariant::toMap((QVariant *)&v178);
      QMap<QString,QVariant>::operator[](&v178, &v177);
      QVariant::toString((QVariant *)&v176);
      v40 = QHostAddress::setAddress((QHostAddress *)&v169, (const QString *)&v176);
      QString::~QString(&v176);
      QMap<QString,QVariant>::~QMap(&v178, &v176);
      QVariant::~QVariant((QVariant *)&v190);
      QString::~QString(&v179);
      QString::~QString(&v180);
      QString::~QString(&v177);
      QString::~QString(&v171);
      QMap<QString,QVariant>::~QMap(&v173, &v176);
      QVariant::~QVariant((QVariant *)&v186);
      QString::~QString(&v174);
      QString::~QString(&v175);
      QString::~QString(&v172);
      if ( !v40 )
        goto LABEL_51;
      v41 = *((_QWORD *)this + 278);
      v42 = v41;
      if ( *(_DWORD *)(v41 + 16) > 1u )
      {
        v42 = QHashData::detach_helper(
                v41,
                QHash<QHostAddress,QHashDummyValue>::duplicateNode,
                QHash<QHostAddress,QHashDummyValue>::deleteNode2,
                24,
                8);
        if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)(*((_QWORD *)this + 278) + 16LL)) )
          QHashData::free_helper(*((void **)this + 278));
        *((_QWORD *)this + 278) = v42;
        v41 = v42;
      }
      v43 = *(unsigned int *)(v42 + 32);
      v44 = *(__int64 **)(v42 + 8);
      if ( !(_DWORD)v43 )
      {
        v46 = v42;
        goto LABEL_64;
      }
      v45 = &v44[v43];
      while ( 1 )
      {
        v46 = *v44;
        if ( *v44 != v42 )
          break;
        if ( ++v44 == v45 )
          goto LABEL_64;
      }
      v47 = v41;
      if ( *(_DWORD *)(v42 + 16) > 1u )
        goto LABEL_65;
      while ( v46 != v47 )
      {
        while ( 1 )
        {
          v48 = QHostAddress::toIPv4Address((QHostAddress *)(v46 + 16));
          v49 = QHostAddress::toIPv4Address((QHostAddress *)&v169) & v48;
          v50 = QHostAddress::toIPv4Address((QHostAddress *)&v170);
          if ( v49 == ((unsigned int)QHostAddress::toIPv4Address((QHostAddress *)&v169) & v50) )
          {
            QHostAddress::QHostAddress((QHostAddress *)&v190, (const QHostAddress *)(v46 + 16));
            routeTable::getExceptionGatewayForAddress(&v186, (char *)this + 16, &v190);
            QHostAddress::~QHostAddress((QHostAddress *)&v190);
            if ( !(unsigned __int8)QHostAddress::isNull((QHostAddress *)&v186) )
            {
              QHostAddress::QHostAddress((QHostAddress *)&v190, (const QHostAddress *)(v46 + 16));
              QString::QString((QString *)&v180, "255.255.255.255");
              QHostAddress::QHostAddress((QHostAddress *)&v191, (const QString *)&v180);
              QString::~QString(&v180);
              QHostAddress::QHostAddress((QHostAddress *)&v192, (const QHostAddress *)&v186);
              v193 = v187;
              QtPrivate::RefCount::ref(v187);
              QList<tunRoute>::append(&v168, &v190);
              v52 = v193;
              if ( !*(_DWORD *)v193
                || *(_DWORD *)v193 != -1
                && (v53 = _InterlockedSub((volatile signed __int32 *)v193, 1u), v52 = v193, !v53) )
              {
                QArrayData::deallocate(v52, 2, 8);
              }
              QHostAddress::~QHostAddress((QHostAddress *)&v192);
              QHostAddress::~QHostAddress((QHostAddress *)&v191);
              QHostAddress::~QHostAddress((QHostAddress *)&v190);
            }
            v54 = *((_QWORD *)this + 278);
            if ( v46 != v54 )
            {
              if ( *(_DWORD *)(v54 + 16) <= 1u )
              {
                v60 = (_DWORD *)v46;
              }
              else
              {
                v55 = 0;
                v56 = *(_DWORD *)(v46 + 8) % *(_DWORD *)(v54 + 32);
                for ( j = *(_QWORD *)(*(_QWORD *)(v54 + 8) + 8 * v56);
                      v46 != j;
                      j = ((__int64 (*)(void))QHashData::nextNode)() )
                {
                  ++v55;
                }
                v58 = *((_QWORD *)this + 278);
                v59 = v58;
                if ( *(_DWORD *)(v58 + 16) > 1u )
                {
                  v59 = QHashData::detach_helper(
                          v58,
                          QHash<QHostAddress,QHashDummyValue>::duplicateNode,
                          QHash<QHostAddress,QHashDummyValue>::deleteNode2,
                          24,
                          8);
                  if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)(*((_QWORD *)this + 278)
                                                                                          + 16LL)) )
                    QHashData::free_helper(*((void **)this + 278));
                  *((_QWORD *)this + 278) = v59;
                }
                v60 = *(_DWORD **)(*(_QWORD *)(v59 + 8) + 8 * v56);
                while ( v55 )
                {
                  --v55;
                  v60 = (_DWORD *)QHashData::nextNode(v60);
                }
              }
              v46 = QHashData::nextNode(v60);
              v61 = (_QWORD **)(*(_QWORD *)(*((_QWORD *)this + 278) + 8LL)
                              + 8LL * (unsigned int)(v60[2] % *(_DWORD *)(*((_QWORD *)this + 278) + 32LL)));
              for ( k = *v61; v60 != (_DWORD *)k; k = (_QWORD *)*k )
                v61 = (_QWORD **)k;
              *v61 = *(_QWORD **)v60;
              QHostAddress::~QHostAddress((QHostAddress *)(v60 + 4));
              QHashData::freeNode(*((QHashData **)this + 278), v60);
              --*(_DWORD *)(*((_QWORD *)this + 278) + 20LL);
            }
            QString::~QString(&v187);
            QHostAddress::~QHostAddress((QHostAddress *)&v186);
          }
          else
          {
            v46 = QHashData::nextNode(v46);
          }
          v41 = *((_QWORD *)this + 278);
          v42 = v41;
LABEL_64:
          v47 = v41;
          if ( *(_DWORD *)(v42 + 16) <= 1u )
            break;
LABEL_65:
          v51 = QHashData::detach_helper(
                  v41,
                  QHash<QHostAddress,QHashDummyValue>::duplicateNode,
                  QHash<QHostAddress,QHashDummyValue>::deleteNode2,
                  24,
                  8);
          if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)(*((_QWORD *)this + 278) + 16LL)) )
            QHashData::free_helper(*((void **)this + 278));
          *((_QWORD *)this + 278) = v51;
          if ( v46 == v51 )
            goto LABEL_68;
        }
      }
LABEL_68:
      ++v161;
      QHostAddress::~QHostAddress((QHostAddress *)&v169);
      QHostAddress::~QHostAddress((QHostAddress *)&v170);
      continue;
    }
    break;
  }
  v159 = 0;
LABEL_99:
  QString::QString((QString *)&v190, "Resource%1");
  QString::arg(&v178, &v190, v159, 0, 10, 32);
  v63 = QMapData<QString,QVariant>::findNode(*(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL), &v178);
  QString::~QString(&v178);
  QString::~QString(&v190);
  if ( !v63 )
  {
    v190 = 2;
    v191 = 0;
    v192 = 0;
    v193 = (QtPrivate::RefCount *)"default";
    QMessageLogger::debug((QMessageLogger *)&v186);
    v102 = v186;
    v9 = *((_DWORD *)v186 + 10) <= 1;
    *((_BYTE *)v186 + 32) = 0;
    if ( !v9 )
      *((_DWORD *)v102 + 18) |= 1u;
    v103 = QDebug::operator<<(&v186, "Planned to configure ");
    v104 = QDebug::operator<<(v103, (unsigned int)(v168[3] - v168[2]));
    QDebug::operator<<(v104, " routes for next available network resources:");
    QDebug::~QDebug((QDebug *)&v186);
    QList<tunRoute>::detach(&v168);
    v105 = v168;
    v106 = (__int64)&v168[2 * v168[2] + 4];
    while ( 1 )
    {
      if ( *v105 > 1u )
        QList<tunRoute>::detach_helper(&v168, (unsigned int)v168[1]);
      if ( (_DWORD *)v106 == &v168[2 * v168[3] + 4] )
        break;
      v190 = 2;
      v191 = 0;
      v192 = 0;
      v193 = (QtPrivate::RefCount *)"default";
      QMessageLogger::debug((QMessageLogger *)&v179);
      v107 = v179;
      v9 = *(_DWORD *)(v179 + 40) <= 1;
      *(_BYTE *)(v179 + 32) = 0;
      if ( !v9 )
        *(_DWORD *)(v107 + 72) |= 1u;
      QHostAddress::toString((QHostAddress *)&v180);
      v108 = QDebug::operator<<(&v179, v180);
      v109 = QDebug::operator<<(v108, "/");
      QHostAddress::toString((QHostAddress *)&v186);
      QDebug::operator<<(v109, v186);
      v106 += 8;
      QString::~QString(&v186);
      QString::~QString(&v180);
      QDebug::~QDebug((QDebug *)&v179);
      v105 = v168;
    }
    v110 = 0;
    v174 = QListData::shared_null;
    v172 = QListData::shared_null;
    v173 = (QtPrivate::RefCount *)&QArrayData::shared_null;
    while ( 1 )
    {
      QString::QString((QString *)&v190, "Dns%1");
      QString::arg(&v179, &v190, v110, 0, 10, 32);
      v113 = QMapData<QString,QVariant>::findNode(*(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL), &v179);
      QString::~QString(&v179);
      QString::~QString(&v190);
      if ( !v113 )
        break;
      QHostAddress::QHostAddress((QHostAddress *)&v178);
      QString::QString((QString *)&v186, "Dns%1");
      QString::arg(&v180, &v186, v110, 0, 10, 32);
      v111 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v180);
      QVariant::QVariant((QVariant *)&v190, v111);
      QVariant::toString((QVariant *)&v179);
      v112 = QHostAddress::setAddress((QHostAddress *)&v178, (const QString *)&v179);
      QString::~QString(&v179);
      QVariant::~QVariant((QVariant *)&v190);
      QString::~QString(&v180);
      QString::~QString(&v186);
      if ( !v112 )
      {
        v4 = operator new(0x18u);
        *(_WORD *)(v4 + 8) = 513;
        *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
        *(_QWORD *)v4 = off_CBCB40;
        QString::QString((QString *)&v180, "Dns address %1 invalid");
        QString::arg(&v179, &v180, v110, 0, 10, 32);
        QVariant::QVariant((QVariant *)&v190, (const QString *)&v179);
        QString::QString((QString *)&v186, "ErrorInfo");
        QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
        QString::~QString(&v186);
        QVariant::~QVariant((QVariant *)&v190);
        QString::~QString(&v179);
        QString::~QString(&v180);
        QHostAddress::~QHostAddress((QHostAddress *)&v178);
        QList<QString>::~QList(&v172, &v186);
        goto LABEL_181;
      }
      QList<QHostAddress>::append(&v174, &v178);
      ++v110;
      QHostAddress::~QHostAddress((QHostAddress *)&v178);
    }
    QString::QString((QString *)&v190, "DomainName");
    v114 = QMapData<QString,QVariant>::findNode(*(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL), &v190);
    QString::~QString(&v190);
    if ( v114 )
    {
      QString::QString((QString *)&v186, "DomainName");
      v115 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v186);
      QVariant::QVariant((QVariant *)&v190, v115);
      QVariant::toString((QVariant *)&v180);
      v116 = v173;
      v173 = v180;
      v180 = v116;
      QString::~QString(&v180);
      QVariant::~QVariant((QVariant *)&v190);
      QString::~QString(&v186);
    }
    v117 = 0;
    v157 = &v172;
    v150 = &v173;
    while ( 1 )
    {
      QString::QString((QString *)&v190, "SearchDomain%1");
      QString::arg(&v186, &v190, v117, 0, 10, 32);
      v119 = QMapData<QString,QVariant>::findNode(*(_QWORD *)(*((_QWORD *)a2 + 2) + 16LL), &v186);
      QString::~QString(&v186);
      QString::~QString(&v190);
      if ( !v119 )
        break;
      QString::QString((QString *)&v186, "SearchDomain%1");
      QString::arg(&v180, &v186, v117, 0, 10, 32);
      v118 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v180);
      QVariant::QVariant((QVariant *)&v190, v118);
      QVariant::toString((QVariant *)&v178);
      QVariant::~QVariant((QVariant *)&v190);
      QString::~QString(&v180);
      QString::~QString(&v186);
      if ( (_UNKNOWN *)v178 == &QArrayData::shared_null )
      {
        v4 = operator new(0x18u);
        *(_WORD *)(v4 + 8) = 513;
        *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
        *(_QWORD *)v4 = off_CBCB40;
        QString::QString((QString *)&v180, "Search domain %1 invalid");
        QString::arg(&v179, &v180, v117, 0, 10, 32);
        QVariant::QVariant((QVariant *)&v190, (const QString *)&v179);
        QString::QString((QString *)&v186, "ErrorInfo");
        v128 = (int *)&v186;
        QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
        QString::~QString(&v186);
        QVariant::~QVariant((QVariant *)&v190);
        QString::~QString(&v179);
        QString::~QString(&v180);
        QString::~QString(&v178);
        goto LABEL_180;
      }
      QList<QString>::append(&v172, &v178);
      ++v117;
      QString::~QString(&v178);
    }
    if ( !BYTE1(v165) )
    {
      v134 = HIBYTE(v165);
      v128 = &v182;
      if ( (unsigned __int8)tunDevice::configureIp(this, &v182, v166, *(unsigned __int16 *)v167, HIBYTE(v165)) )
      {
        v137 = v168[2];
        if ( v168[3] == v137
          || (v128 = (int *)&v168,
              (unsigned __int8)tunDevice::configureRoutes(
                                 (int)this,
                                 (int)&v168,
                                 *(unsigned __int16 *)&v167[4],
                                 v137,
                                 v135,
                                 v136,
                                 v147,
                                 (QHostAddress *)&v186,
                                 (int)&v173,
                                 &v178,
                                 (int)&v170,
                                 (int)&v180,
                                 &v179,
                                 (int)a2,
                                 v155,
                                 (int)&v175,
                                 (int)&v174,
                                 (int)&v172,
                                 (int)&v176,
                                 (int)&v168,
                                 &v177,
                                 v159,
                                 v160,
                                 (int)&v184,
                                 (int)&v182,
                                 (int)&v183,
                                 v165,
                                 *(int *)v167,
                                 (int)v168,
                                 v169,
                                 v170,
                                 v171,
                                 (int)v172,
                                 (int)v173,
                                 (int)v174,
                                 v175,
                                 v176,
                                 v177,
                                 v178,
                                 v179,
                                 (int)v180,
                                 v181,
                                 v182,
                                 v183,
                                 v184,
                                 v185,
                                 (int)v186,
                                 (char)v187)) )
        {
          if ( v174[3] == v174[2] )
            goto LABEL_225;
          QList<QString>::QList(v153, v157);
          v186 = v173;
          QtPrivate::RefCount::ref(v173);
          QList<QHostAddress>::QList(&v190, v156);
          v128 = (int *)&v190;
          v138 = tunDevice::configureDNSes(this, &v190, v134, v148, v153);
          QList<QHostAddress>::~QList(&v190);
          QString::~QString(v148);
          QList<QString>::~QList(v153, &v190);
          if ( v138 )
          {
LABEL_225:
            if ( (unsigned __int8)tunDevice::bringUp(this) )
            {
              *((_BYTE *)this + 2272) = 1;
LABEL_179:
              v4 = operator new(0x18u);
              *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
              *(_QWORD *)v4 = off_CBCB40;
              *(_WORD *)(v4 + 8) = 257;
              goto LABEL_180;
            }
            v4 = operator new(0x18u);
            *(_WORD *)(v4 + 8) = 513;
            *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
            *(_QWORD *)v4 = off_CBCB40;
            QVariant::QVariant((QVariant *)&v190, "Interface can't be brought up");
            v146 = (QtPrivate::RefCount **)v148;
            QString::QString(v148, "ErrorInfo");
            v128 = (int *)v148;
            QMap<QString,QVariant>::insert(v4 + 16, v148, &v190);
          }
          else
          {
            v4 = operator new(0x18u);
            *(_WORD *)(v4 + 8) = 513;
            *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
            *(_QWORD *)v4 = off_CBCB40;
            QVariant::QVariant((QVariant *)&v190, "DNS configuration failed");
            v146 = (QtPrivate::RefCount **)v148;
            QString::QString(v148, "ErrorInfo");
            v128 = (int *)v148;
            QMap<QString,QVariant>::insert(v4 + 16, v148, &v190);
          }
        }
        else
        {
          v4 = operator new(0x18u);
          *(_WORD *)(v4 + 8) = 513;
          *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
          *(_QWORD *)v4 = off_CBCB40;
          QVariant::QVariant((QVariant *)&v190, "Routes configuration failed");
          v146 = (QtPrivate::RefCount **)v148;
          QString::QString(v148, "ErrorInfo");
          v128 = (int *)v148;
          QMap<QString,QVariant>::insert(v4 + 16, v148, &v190);
        }
      }
      else
      {
        v4 = operator new(0x18u);
        *(_WORD *)(v4 + 8) = 513;
        *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
        *(_QWORD *)v4 = off_CBCB40;
        QVariant::QVariant((QVariant *)&v190, "Ip configuration failed");
        v146 = &v186;
        QString::QString((QString *)&v186, "ErrorInfo");
        v128 = (int *)&v186;
        QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
      }
      goto LABEL_207;
    }
    v120 = *((_DWORD **)this + 281);
    if ( v120 == v174 )
      goto LABEL_203;
    v121 = (int)v120[3];
    v122 = (int)v120[2];
    v123 = (int)v174[2];
    if ( v120[3] - (_DWORD)v122 != v174[3] - (_DWORD)v123 )
      goto LABEL_166;
    v142 = v120 + 4;
    v143 = &v174[2 * v123 + 4];
    v144 = &v142[2 * v122];
    v145 = &v142[2 * v121];
    if ( v144 == v145 )
    {
LABEL_203:
      if ( (unsigned __int8)operator==((char *)this + 2256, &v173)
        && (unsigned __int8)QList<QString>::operator==((char *)this + 2264, &v172) )
      {
        LOBYTE(v150) = 0;
LABEL_167:
        v124 = *((_DWORD **)this + 279);
        if ( v168 == v124 )
          goto LABEL_197;
        v125 = (int)v168[2];
        v126 = (int)v124[2];
        if ( v168[3] - (_DWORD)v125 != v124[3] - (_DWORD)v126 )
          goto LABEL_169;
        v139 = (QHostAddress *)&v168[2 * v125 + 4];
        v151 = (QHostAddress *)&v124[2 * v126 + 4];
        v152 = (QHostAddress *)&v168[2 * v168[3] + 4];
        if ( v139 == v152 )
        {
LABEL_197:
          v127 = 0;
          if ( *((_WORD *)this + 1120) == *(_WORD *)&v167[4] )
          {
LABEL_170:
            if ( !(unsigned __int8)QHostAddress::operator==(&v182, (char *)this + 2192)
              || !(unsigned __int8)QHostAddress::operator==(&v183, (char *)this + 2200)
              || (v128 = (int *)((char *)this + 2208),
                  !(unsigned __int8)QHostAddress::operator==(&v184, (char *)this + 2208))
              || *((_WORD *)this + 1108) != (_WORD)v166
              || *((_WORD *)this + 1109) != *(_WORD *)v167
              || *((_BYTE *)this + 2220) != HIBYTE(v165) )
            {
              v190 = 2;
              v191 = 0;
              v192 = 0;
              v193 = (QtPrivate::RefCount *)"default";
              QMessageLogger::debug((QMessageLogger *)&v186);
              *((_BYTE *)v186 + 32) = 0;
              QDebug::operator<<(&v186, "Interface reconfiguration needed");
              QDebug::~QDebug((QDebug *)&v186);
              if ( !(unsigned __int8)tunDevice::deconfigureIp(this) )
              {
                v146 = &v186;
                v190 = 2;
                v191 = 0;
                v193 = (QtPrivate::RefCount *)"default";
                v192 = 0;
                QMessageLogger::critical((QMessageLogger *)&v186);
                *((_BYTE *)v186 + 32) = 0;
                QDebug::operator<<(&v186, "Interface reconfiguration failed");
                QDebug::~QDebug((QDebug *)&v186);
                v4 = operator new(0x18u);
                *(_WORD *)(v4 + 8) = 513;
                *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
                *(_QWORD *)v4 = off_CBCB40;
                QVariant::QVariant((QVariant *)&v190, "Ip reconfiguration failed");
                QString::QString((QString *)&v186, "ErrorInfo");
                v128 = (int *)&v186;
                QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
                goto LABEL_207;
              }
              v128 = &v182;
              if ( !(unsigned __int8)tunDevice::configureIp(this, &v182, v166, *(unsigned __int16 *)v167, HIBYTE(v165)) )
              {
                v4 = operator new(0x18u);
                *(_WORD *)(v4 + 8) = 513;
                *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
                *(_QWORD *)v4 = off_CBCB40;
                QVariant::QVariant((QVariant *)&v190, "Ip reconfiguration failed");
                v146 = &v186;
                QString::QString((QString *)&v186, "ErrorInfo");
                v128 = (int *)&v186;
                QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
                goto LABEL_207;
              }
            }
            if ( !v127
              || (v131 = v168[2], v168[3] == v131)
              || (v128 = (int *)&v168,
                  (unsigned __int8)tunDevice::configureRoutes(
                                     (int)this,
                                     (int)&v168,
                                     *(unsigned __int16 *)&v167[4],
                                     v131,
                                     v129,
                                     v130,
                                     v147,
                                     (QHostAddress *)&v186,
                                     (int)v150,
                                     v151,
                                     (int)v152,
                                     (int)&v180,
                                     &v179,
                                     (int)a2,
                                     v155,
                                     (int)&v175,
                                     (int)&v174,
                                     (int)&v172,
                                     (int)&v176,
                                     (int)&v168,
                                     &v177,
                                     v159,
                                     v160,
                                     (int)&v184,
                                     (int)&v182,
                                     (int)&v183,
                                     v165,
                                     *(int *)v167,
                                     (int)v168,
                                     v169,
                                     v170,
                                     v171,
                                     (int)v172,
                                     (int)v173,
                                     (int)v174,
                                     v175,
                                     v176,
                                     v177,
                                     v178,
                                     v179,
                                     (int)v180,
                                     v181,
                                     v182,
                                     v183,
                                     v184,
                                     v185,
                                     (int)v186,
                                     (char)v187)) )
            {
              if ( !(_BYTE)v150 )
                goto LABEL_179;
              if ( v174[3] == v174[2] )
                goto LABEL_179;
              QList<QString>::QList(v153, v157);
              v186 = v173;
              QtPrivate::RefCount::ref(v173);
              QList<QHostAddress>::QList(&v190, v156);
              v128 = (int *)&v190;
              v132 = tunDevice::configureDNSes(this, &v190, HIBYTE(v165), v148, v153);
              QList<QHostAddress>::~QList(&v190);
              QString::~QString(v148);
              QList<QString>::~QList(v153, &v190);
              if ( v132 )
                goto LABEL_179;
              v4 = operator new(0x18u);
              *(_WORD *)(v4 + 8) = 513;
              *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
              *(_QWORD *)v4 = off_CBCB40;
              QVariant::QVariant((QVariant *)&v190, "DNS reconfiguration failed");
              v146 = (QtPrivate::RefCount **)v148;
              QString::QString(v148, "ErrorInfo");
              v128 = (int *)v148;
              QMap<QString,QVariant>::insert(v4 + 16, v148, &v190);
            }
            else
            {
              v4 = operator new(0x18u);
              *(_WORD *)(v4 + 8) = 513;
              *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
              *(_QWORD *)v4 = off_CBCB40;
              QVariant::QVariant((QVariant *)&v190, "Routes reconfiguration failed");
              v146 = (QtPrivate::RefCount **)v148;
              QString::QString(v148, "ErrorInfo");
              v128 = (int *)v148;
              QMap<QString,QVariant>::insert(v4 + 16, v148, &v190);
            }
LABEL_207:
            QString::~QString(v146);
            QVariant::~QVariant((QVariant *)&v190);
LABEL_180:
            QList<QString>::~QList(v157, v128);
LABEL_181:
            QString::~QString(&v173);
            QList<QHostAddress>::~QList(v156);
            goto LABEL_52;
          }
        }
        else
        {
          while ( 1 )
          {
            v140 = *(_QWORD *)v139;
            v141 = *(_QWORD *)v151;
            if ( !(unsigned __int8)QHostAddress::operator==(*(_QWORD *)v139, *(_QWORD *)v151)
              || !(unsigned __int8)QHostAddress::operator==(v140 + 8, v141 + 8)
              || !(unsigned __int8)QHostAddress::operator==(v140 + 16, v141 + 16)
              || !(unsigned __int8)operator==(v140 + 24, v141 + 24) )
            {
              break;
            }
            v151 = (QHostAddress *)((char *)v151 + 8);
            v139 = (QHostAddress *)((char *)v139 + 8);
            if ( v152 == v139 )
              goto LABEL_197;
          }
        }
LABEL_169:
        v190 = 2;
        v191 = 0;
        v192 = 0;
        v193 = (QtPrivate::RefCount *)"default";
        QMessageLogger::debug((QMessageLogger *)&v186);
        *((_BYTE *)v186 + 32) = 0;
        QDebug::operator<<(&v186, "Route reconfiguration needed");
        QDebug::~QDebug((QDebug *)&v186);
        v127 = tunDevice::deconfigureRoutes(this);
        if ( !v127 )
        {
          v146 = &v186;
          v190 = 2;
          v191 = 0;
          v193 = (QtPrivate::RefCount *)"default";
          v192 = 0;
          QMessageLogger::critical((QMessageLogger *)&v186);
          *((_BYTE *)v186 + 32) = 0;
          QDebug::operator<<(&v186, "Route reconfiguration failed");
          QDebug::~QDebug((QDebug *)&v186);
          v4 = operator new(0x18u);
          *(_WORD *)(v4 + 8) = 513;
          *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
          *(_QWORD *)v4 = off_CBCB40;
          QVariant::QVariant((QVariant *)&v190, "Route reconfiguration failed");
          QString::QString((QString *)&v186, "ErrorInfo");
          v128 = (int *)&v186;
          QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
          goto LABEL_207;
        }
        goto LABEL_170;
      }
    }
    else
    {
      v150 = &v173;
      while ( (unsigned __int8)QHostAddress::operator==(*v144, *v143) )
      {
        ++v144;
        ++v143;
        if ( v145 == v144 )
          goto LABEL_203;
      }
    }
LABEL_166:
    v190 = 2;
    v191 = 0;
    v192 = 0;
    v193 = (QtPrivate::RefCount *)"default";
    QMessageLogger::debug((QMessageLogger *)&v186);
    *((_BYTE *)v186 + 32) = 0;
    QDebug::operator<<(&v186, "DNS reconfiguration needed");
    QDebug::~QDebug((QDebug *)&v186);
    LOBYTE(v150) = tunDevice::deconfigureDNSes(this);
    if ( !(_BYTE)v150 )
    {
      v146 = &v186;
      v190 = 2;
      v191 = 0;
      v193 = (QtPrivate::RefCount *)"default";
      v192 = 0;
      QMessageLogger::critical((QMessageLogger *)&v186);
      *((_BYTE *)v186 + 32) = 0;
      QDebug::operator<<(&v186, "DNS reconfiguration failed");
      QDebug::~QDebug((QDebug *)&v186);
      v4 = operator new(0x18u);
      *(_WORD *)(v4 + 8) = 513;
      *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
      *(_QWORD *)v4 = off_CBCB40;
      QVariant::QVariant((QVariant *)&v190, "DNS reconfiguration failed");
      QString::QString((QString *)&v186, "ErrorInfo");
      v128 = (int *)&v186;
      QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
      goto LABEL_207;
    }
    goto LABEL_167;
  }
  v152 = (QHostAddress *)&v170;
  QHostAddress::QHostAddress((QHostAddress *)&v170);
  QHostAddress::QHostAddress((QHostAddress *)&v169);
  QString::QString((QString *)&v172, "Network");
  QString::QString((QString *)&v175, "Resource%1");
  QString::arg(&v174, &v175, v159, 0, 10, 32);
  v64 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v174);
  QVariant::QVariant((QVariant *)&v186, v64);
  QVariant::toMap((QVariant *)&v173);
  QMap<QString,QVariant>::operator[](&v173, &v172);
  QVariant::toString((QVariant *)&v171);
  if ( (unsigned __int8)QHostAddress::setAddress((QHostAddress *)&v170, (const QString *)&v171) )
  {
    QString::QString((QString *)&v177, "Netmask");
    QString::QString((QString *)&v180, "Resource%1");
    QString::arg(&v179, &v180, v159, 0, 10, 32);
    v65 = (const QVariant *)QMap<QString,QVariant>::operator[](v155, &v179);
    QVariant::QVariant((QVariant *)&v190, v65);
    QVariant::toMap((QVariant *)&v178);
    QMap<QString,QVariant>::operator[](&v178, &v177);
    QVariant::toString((QVariant *)&v176);
    v66 = QHostAddress::setAddress((QHostAddress *)&v169, (const QString *)&v176);
    QString::~QString(&v176);
    QMap<QString,QVariant>::~QMap(&v178, &v176);
    QVariant::~QVariant((QVariant *)&v190);
    QString::~QString(&v179);
    QString::~QString(&v180);
    QString::~QString(&v177);
    QString::~QString(&v171);
    QMap<QString,QVariant>::~QMap(&v173, &v176);
    QVariant::~QVariant((QVariant *)&v186);
    QString::~QString(&v174);
    QString::~QString(&v175);
    QString::~QString(&v172);
    if ( !v66 )
      goto LABEL_51;
    if ( (unsigned __int8)QHostAddress::operator==(&v170, 6) && (unsigned __int8)QHostAddress::operator==(&v169, 6) )
    {
      QString::QString((QString *)&v186, "0.0.0.0");
      QHostAddress::QHostAddress((QHostAddress *)&v190, (const QString *)&v186);
      QString::~QString(&v186);
      QString::QString((QString *)&v186, "128.0.0.0");
      QHostAddress::QHostAddress((QHostAddress *)&v191, (const QString *)&v186);
      QString::~QString(&v186);
      QHostAddress::QHostAddress((QHostAddress *)&v192, (const QHostAddress *)&v184);
      v193 = *((QtPrivate::RefCount **)this + 8);
      QtPrivate::RefCount::ref(v193);
      QList<tunRoute>::append(&v168, &v190);
      tunRoute::~tunRoute((tunRoute *)&v190);
      QString::QString((QString *)&v186, "128.0.0.0");
      QHostAddress::QHostAddress((QHostAddress *)&v190, (const QString *)&v186);
      QString::~QString(&v186);
      QString::QString((QString *)&v186, "128.0.0.0");
      QHostAddress::QHostAddress((QHostAddress *)&v191, (const QString *)&v186);
      QString::~QString(&v186);
      QHostAddress::QHostAddress((QHostAddress *)&v192, (const QHostAddress *)&v184);
      v193 = *((QtPrivate::RefCount **)this + 8);
      QtPrivate::RefCount::ref(v193);
      QList<tunRoute>::append(&v168, &v190);
      tunRoute::~tunRoute((tunRoute *)&v190);
      goto LABEL_107;
    }
    QHostAddress::QHostAddress((QHostAddress *)&v186, (const QHostAddress *)&v170);
    QHostAddress::QHostAddress((QHostAddress *)&v187, (const QHostAddress *)&v169);
    QHostAddress::QHostAddress((QHostAddress *)v188, (const QHostAddress *)&v184);
    v189 = *((QtPrivate::RefCount **)this + 8);
    QtPrivate::RefCount::ref(v189);
    if ( *v168 > 1u )
      QList<tunRoute>::detach_helper(&v168, (unsigned int)v168[1]);
    v67 = v168;
    v68 = (QHostAddress **)&v168[2 * v168[2] + 4];
    while ( 1 )
    {
      if ( *v67 > 1u )
        QList<tunRoute>::detach_helper(&v168, (unsigned int)v168[1]);
      if ( v68 == (QHostAddress **)&v168[2 * v168[3] + 4] )
      {
        QList<tunRoute>::append(&v168, &v186);
        goto LABEL_131;
      }
      if ( !(unsigned __int8)operator==((char *)*v68 + 24, (char *)this + 64) )
        goto LABEL_113;
      if ( (unsigned __int8)QHostAddress::operator==(*v68, &v170)
        && (unsigned __int8)QHostAddress::operator==((char *)*v68 + 8, &v169) )
      {
        v190 = 2;
        v191 = 0;
        v192 = 0;
        v193 = (QtPrivate::RefCount *)"default";
        QMessageLogger::debug((QMessageLogger *)&v178);
        v98 = v178;
        v9 = *(_DWORD *)(v178 + 40) <= 1;
        *(_BYTE *)(v178 + 32) = 0;
        if ( !v9 )
          *(_DWORD *)(v98 + 72) |= 1u;
        v99 = QDebug::operator<<(&v178, "Duplicate resource network supplied, skip this resource ");
        QHostAddress::toString((QHostAddress *)&v179);
        v100 = QDebug::operator<<(v99, v179);
        v101 = QDebug::operator<<(v100, "/");
        QHostAddress::toString((QHostAddress *)&v180);
        QDebug::operator<<(v101, v180);
        QString::~QString(&v180);
        QString::~QString(&v179);
        QDebug::~QDebug((QDebug *)&v178);
LABEL_131:
        tunRoute::~tunRoute((tunRoute *)&v186);
LABEL_107:
        ++v159;
        QHostAddress::~QHostAddress((QHostAddress *)&v169);
        QHostAddress::~QHostAddress((QHostAddress *)&v170);
        goto LABEL_99;
      }
      v69 = QHostAddress::toIPv4Address((QHostAddress *)&v169);
      if ( v69 > (unsigned int)QHostAddress::toIPv4Address((QHostAddress *)((char *)*v68 + 8)) )
      {
        v70 = QHostAddress::toIPv4Address((QHostAddress *)&v170);
        v71 = QHostAddress::toIPv4Address((QHostAddress *)((char *)*v68 + 8)) & v70;
        v72 = QHostAddress::toIPv4Address(*v68);
        if ( v71 == ((unsigned int)QHostAddress::toIPv4Address((QHostAddress *)((char *)*v68 + 8)) & v72) )
        {
          v190 = 2;
          v191 = 0;
          v192 = 0;
          v193 = (QtPrivate::RefCount *)"default";
          QMessageLogger::debug((QMessageLogger *)&v176);
          v89 = v176;
          v9 = *(_DWORD *)(v176 + 40) <= 1;
          *(_BYTE *)(v176 + 32) = 0;
          if ( !v9 )
            *(_DWORD *)(v89 + 72) |= 1u;
          v90 = QDebug::operator<<(&v176, "Network resource ");
          QHostAddress::toString((QHostAddress *)&v177);
          v91 = QDebug::operator<<(v90, v177);
          v92 = QDebug::operator<<(v91, "/");
          QHostAddress::toString((QHostAddress *)&v178);
          v93 = QDebug::operator<<(v92, v178);
          v94 = QDebug::operator<<(v93, " contained by already present resource subnet ");
          QHostAddress::toString((QHostAddress *)&v179);
          v95 = QDebug::operator<<(v94, v179);
          v96 = QDebug::operator<<(v95, "/");
          QHostAddress::toString((QHostAddress *)&v180);
          v97 = QDebug::operator<<(v96, v180);
          QDebug::operator<<(v97, ", skip this resource");
          QString::~QString(&v180);
          QString::~QString(&v179);
          QString::~QString(&v178);
          QString::~QString(&v177);
          QDebug::~QDebug((QDebug *)&v176);
          goto LABEL_131;
        }
      }
      v73 = QHostAddress::toIPv4Address((QHostAddress *)&v169);
      if ( v73 < (unsigned int)QHostAddress::toIPv4Address((QHostAddress *)((char *)*v68 + 8))
        && (v74 = QHostAddress::toIPv4Address(*v68),
            v75 = QHostAddress::toIPv4Address((QHostAddress *)&v169) & v74,
            v76 = QHostAddress::toIPv4Address((QHostAddress *)&v170),
            v75 == ((unsigned int)QHostAddress::toIPv4Address((QHostAddress *)&v169) & v76)) )
      {
        v190 = 2;
        v191 = 0;
        v192 = 0;
        v193 = (QtPrivate::RefCount *)"default";
        QMessageLogger::debug((QMessageLogger *)&v176);
        v77 = v176;
        v9 = *(_DWORD *)(v176 + 40) <= 1;
        *(_BYTE *)(v176 + 32) = 0;
        if ( !v9 )
          *(_DWORD *)(v77 + 72) |= 1u;
        v78 = QDebug::operator<<(&v176, "Network resource ");
        QHostAddress::toString((QHostAddress *)&v177);
        v79 = QDebug::operator<<(v78, v177);
        v80 = QDebug::operator<<(v79, "/");
        QHostAddress::toString((QHostAddress *)&v178);
        v81 = QDebug::operator<<(v80, v178);
        v82 = QDebug::operator<<(v81, " contains previously added resource subnet ");
        QHostAddress::toString((QHostAddress *)&v179);
        v83 = QDebug::operator<<(v82, v179);
        v84 = QDebug::operator<<(v83, "/");
        QHostAddress::toString((QHostAddress *)&v180);
        v85 = QDebug::operator<<(v84, v180);
        QDebug::operator<<(v85, ", removing previous resource");
        QString::~QString(&v180);
        QString::~QString(&v179);
        QString::~QString(&v178);
        QString::~QString(&v177);
        QDebug::~QDebug((QDebug *)&v176);
        if ( *v168 > 1u )
        {
          v133 = ((char *)v68 - (char *)&v168[2 * v168[2] + 4]) >> 3;
          QList<tunRoute>::detach(&v168);
          v68 = (QHostAddress **)&v168[2 * (int)v133 + 4 + 2 * (__int64)(int)v168[2]];
        }
        v86 = *v68;
        if ( *v68 )
        {
          tunRoute::~tunRoute(*v68);
          operator delete(v86);
        }
        v68 = (QHostAddress **)QListData::erase((QListData *)&v168, (void **)v68);
      }
      else
      {
LABEL_113:
        ++v68;
      }
      v67 = v168;
    }
  }
  QString::~QString(&v171);
  QMap<QString,QVariant>::~QMap(&v173, &v171);
  QVariant::~QVariant((QVariant *)&v186);
  QString::~QString(&v174);
  QString::~QString(&v175);
  QString::~QString(&v172);
LABEL_51:
  v4 = operator new(0x18u);
  *(_WORD *)(v4 + 8) = 513;
  *(_QWORD *)(v4 + 16) = &QMapDataBase::shared_null;
  *(_QWORD *)v4 = off_CBCB40;
  QVariant::QVariant((QVariant *)&v190, "Supplied resource network/netmask values incorrect");
  QString::QString((QString *)&v186, "ErrorInfo");
  QMap<QString,QVariant>::insert(v4 + 16, &v186, &v190);
  QString::~QString(&v186);
  QVariant::~QVariant((QVariant *)&v190);
  QHostAddress::~QHostAddress((QHostAddress *)&v169);
  QHostAddress::~QHostAddress((QHostAddress *)&v170);
LABEL_52:
  QList<tunRoute>::~QList(v158);
LABEL_7:
  QHostAddress::~QHostAddress(v162);
  QHostAddress::~QHostAddress(v164);
  QHostAddress::~QHostAddress(v163);
  return v4;
}
