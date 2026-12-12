// EA 0x4fbeb0 _ZN10vpnSession14refreshTunnelsE10QByteArray
__int64 __fastcall vpnSession::refreshTunnels(__int64 a1, QByteArray *a2)
{
  __int64 v3; // rax
  __int64 v4; // rax
  __int64 v5; // rdx
  int v6; // edx
  __int64 v7; // rax
  QMapNodeBase *v8; // rcx
  QMapNodeBase *Node; // rdi
  QHashData *v10; // rax
  int v11; // ebx
  QHashData *v12; // rdi
  QHashData *v13; // r12
  int v14; // esi
  __int64 i; // rax
  QHashData *v16; // r12
  unsigned int v17; // eax
  __int64 v18; // rcx
  unsigned int v19; // r13d
  __int64 v20; // rdx
  QHashData **v21; // rbx
  QHashData *v22; // rax
  char v23; // al
  __int64 v24; // r13
  __int64 v25; // rbx
  __int64 v26; // r12
  __int64 v27; // r12
  QHashData *v28; // rax
  QtPrivate::RefCount *v29; // rdi
  __int64 v30; // rax
  __int64 v31; // r12
  void *v32; // rdx
  void (__fastcall *v33)(__int64, void **); // rbx
  int v34; // edx
  __int64 v35; // r12
  unsigned int *v36; // r12
  __int64 v37; // rax
  __int64 *v38; // rdx
  __int64 *v39; // rcx
  __int64 v40; // rax
  QMapDataBase *v41; // rdi
  _QWORD *v42; // r12
  _QWORD *v43; // r13
  _QWORD *v44; // rbx
  _QWORD *v45; // r12
  char v46; // r8
  _QWORD *v47; // rax
  const char *v48; // r8
  QObject *v49; // r12
  QMapNodeBase *v50; // rsi
  QMapDataBase *v51; // rdi
  __int64 v52; // r12
  QMapNodeBase *v53; // r12
  QMapNodeBase *v54; // rbx
  _QWORD *v55; // r13
  char v56; // r8
  QMapNodeBase *v57; // rax
  bool v58; // zf
  void *v59; // rdi
  int v60; // edx
  signed __int32 v61; // et0
  QHashData *v62; // rdi
  int v63; // edx
  volatile signed __int32 *v64; // rax
  signed __int32 v65; // et0
  void **v66; // r8
  unsigned int v67; // r13d
  volatile signed __int32 *v69; // rdi
  QMapDataBase *v70; // r13
  QMapNodeBase *v71; // r13
  QMapDataBase *v72; // rdi
  QMapNodeBase *v73; // rbx
  QMapNodeBase *v74; // rax
  char v75; // r8
  bool v76; // r12
  __int64 v77; // rax
  QtPrivate::RefCount *v78; // rdi
  __int64 Data; // rax
  __int64 v80; // r12
  QMapDataBase *v81; // r13
  __int64 v82; // rdi
  unsigned __int64 *v83; // rax
  __int64 v84; // rax
  __int64 v85; // r12
  __int64 v86; // rbx
  __int64 v87; // rdi
  __int64 *v88; // rax
  __int64 v89; // rax
  __int64 v90; // rbx
  _QWORD *v91; // rbx
  __int64 v92; // rbx
  _QWORD *v93; // r14
  _QWORD *v94; // r13
  _QWORD *v95; // rbx
  __int64 v96; // rax
  __int64 v97; // rax
  _QWORD *v98; // rbx
  _QWORD *v99; // rbx
  _QWORD *v100; // r13
  _QWORD *v101; // rbx
  _QWORD *v102; // rbx
  _QWORD *v103; // r13
  _QWORD *v104; // r14
  _QWORD *v105; // r13
  _QWORD *v106; // rbx
  _QWORD *v107; // r13
  _QWORD *v108; // rbx
  _QWORD *v109; // rbx
  _QWORD *v110; // r13
  _QWORD *v111; // r14
  __int64 v112; // rax
  __int64 v113; // rax
  _QWORD *v114; // r14
  _QWORD *v115; // r13
  _QWORD *v116; // r14
  _QWORD *v117; // r13
  _QWORD *v118; // rbx
  _QWORD *v119; // r13
  _QWORD *v120; // r14
  _QWORD *v121; // r13
  _QWORD *v122; // rbx
  _QWORD *v123; // r13
  _QWORD *v124; // rbx
  _QWORD *v125; // rbx
  _QWORD *v126; // rbx
  _QWORD *v127; // r13
  _QWORD *v128; // r14
  __int64 v129; // rax
  __int64 v130; // rax
  _QWORD *v131; // r14
  _QWORD *v132; // r13
  _QWORD *v133; // r14
  _QWORD *v134; // r13
  _QWORD *v135; // rbx
  _QWORD *v136; // r13
  _QWORD *v137; // r14
  _QWORD *v138; // r13
  _QWORD *v139; // rbx
  _QWORD *v140; // r13
  _QWORD *v141; // rbx
  _QWORD *v142; // rbx
  _QWORD *v143; // r13
  _QWORD *v144; // r14
  __int64 v145; // rax
  QString *v146; // rax
  _QWORD *v147; // r14
  _QWORD *v148; // r13
  _QWORD *v149; // r14
  _QWORD *v150; // r13
  _QWORD *v151; // rbx
  _QWORD *v152; // r13
  _QWORD *v153; // r14
  _QWORD *v154; // r13
  _QWORD *v155; // rbx
  _QWORD *v156; // r13
  _QWORD *v157; // rbx
  __int64 v158; // rbx
  _QWORD *v159; // rbx
  _QWORD *v160; // rbx
  _QWORD *v161; // r13
  _QWORD *v162; // r14
  __int64 v163; // rax
  __int64 v164; // rax
  _QWORD *v165; // r14
  _QWORD *v166; // r13
  _QWORD *v167; // r14
  _QWORD *v168; // r13
  _QWORD *v169; // rbx
  _QWORD *v170; // r13
  _QWORD *v171; // r14
  _QWORD *v172; // r13
  _QWORD *v173; // rbx
  _QWORD *v174; // r13
  _QWORD *v175; // rbx
  _QWORD *v176; // rbx
  _QWORD *v177; // r13
  _QWORD *v178; // r14
  __int64 v179; // rax
  QString *v180; // rax
  _QWORD *v181; // r14
  _QWORD *v182; // r13
  _QWORD *v183; // r14
  _QWORD *v184; // r13
  _QWORD *v185; // rbx
  _QWORD *v186; // r13
  _QWORD *v187; // r14
  _QWORD *v188; // r13
  _QWORD *v189; // rbx
  _QWORD *v190; // r13
  _QWORD *v191; // rbx
  _QWORD *v192; // rbx
  _QWORD *v193; // r13
  _QWORD *v194; // r14
  __int64 v195; // rax
  __int64 v196; // rax
  QString *v197; // rax
  __int64 v198; // rax
  __int64 v199; // rax
  _QWORD *v200; // r14
  __int64 v201; // rax
  __int64 v202; // rax
  _QWORD *v203; // r14
  _QWORD *v204; // r13
  _QWORD *v205; // r14
  __int64 v206; // rax
  __int64 v207; // rax
  _QWORD *v208; // r14
  _QWORD *v209; // r13
  _QWORD *v210; // r14
  _QWORD *v211; // r13
  _QWORD *v212; // rbx
  _QWORD *v213; // r13
  _QWORD *v214; // r14
  __int64 v215; // rax
  __int64 v216; // rax
  _QWORD *v217; // r14
  _QWORD *v218; // r13
  _QWORD *v219; // r14
  _QWORD *v220; // r13
  _QWORD *v221; // rbx
  _QWORD *v222; // r13
  _QWORD *v223; // r14
  _QWORD *v224; // r13
  _QWORD *v225; // rbx
  _QWORD *v226; // r13
  _QWORD *v227; // rbx
  __int64 v228; // rax
  QtPrivate::RefCount *v229; // rdi
  QMapDataBase *v230; // r12
  unsigned __int64 *v231; // rax
  QHashData *v232; // rbx
  unsigned int v233; // r12d
  __int64 v234; // rcx
  unsigned int v235; // r13d
  __int64 v236; // rdx
  QHashData **v237; // r12
  QHashData *v238; // rax
  char v239; // bl
  QHashData *v240; // r14
  QHashData *v241; // rdi
  QHashData *v242; // r13
  char v243; // bl
  char v244; // al
  int v245; // eax
  int v246; // esi
  QMapNodeBase *v247; // [rsp+8h] [rbp-130h]
  QMapNodeBase *v248; // [rsp+8h] [rbp-130h]
  QMapNodeBase *v249; // [rsp+28h] [rbp-110h]
  __int64 v250; // [rsp+28h] [rbp-110h]
  __int64 v251; // [rsp+28h] [rbp-110h]
  __int64 v252; // [rsp+28h] [rbp-110h]
  __int64 v253; // [rsp+28h] [rbp-110h]
  __int64 v254; // [rsp+28h] [rbp-110h]
  __int64 v255; // [rsp+28h] [rbp-110h]
  __int64 v256; // [rsp+28h] [rbp-110h]
  QString *v257; // [rsp+30h] [rbp-108h]
  QString *v258; // [rsp+30h] [rbp-108h]
  QString *v259; // [rsp+30h] [rbp-108h]
  QString *v260; // [rsp+30h] [rbp-108h]
  QString *v261; // [rsp+30h] [rbp-108h]
  QString *v262; // [rsp+30h] [rbp-108h]
  QString *v263; // [rsp+30h] [rbp-108h]
  __int64 v264; // [rsp+40h] [rbp-F8h]
  __int64 v265; // [rsp+40h] [rbp-F8h]
  __int64 v266; // [rsp+40h] [rbp-F8h]
  __int64 v267; // [rsp+40h] [rbp-F8h]
  unsigned int v268; // [rsp+48h] [rbp-F0h]
  __int64 v269; // [rsp+48h] [rbp-F0h]
  QHashData *v270; // [rsp+58h] [rbp-E0h] BYREF
  char v271[8]; // [rsp+60h] [rbp-D8h] BYREF
  char v272[8]; // [rsp+68h] [rbp-D0h] BYREF
  char v273[8]; // [rsp+70h] [rbp-C8h] BYREF
  __int64 v274; // [rsp+78h] [rbp-C0h] BYREF
  _BYTE v275[16]; // [rsp+80h] [rbp-B8h] BYREF
  QtPrivate::RefCount *v276[2]; // [rsp+90h] [rbp-A8h] BYREF
  void *ptr; // [rsp+A0h] [rbp-98h] BYREF
  __m128i v278; // [rsp+A8h] [rbp-90h]
  char *v279; // [rsp+B8h] [rbp-80h]
  char v280[8]; // [rsp+C0h] [rbp-78h] BYREF
  _BYTE v281[16]; // [rsp+C8h] [rbp-70h] BYREF
  _BYTE v282[16]; // [rsp+D8h] [rbp-60h] BYREF
  _BYTE v283[80]; // [rsp+E8h] [rbp-50h] BYREF

  gatewayConfig::gatewayConfig((gatewayConfig *)v280);
  if ( *(_DWORD *)(*(_QWORD *)a2 + 4LL) )
  {
    v67 = gatewayConfig::parseFromJSon((gatewayConfig *)v280, a2);
    if ( !(_BYTE)v67 )
    {
      QJsonArray::~QJsonArray((QJsonArray *)v283);
      goto LABEL_88;
    }
  }
  else
  {
    QJsonDocument::operator=(v280, a1 + 272);
    QJsonObject::operator=(v281, a1 + 280);
    QJsonArray::operator=(v282, a1 + 296);
    QJsonArray::operator=(v283, a1 + 312);
  }
  ptr = (void *)2;
  v279 = "default";
  v278 = 0u;
  QMessageLogger::debug((QMessageLogger *)&v274);
  v3 = v274;
  if ( *(int *)(v274 + 40) > 1 )
    *(_DWORD *)(v274 + 72) |= 1u;
  *(_BYTE *)(v3 + 32) = 0;
  QString::QString((QString *)v276, "  Vx%1 ");
  QString::arg(v275, v276, a1, 16, 16, 48);
  v4 = QDebug::operator<<(&v274, v275);
  QDebug::operator<<(v4, "Gateway config parsed succesfully");
  QString::~QString(v275);
  QString::~QString(v276);
  QDebug::~QDebug((QDebug *)&v274);
  ptr = (void *)QJsonArray::operator[](v283, 0);
  v278.m128i_i64[0] = v5;
  QJsonValueRef::toObject((QJsonValueRef *)v276);
  QJsonObject::QJsonObject((QJsonObject *)v275);
  QJsonObject::operator=(v275, v276);
  QJsonObject::~QJsonObject((QJsonObject *)v276);
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)v271, (__int64)v275, v6);
  v7 = *(_QWORD *)(a1 + 328);
  v8 = (QMapNodeBase *)(v7 + 8);
  v249 = (QMapNodeBase *)(v7 + 8);
  if ( *(_QWORD *)(v7 + 16) )
  {
    Node = *(QMapNodeBase **)(v7 + 32);
    v10 = (QHashData *)&QHashData::shared_null;
    v247 = Node;
    v270 = (QHashData *)&QHashData::shared_null;
    if ( Node == v8 )
    {
      v11 = 0;
      v12 = (QHashData *)&QHashData::shared_null;
    }
    else
    {
      v11 = 0;
      do
      {
        Node = (QMapNodeBase *)QMapNodeBase::nextNode(Node);
        ++v11;
      }
      while ( v249 != Node );
      v12 = v270;
      v10 = v270;
    }
  }
  else
  {
    v10 = (QHashData *)&QHashData::shared_null;
    v247 = v8;
    v11 = 0;
    v270 = (QHashData *)&QHashData::shared_null;
    v12 = (QHashData *)&QHashData::shared_null;
  }
  v13 = v12;
  if ( *((_DWORD *)v10 + 4) > 1u )
  {
    v13 = (QHashData *)QHashData::detach_helper(
                         v12,
                         QHash<QString,QHashDummyValue>::duplicateNode,
                         QHash<QString,QHashDummyValue>::deleteNode2,
                         24,
                         8);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QHashData *)((char *)v270 + 16)) )
      QHashData::free_helper(v270);
    v270 = v13;
  }
  v14 = 1;
  if ( v11 > 0 )
    v14 = v11;
  QHashData::rehash(v13, -v14);
  for ( i = (__int64)v247; v249 != (QMapNodeBase *)i; v247 = (QMapNodeBase *)i )
  {
    v257 = (QString *)(i + 24);
    v16 = v270;
    if ( *((_DWORD *)v270 + 4) > 1u )
    {
      v16 = (QHashData *)QHashData::detach_helper(
                           v270,
                           QHash<QString,QHashDummyValue>::duplicateNode,
                           QHash<QString,QHashDummyValue>::deleteNode2,
                           24,
                           8);
      if ( !(unsigned __int8)QtPrivate::RefCount::deref((QHashData *)((char *)v270 + 16)) )
        QHashData::free_helper(v270);
      v270 = v16;
    }
    v268 = *((_DWORD *)v16 + 8);
    v17 = qHash(v257, *((_DWORD *)v16 + 9));
    v18 = v268;
    v19 = v17;
    if ( !v268 )
    {
      v21 = &v270;
      goto LABEL_29;
    }
    v20 = v17 % v268;
    v21 = (QHashData **)(*((_QWORD *)v16 + 1) + 8 * v20);
    v22 = *v21;
    if ( *v21 != v16 )
    {
      while ( 1 )
      {
        if ( v19 == *((_DWORD *)v22 + 2) )
        {
          v23 = operator==(v257, (char *)v22 + 16, v20, v18);
          v16 = v270;
          if ( v23 )
          {
            if ( v270 != *v21 )
              goto LABEL_23;
LABEL_29:
            LODWORD(v18) = *((_DWORD *)v16 + 8);
            break;
          }
          v22 = *v21;
        }
        v21 = (QHashData **)v22;
        v22 = *(QHashData **)v22;
        if ( v22 == v16 )
          goto LABEL_29;
      }
    }
    if ( *((_DWORD *)v16 + 5) >= (int)v18 )
    {
      QHashData::rehash(v16, *((__int16 *)v16 + 15) + 1);
      v30 = QHash<QString,QHashDummyValue>::findNode(&v270, v257, v19);
      v16 = v270;
      v21 = (QHashData **)v30;
    }
    v27 = QHashData::allocateNode(v16, 8);
    v28 = *v21;
    *(_DWORD *)(v27 + 8) = v19;
    *(_QWORD *)v27 = v28;
    v29 = *((QtPrivate::RefCount **)v247 + 3);
    *(_QWORD *)(v27 + 16) = v29;
    QtPrivate::RefCount::ref(v29);
    *v21 = (QHashData *)v27;
    ++*((_DWORD *)v270 + 5);
LABEL_23:
    i = QMapNodeBase::nextNode(v247);
  }
  v24 = 0;
  v25 = *(_QWORD *)(*(_QWORD *)(a1 + 328) + 16LL);
  if ( v25 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
        v26 = v25 + 24;
        if ( (unsigned __int8)operator<(v25 + 24, v271) )
          break;
        if ( !*(_QWORD *)(v25 + 8) )
          goto LABEL_40;
        v24 = v25;
        v25 = *(_QWORD *)(v25 + 8);
      }
      if ( !*(_QWORD *)(v25 + 16) )
        break;
      v25 = *(_QWORD *)(v25 + 16);
    }
    if ( v24 )
    {
      v26 = v24 + 24;
LABEL_40:
      if ( !(unsigned __int8)operator<(v271, v26) )
      {
        if ( !*((_DWORD *)v270 + 5) )
          goto LABEL_47;
        v232 = v270;
        if ( *((_DWORD *)v270 + 4) > 1u )
        {
          v232 = (QHashData *)QHashData::detach_helper(
                                v270,
                                QHash<QString,QHashDummyValue>::duplicateNode,
                                QHash<QString,QHashDummyValue>::deleteNode2,
                                24,
                                8);
          if ( !(unsigned __int8)QtPrivate::RefCount::deref((QHashData *)((char *)v270 + 16)) )
            QHashData::free_helper(v270);
          v233 = *((_DWORD *)v232 + 8);
          v270 = v232;
          if ( !v233 )
          {
LABEL_47:
            v35 = *(_QWORD *)QMap<QString,dynamicTunnel *>::operator[](a1 + 328, v271);
            QJsonObject::QJsonObject((QJsonObject *)&ptr, (const QJsonObject *)v275);
            QJsonObject::operator=(v35 + 144, &ptr);
            QJsonObject::~QJsonObject((QJsonObject *)&ptr);
            QNetworkCookie::QNetworkCookie((QNetworkCookie *)&ptr, (const QNetworkCookie *)(a1 + 256));
            dynamicTunnel::restart(v35, &ptr);
            QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&ptr);
            goto LABEL_48;
          }
        }
        else
        {
          v233 = *((_DWORD *)v270 + 8);
          if ( !v233 )
            goto LABEL_47;
        }
        v235 = qHash((const QString *)v271, *((_DWORD *)v232 + 9));
        v236 = v235 % v233;
        v237 = (QHashData **)(*((_QWORD *)v232 + 1) + 8 * v236);
        v238 = *v237;
        if ( v232 == *v237 )
          goto LABEL_47;
        while ( 1 )
        {
          if ( v235 == *((_DWORD *)v238 + 2) )
          {
            if ( (unsigned __int8)operator==(v271, (char *)v238 + 16, v236, v234) )
            {
              v240 = *v237;
              v241 = v270;
              if ( v270 != *v237 )
              {
                while ( 1 )
                {
                  v242 = *(QHashData **)v240;
                  v243 = 0;
                  if ( *(QHashData **)v240 != v241 )
                  {
                    v244 = operator==((char *)v242 + 16, (char *)v240 + 16, v236, v234);
                    v240 = *v237;
                    v243 = v244;
                  }
                  QString::~QString((char *)v240 + 16);
                  QHashData::freeNode(v270, v240);
                  *v237 = v242;
                  v241 = v270;
                  v245 = *((_DWORD *)v270 + 5) - 1;
                  *((_DWORD *)v270 + 5) = v245;
                  if ( !v243 )
                    break;
                  v240 = *v237;
                }
                if ( v245 <= *((int *)v241 + 8) >> 3 )
                {
                  v246 = *((__int16 *)v241 + 14);
                  if ( *((_WORD *)v241 + 15) > *((_WORD *)v241 + 14) )
                  {
                    if ( *((__int16 *)v241 + 15) - 2 >= v246 )
                      v246 = *((__int16 *)v241 + 15) - 2;
                    QHashData::rehash(v241, v246);
                  }
                }
              }
              goto LABEL_47;
            }
            v232 = v270;
            v238 = *v237;
          }
          v237 = (QHashData **)v238;
          v238 = *(QHashData **)v238;
          if ( v238 == v232 )
            goto LABEL_47;
        }
      }
    }
  }
  QSslConfiguration::QSslConfiguration((QSslConfiguration *)&v274, (const QSslConfiguration *)(a1 + 112));
  QJsonObject::QJsonObject((QJsonObject *)&ptr, (const QJsonObject *)v275);
  gatewayConfig::getGatewayAddresses((gatewayConfig *)v276);
  v31 = operator new(0x158u);
  dynamicTunnel::dynamicTunnel(v31, &v274, &ptr, v276, *(_QWORD *)(a1 + 64), a1);
  QHash<QHostAddress,QHashDummyValue>::~QHash(v276);
  QJsonObject::~QJsonObject((QJsonObject *)&ptr);
  QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v274);
  if ( *(_BYTE *)(a1 + 200)
    || *(_QWORD *)(a1 + 336)
    && (QSslCertificate::digest((QCryptographicHash *)&ptr),
        v239 = QList<QByteArray>::contains_impl(a1 + 208, &ptr),
        QByteArray::~QByteArray(&ptr),
        v239) )
  {
    *(_BYTE *)(v31 + 240) = 1;
  }
  *(_DWORD *)(v31 + 244) = *(_DWORD *)(a1 + 216);
  *(_QWORD *)(v31 + 248) = *(_QWORD *)(a1 + 228);
  *(_WORD *)(v31 + 264) = *(_WORD *)(a1 + 236);
  *(_BYTE *)(v31 + 268) = *(_BYTE *)(a1 + 238);
  QList<QString>::QList(v276, a1 + 72);
  if ( *(QtPrivate::RefCount **)(v31 + 176) != v276[0] )
  {
    QList<QString>::QList(&ptr, v276);
    v32 = *(void **)(v31 + 176);
    *(_QWORD *)(v31 + 176) = ptr;
    ptr = v32;
    QList<QString>::~QList(&ptr);
  }
  QList<QString>::~QList(v276);
  ptr = *(void **)(a1 + 80);
  QtPrivate::RefCount::ref((QtPrivate::RefCount *)ptr);
  QString::operator=(v31 + 184);
  QString::~QString(&ptr);
  QObject::connect(v272, v31, "2stateChanged()", a1, "1onTunnelStatusChanged()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v272);
  QObject::connect(v273, v31, "2destroyed(QObject*)", a1, "1onTunnelDeleted()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v273);
  QObject::connect(&v274, v31, "2openWebPage(QUrl)", a1, "1onTunnelOpenWebPage(QUrl)", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v274);
  QObject::connect(v276, v31, "2startCommand(QString)", a1, "1onTunnelStartCommand(QString)", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v276);
  v33 = *(void (__fastcall **)(__int64, void **))(*(_QWORD *)v31 + 120LL);
  QNetworkCookie::QNetworkCookie((QNetworkCookie *)&ptr, (const QNetworkCookie *)(a1 + 256));
  v33(v31, &ptr);
  QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&ptr);
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)&ptr, (__int64)v275, v34);
  *(_QWORD *)QMap<QString,dynamicTunnel *>::operator[](a1 + 328, &ptr) = v31;
  QString::~QString(&ptr);
LABEL_48:
  ptr = v270;
  QtPrivate::RefCount::ref((QHashData *)((char *)v270 + 16));
  v36 = (unsigned int *)ptr;
  if ( (*((_BYTE *)ptr + 40) & 1) == 0 && *((_DWORD *)ptr + 4) > 1u )
  {
    v36 = (unsigned int *)QHashData::detach_helper(
                            ptr,
                            QHash<QString,QHashDummyValue>::duplicateNode,
                            QHash<QString,QHashDummyValue>::deleteNode2,
                            24,
                            8);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)((char *)ptr + 16)) )
      QHashData::free_helper(ptr);
    ptr = v36;
  }
  v37 = v36[8];
  v38 = *((__int64 **)v36 + 1);
  if ( (_DWORD)v37 )
  {
    v39 = &v38[v37];
    do
    {
      v40 = *v38;
      if ( (unsigned int *)*v38 != v36 )
        break;
      ++v38;
    }
    while ( v38 != v39 );
  }
  else
  {
    v40 = (__int64)v36;
  }
  LODWORD(v279) = 1;
  v278 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v40, (__m128i)(unsigned __int64)v36);
  if ( v36 == (unsigned int *)v40 )
    goto LABEL_80;
  do
  {
    v276[0] = *(QtPrivate::RefCount **)(v40 + 16);
    v41 = v276[0];
    QtPrivate::RefCount::ref(v276[0]);
    if ( !(_DWORD)v279 )
      goto LABEL_78;
    v42 = *(_QWORD **)(a1 + 328);
    if ( *(_DWORD *)v42 > 1u )
    {
      Data = QMapDataBase::createData(v41);
      v80 = *(_QWORD *)(a1 + 328);
      v81 = (QMapDataBase *)Data;
      v82 = *(_QWORD *)(v80 + 16);
      if ( v82 )
      {
        v83 = (unsigned __int64 *)QMapNode<QString,dynamicTunnel *>::copy(v82, Data);
        *((_QWORD *)v81 + 2) = v83;
        *v83 = ((unsigned __int64)v81 + 8) | *v83 & 3;
        v80 = *(_QWORD *)(a1 + 328);
      }
      if ( *(_DWORD *)v80 )
      {
        if ( *(_DWORD *)v80 == -1 || _InterlockedSub((volatile signed __int32 *)v80, 1u) )
          goto LABEL_118;
        v80 = *(_QWORD *)(a1 + 328);
      }
      QMapData<QString,dynamicTunnel *>::destroy((QMapDataBase *)v80);
LABEL_118:
      *(_QWORD *)(a1 + 328) = v81;
      v41 = v81;
      QMapDataBase::recalcMostLeftNode(v81);
      v42 = *(_QWORD **)(a1 + 328);
    }
    v43 = (_QWORD *)v42[2];
    v44 = nullptr;
    if ( !v43 )
      goto LABEL_100;
    while ( 1 )
    {
      v45 = v43 + 3;
      v41 = (QMapDataBase *)(v43 + 3);
      v46 = operator<(v43 + 3, v276);
      v47 = (_QWORD *)v43[1];
      if ( v46 )
        break;
      if ( !v47 )
        goto LABEL_66;
      v44 = v43;
LABEL_60:
      v43 = v47;
    }
    if ( v43[2] )
    {
      v47 = (_QWORD *)v43[2];
      goto LABEL_60;
    }
    if ( !v44 )
      goto LABEL_99;
    v43 = v44;
    v45 = v44 + 3;
LABEL_66:
    v41 = (QMapDataBase *)v276;
    if ( !(unsigned __int8)operator<(v276, v45) )
    {
      v49 = (QObject *)v43[4];
      goto LABEL_68;
    }
LABEL_99:
    v42 = *(_QWORD **)(a1 + 328);
LABEL_100:
    if ( *(_DWORD *)v42 <= 1u )
    {
      v71 = (QMapNodeBase *)v42[2];
      v72 = (QMapDataBase *)v42;
      if ( v71 )
        goto LABEL_102;
LABEL_520:
      v71 = (QMapNodeBase *)(v42 + 1);
      v76 = 1;
      goto LABEL_111;
    }
    v228 = QMapDataBase::createData(v41);
    v229 = *(QtPrivate::RefCount **)(a1 + 328);
    v230 = (QMapDataBase *)v228;
    if ( *((_QWORD *)v229 + 2) )
    {
      v231 = (unsigned __int64 *)QMapNode<QString,dynamicTunnel *>::copy(*((_QWORD *)v229 + 2), v228);
      *((_QWORD *)v230 + 2) = v231;
      *v231 = ((unsigned __int64)v230 + 8) | *v231 & 3;
      v229 = *(QtPrivate::RefCount **)(a1 + 328);
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref(v229) )
      QMapData<QString,dynamicTunnel *>::destroy(*(QMapDataBase **)(a1 + 328));
    *(_QWORD *)(a1 + 328) = v230;
    QMapDataBase::recalcMostLeftNode(v230);
    v42 = *(_QWORD **)(a1 + 328);
    v71 = (QMapNodeBase *)v42[2];
    v72 = (QMapDataBase *)v42;
    if ( !v71 )
      goto LABEL_520;
LABEL_102:
    v73 = nullptr;
    while ( 2 )
    {
      v75 = operator<((char *)v71 + 24, v276);
      v74 = *((QMapNodeBase **)v71 + 1);
      if ( !v75 )
      {
        v73 = v71;
        if ( !v74 )
        {
          v76 = 1;
          goto LABEL_109;
        }
        goto LABEL_105;
      }
      if ( *((_QWORD *)v71 + 2) )
      {
        v74 = *((QMapNodeBase **)v71 + 2);
LABEL_105:
        v71 = v74;
        continue;
      }
      break;
    }
    v76 = 0;
    if ( !v73 )
      goto LABEL_110;
LABEL_109:
    if ( !(unsigned __int8)operator<(v276, (char *)v73 + 24) )
      goto LABEL_112;
LABEL_110:
    v72 = *(QMapDataBase **)(a1 + 328);
LABEL_111:
    v77 = QMapDataBase::createNode(v72, 40, 8, v71, v76);
    v78 = v276[0];
    v73 = (QMapNodeBase *)v77;
    *(QtPrivate::RefCount **)(v77 + 24) = v276[0];
    QtPrivate::RefCount::ref(v78);
LABEL_112:
    *((_QWORD *)v73 + 4) = 0;
    v49 = nullptr;
LABEL_68:
    v50 = nullptr;
    QObject::disconnect(v49, nullptr, nullptr, nullptr, v48);
    v51 = v49;
    (*(void (__fastcall **)(QObject *))(*(_QWORD *)v49 + 136LL))(v49);
    v52 = *(_QWORD *)(a1 + 328);
    if ( *(_DWORD *)v52 > 1u )
    {
      v84 = QMapDataBase::createData(v51);
      v85 = *(_QWORD *)(a1 + 328);
      v248 = (QMapNodeBase *)v84;
      v86 = v84;
      v87 = *(_QWORD *)(v85 + 16);
      if ( v87 )
      {
        v50 = (QMapNodeBase *)v84;
        v88 = (__int64 *)QMapNode<QString,dynamicTunnel *>::copy(v87, v84);
        *(_QWORD *)(v86 + 16) = v88;
        *v88 = (v86 + 8) | *v88 & 3;
        v85 = *(_QWORD *)(a1 + 328);
      }
      if ( *(_DWORD *)v85 )
      {
        if ( *(_DWORD *)v85 == -1 || _InterlockedSub((volatile signed __int32 *)v85, 1u) )
          goto LABEL_124;
        v85 = *(_QWORD *)(a1 + 328);
      }
      v89 = *(_QWORD *)(v85 + 16);
      v250 = v89;
      if ( v89 )
      {
        v90 = *(_QWORD *)(v85 + 16);
        QString::~QString((void *)(v89 + 24));
        v91 = *(_QWORD **)(v90 + 8);
        v258 = (QString *)v91;
        if ( v91 )
        {
          QString::~QString(v91 + 3);
          v92 = v91[1];
          v264 = v92;
          if ( v92 )
          {
            QString::~QString((void *)(v92 + 24));
            v93 = *(_QWORD **)(v92 + 8);
            if ( v93 )
            {
              QString::~QString(v93 + 3);
              v94 = (_QWORD *)v93[1];
              if ( v94 )
              {
                QString::~QString(v94 + 3);
                v95 = (_QWORD *)v94[1];
                if ( v95 )
                {
                  QString::~QString(v95 + 3);
                  v96 = v95[1];
                  if ( v96 )
                  {
                    v269 = v95[1];
                    QString::~QString((void *)(v96 + 24));
                    v97 = v269;
                    if ( *(_QWORD *)(v269 + 8) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v97 = v269;
                    }
                    if ( *(_QWORD *)(v97 + 16) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v98 = (_QWORD *)v95[2];
                  if ( v98 )
                  {
                    QString::~QString(v98 + 3);
                    if ( v98[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v98[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v99 = (_QWORD *)v94[2];
                if ( v99 )
                {
                  QString::~QString(v99 + 3);
                  v100 = (_QWORD *)v99[1];
                  if ( v100 )
                  {
                    QString::~QString(v100 + 3);
                    if ( v100[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v100[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v101 = (_QWORD *)v99[2];
                  if ( v101 )
                  {
                    QString::~QString(v101 + 3);
                    if ( v101[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v101[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
              v102 = (_QWORD *)v93[2];
              if ( v102 )
              {
                QString::~QString(v102 + 3);
                v103 = (_QWORD *)v102[1];
                if ( v103 )
                {
                  QString::~QString(v103 + 3);
                  v104 = (_QWORD *)v103[1];
                  if ( v104 )
                  {
                    QString::~QString(v104 + 3);
                    if ( v104[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v104[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v105 = (_QWORD *)v103[2];
                  if ( v105 )
                  {
                    QString::~QString(v105 + 3);
                    if ( v105[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v105[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v106 = (_QWORD *)v102[2];
                if ( v106 )
                {
                  QString::~QString(v106 + 3);
                  v107 = (_QWORD *)v106[1];
                  if ( v107 )
                  {
                    QString::~QString(v107 + 3);
                    if ( v107[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v107[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v108 = (_QWORD *)v106[2];
                  if ( v108 )
                  {
                    QString::~QString(v108 + 3);
                    if ( v108[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v108[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
            }
            v109 = *(_QWORD **)(v264 + 16);
            if ( v109 )
            {
              QString::~QString(v109 + 3);
              v110 = (_QWORD *)v109[1];
              if ( v110 )
              {
                QString::~QString(v110 + 3);
                v111 = (_QWORD *)v110[1];
                if ( v111 )
                {
                  QString::~QString(v111 + 3);
                  v112 = v111[1];
                  if ( v112 )
                  {
                    v265 = v111[1];
                    QString::~QString((void *)(v112 + 24));
                    v113 = v265;
                    if ( *(_QWORD *)(v265 + 8) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v113 = v265;
                    }
                    if ( *(_QWORD *)(v113 + 16) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v114 = (_QWORD *)v111[2];
                  if ( v114 )
                  {
                    QString::~QString(v114 + 3);
                    if ( v114[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v114[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v115 = (_QWORD *)v110[2];
                if ( v115 )
                {
                  QString::~QString(v115 + 3);
                  v116 = (_QWORD *)v115[1];
                  if ( v116 )
                  {
                    QString::~QString(v116 + 3);
                    if ( v116[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v116[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v117 = (_QWORD *)v115[2];
                  if ( v117 )
                  {
                    QString::~QString(v117 + 3);
                    if ( v117[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v117[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
              v118 = (_QWORD *)v109[2];
              if ( v118 )
              {
                QString::~QString(v118 + 3);
                v119 = (_QWORD *)v118[1];
                if ( v119 )
                {
                  QString::~QString(v119 + 3);
                  v120 = (_QWORD *)v119[1];
                  if ( v120 )
                  {
                    QString::~QString(v120 + 3);
                    if ( v120[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v120[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v121 = (_QWORD *)v119[2];
                  if ( v121 )
                  {
                    QString::~QString(v121 + 3);
                    if ( v121[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v121[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v122 = (_QWORD *)v118[2];
                if ( v122 )
                {
                  QString::~QString(v122 + 3);
                  v123 = (_QWORD *)v122[1];
                  if ( v123 )
                  {
                    QString::~QString(v123 + 3);
                    if ( v123[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v123[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v124 = (_QWORD *)v122[2];
                  if ( v124 )
                  {
                    QString::~QString(v124 + 3);
                    if ( v124[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v124[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
            }
          }
          v125 = *((_QWORD **)v258 + 2);
          v259 = (QString *)v125;
          if ( v125 )
          {
            QString::~QString(v125 + 3);
            v126 = (_QWORD *)v125[1];
            if ( v126 )
            {
              QString::~QString(v126 + 3);
              v127 = (_QWORD *)v126[1];
              if ( v127 )
              {
                QString::~QString(v127 + 3);
                v128 = (_QWORD *)v127[1];
                if ( v128 )
                {
                  QString::~QString(v128 + 3);
                  v129 = v128[1];
                  if ( v129 )
                  {
                    v266 = v128[1];
                    QString::~QString((void *)(v129 + 24));
                    v130 = v266;
                    if ( *(_QWORD *)(v266 + 8) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v130 = v266;
                    }
                    if ( *(_QWORD *)(v130 + 16) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v131 = (_QWORD *)v128[2];
                  if ( v131 )
                  {
                    QString::~QString(v131 + 3);
                    if ( v131[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v131[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v132 = (_QWORD *)v127[2];
                if ( v132 )
                {
                  QString::~QString(v132 + 3);
                  v133 = (_QWORD *)v132[1];
                  if ( v133 )
                  {
                    QString::~QString(v133 + 3);
                    if ( v133[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v133[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v134 = (_QWORD *)v132[2];
                  if ( v134 )
                  {
                    QString::~QString(v134 + 3);
                    if ( v134[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v134[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
              v135 = (_QWORD *)v126[2];
              if ( v135 )
              {
                QString::~QString(v135 + 3);
                v136 = (_QWORD *)v135[1];
                if ( v136 )
                {
                  QString::~QString(v136 + 3);
                  v137 = (_QWORD *)v136[1];
                  if ( v137 )
                  {
                    QString::~QString(v137 + 3);
                    if ( v137[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v137[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v138 = (_QWORD *)v136[2];
                  if ( v138 )
                  {
                    QString::~QString(v138 + 3);
                    if ( v138[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v138[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v139 = (_QWORD *)v135[2];
                if ( v139 )
                {
                  QString::~QString(v139 + 3);
                  v140 = (_QWORD *)v139[1];
                  if ( v140 )
                  {
                    QString::~QString(v140 + 3);
                    if ( v140[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v140[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v141 = (_QWORD *)v139[2];
                  if ( v141 )
                  {
                    QString::~QString(v141 + 3);
                    if ( v141[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v141[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
            }
            v142 = *((_QWORD **)v259 + 2);
            if ( v142 )
            {
              QString::~QString(v142 + 3);
              v143 = (_QWORD *)v142[1];
              if ( v143 )
              {
                QString::~QString(v143 + 3);
                v144 = (_QWORD *)v143[1];
                if ( v144 )
                {
                  QString::~QString(v144 + 3);
                  v145 = v144[1];
                  if ( v145 )
                  {
                    v260 = (QString *)v144[1];
                    QString::~QString((void *)(v145 + 24));
                    v146 = v260;
                    if ( *((_QWORD *)v260 + 1) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v146 = v260;
                    }
                    if ( *((_QWORD *)v146 + 2) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v147 = (_QWORD *)v144[2];
                  if ( v147 )
                  {
                    QString::~QString(v147 + 3);
                    if ( v147[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v147[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v148 = (_QWORD *)v143[2];
                if ( v148 )
                {
                  QString::~QString(v148 + 3);
                  v149 = (_QWORD *)v148[1];
                  if ( v149 )
                  {
                    QString::~QString(v149 + 3);
                    if ( v149[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v149[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v150 = (_QWORD *)v148[2];
                  if ( v150 )
                  {
                    QString::~QString(v150 + 3);
                    if ( v150[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v150[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
              v151 = (_QWORD *)v142[2];
              if ( v151 )
              {
                QString::~QString(v151 + 3);
                v152 = (_QWORD *)v151[1];
                if ( v152 )
                {
                  QString::~QString(v152 + 3);
                  v153 = (_QWORD *)v152[1];
                  if ( v153 )
                  {
                    QString::~QString(v153 + 3);
                    if ( v153[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v153[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v154 = (_QWORD *)v152[2];
                  if ( v154 )
                  {
                    QString::~QString(v154 + 3);
                    if ( v154[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v154[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v155 = (_QWORD *)v151[2];
                if ( v155 )
                {
                  QString::~QString(v155 + 3);
                  v156 = (_QWORD *)v155[1];
                  if ( v156 )
                  {
                    QString::~QString(v156 + 3);
                    if ( v156[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v156[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v157 = (_QWORD *)v155[2];
                  if ( v157 )
                  {
                    QString::~QString(v157 + 3);
                    if ( v157[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v157[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
            }
          }
        }
        v158 = *(_QWORD *)(v250 + 16);
        v251 = v158;
        if ( v158 )
        {
          QString::~QString((void *)(v158 + 24));
          v159 = *(_QWORD **)(v158 + 8);
          v261 = (QString *)v159;
          if ( v159 )
          {
            QString::~QString(v159 + 3);
            v160 = (_QWORD *)v159[1];
            if ( v160 )
            {
              QString::~QString(v160 + 3);
              v161 = (_QWORD *)v160[1];
              if ( v161 )
              {
                QString::~QString(v161 + 3);
                v162 = (_QWORD *)v161[1];
                if ( v162 )
                {
                  QString::~QString(v162 + 3);
                  v163 = v162[1];
                  if ( v163 )
                  {
                    v267 = v162[1];
                    QString::~QString((void *)(v163 + 24));
                    v164 = v267;
                    if ( *(_QWORD *)(v267 + 8) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v164 = v267;
                    }
                    if ( *(_QWORD *)(v164 + 16) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v165 = (_QWORD *)v162[2];
                  if ( v165 )
                  {
                    QString::~QString(v165 + 3);
                    if ( v165[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v165[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v166 = (_QWORD *)v161[2];
                if ( v166 )
                {
                  QString::~QString(v166 + 3);
                  v167 = (_QWORD *)v166[1];
                  if ( v167 )
                  {
                    QString::~QString(v167 + 3);
                    if ( v167[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v167[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v168 = (_QWORD *)v166[2];
                  if ( v168 )
                  {
                    QString::~QString(v168 + 3);
                    if ( v168[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v168[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
              v169 = (_QWORD *)v160[2];
              if ( v169 )
              {
                QString::~QString(v169 + 3);
                v170 = (_QWORD *)v169[1];
                if ( v170 )
                {
                  QString::~QString(v170 + 3);
                  v171 = (_QWORD *)v170[1];
                  if ( v171 )
                  {
                    QString::~QString(v171 + 3);
                    if ( v171[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v171[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v172 = (_QWORD *)v170[2];
                  if ( v172 )
                  {
                    QString::~QString(v172 + 3);
                    if ( v172[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v172[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v173 = (_QWORD *)v169[2];
                if ( v173 )
                {
                  QString::~QString(v173 + 3);
                  v174 = (_QWORD *)v173[1];
                  if ( v174 )
                  {
                    QString::~QString(v174 + 3);
                    if ( v174[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v174[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v175 = (_QWORD *)v173[2];
                  if ( v175 )
                  {
                    QString::~QString(v175 + 3);
                    if ( v175[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v175[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
            }
            v176 = *((_QWORD **)v261 + 2);
            if ( v176 )
            {
              QString::~QString(v176 + 3);
              v177 = (_QWORD *)v176[1];
              if ( v177 )
              {
                QString::~QString(v177 + 3);
                v178 = (_QWORD *)v177[1];
                if ( v178 )
                {
                  QString::~QString(v178 + 3);
                  v179 = v178[1];
                  if ( v179 )
                  {
                    v262 = (QString *)v178[1];
                    QString::~QString((void *)(v179 + 24));
                    v180 = v262;
                    if ( *((_QWORD *)v262 + 1) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v180 = v262;
                    }
                    if ( *((_QWORD *)v180 + 2) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v181 = (_QWORD *)v178[2];
                  if ( v181 )
                  {
                    QString::~QString(v181 + 3);
                    if ( v181[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v181[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v182 = (_QWORD *)v177[2];
                if ( v182 )
                {
                  QString::~QString(v182 + 3);
                  v183 = (_QWORD *)v182[1];
                  if ( v183 )
                  {
                    QString::~QString(v183 + 3);
                    if ( v183[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v183[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v184 = (_QWORD *)v182[2];
                  if ( v184 )
                  {
                    QString::~QString(v184 + 3);
                    if ( v184[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v184[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
              v185 = (_QWORD *)v176[2];
              if ( v185 )
              {
                QString::~QString(v185 + 3);
                v186 = (_QWORD *)v185[1];
                if ( v186 )
                {
                  QString::~QString(v186 + 3);
                  v187 = (_QWORD *)v186[1];
                  if ( v187 )
                  {
                    QString::~QString(v187 + 3);
                    if ( v187[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v187[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v188 = (_QWORD *)v186[2];
                  if ( v188 )
                  {
                    QString::~QString(v188 + 3);
                    if ( v188[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v188[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v189 = (_QWORD *)v185[2];
                if ( v189 )
                {
                  QString::~QString(v189 + 3);
                  v190 = (_QWORD *)v189[1];
                  if ( v190 )
                  {
                    QString::~QString(v190 + 3);
                    if ( v190[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v190[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v191 = (_QWORD *)v189[2];
                  if ( v191 )
                  {
                    QString::~QString(v191 + 3);
                    if ( v191[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v191[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
            }
          }
          v192 = *(_QWORD **)(v251 + 16);
          if ( v192 )
          {
            QString::~QString(v192 + 3);
            v193 = (_QWORD *)v192[1];
            if ( v193 )
            {
              QString::~QString(v193 + 3);
              v194 = (_QWORD *)v193[1];
              if ( v194 )
              {
                QString::~QString(v194 + 3);
                v195 = v194[1];
                if ( v195 )
                {
                  v252 = v194[1];
                  QString::~QString((void *)(v195 + 24));
                  v196 = *(_QWORD *)(v252 + 8);
                  if ( v196 )
                  {
                    v263 = *(QString **)(v252 + 8);
                    QString::~QString((void *)(v196 + 24));
                    v197 = v263;
                    if ( *((_QWORD *)v263 + 1) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v197 = v263;
                    }
                    if ( *((_QWORD *)v197 + 2) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v198 = *(_QWORD *)(v252 + 16);
                  if ( v198 )
                  {
                    v253 = *(_QWORD *)(v252 + 16);
                    QString::~QString((void *)(v198 + 24));
                    v199 = v253;
                    if ( *(_QWORD *)(v253 + 8) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v199 = v253;
                    }
                    if ( *(_QWORD *)(v199 + 16) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v200 = (_QWORD *)v194[2];
                if ( v200 )
                {
                  QString::~QString(v200 + 3);
                  v201 = v200[1];
                  if ( v201 )
                  {
                    v254 = v200[1];
                    QString::~QString((void *)(v201 + 24));
                    v202 = v254;
                    if ( *(_QWORD *)(v254 + 8) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v202 = v254;
                    }
                    if ( *(_QWORD *)(v202 + 16) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v203 = (_QWORD *)v200[2];
                  if ( v203 )
                  {
                    QString::~QString(v203 + 3);
                    if ( v203[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v203[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
              v204 = (_QWORD *)v193[2];
              if ( v204 )
              {
                QString::~QString(v204 + 3);
                v205 = (_QWORD *)v204[1];
                if ( v205 )
                {
                  QString::~QString(v205 + 3);
                  v206 = v205[1];
                  if ( v206 )
                  {
                    v255 = v205[1];
                    QString::~QString((void *)(v206 + 24));
                    v207 = v255;
                    if ( *(_QWORD *)(v255 + 8) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v207 = v255;
                    }
                    if ( *(_QWORD *)(v207 + 16) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v208 = (_QWORD *)v205[2];
                  if ( v208 )
                  {
                    QString::~QString(v208 + 3);
                    if ( v208[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v208[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v209 = (_QWORD *)v204[2];
                if ( v209 )
                {
                  QString::~QString(v209 + 3);
                  v210 = (_QWORD *)v209[1];
                  if ( v210 )
                  {
                    QString::~QString(v210 + 3);
                    if ( v210[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v210[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v211 = (_QWORD *)v209[2];
                  if ( v211 )
                  {
                    QString::~QString(v211 + 3);
                    if ( v211[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v211[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
            }
            v212 = (_QWORD *)v192[2];
            if ( v212 )
            {
              QString::~QString(v212 + 3);
              v213 = (_QWORD *)v212[1];
              if ( v213 )
              {
                QString::~QString(v213 + 3);
                v214 = (_QWORD *)v213[1];
                if ( v214 )
                {
                  QString::~QString(v214 + 3);
                  v215 = v214[1];
                  if ( v215 )
                  {
                    v256 = v214[1];
                    QString::~QString((void *)(v215 + 24));
                    v216 = v256;
                    if ( *(_QWORD *)(v256 + 8) )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                      v216 = v256;
                    }
                    if ( *(_QWORD *)(v216 + 16) )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v217 = (_QWORD *)v214[2];
                  if ( v217 )
                  {
                    QString::~QString(v217 + 3);
                    if ( v217[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v217[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v218 = (_QWORD *)v213[2];
                if ( v218 )
                {
                  QString::~QString(v218 + 3);
                  v219 = (_QWORD *)v218[1];
                  if ( v219 )
                  {
                    QString::~QString(v219 + 3);
                    if ( v219[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v219[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v220 = (_QWORD *)v218[2];
                  if ( v220 )
                  {
                    QString::~QString(v220 + 3);
                    if ( v220[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v220[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
              v221 = (_QWORD *)v212[2];
              if ( v221 )
              {
                QString::~QString(v221 + 3);
                v222 = (_QWORD *)v221[1];
                if ( v222 )
                {
                  QString::~QString(v222 + 3);
                  v223 = (_QWORD *)v222[1];
                  if ( v223 )
                  {
                    QString::~QString(v223 + 3);
                    if ( v223[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v223[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v224 = (_QWORD *)v222[2];
                  if ( v224 )
                  {
                    QString::~QString(v224 + 3);
                    if ( v224[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v224[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
                v225 = (_QWORD *)v221[2];
                if ( v225 )
                {
                  QString::~QString(v225 + 3);
                  v226 = (_QWORD *)v225[1];
                  if ( v226 )
                  {
                    QString::~QString(v226 + 3);
                    if ( v226[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v226[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                  v227 = (_QWORD *)v225[2];
                  if ( v227 )
                  {
                    QString::~QString(v227 + 3);
                    if ( v227[1] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                    if ( v227[2] )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree();
                  }
                }
              }
            }
          }
        }
        v50 = *(QMapNodeBase **)(v85 + 16);
        QMapDataBase::freeTree((QMapDataBase *)v85, v50, 8);
      }
      QMapDataBase::freeData((QMapDataBase *)v85, v50);
LABEL_124:
      *(_QWORD *)(a1 + 328) = v248;
      QMapDataBase::recalcMostLeftNode(v248);
LABEL_96:
      v52 = *(_QWORD *)(a1 + 328);
    }
    v53 = *(QMapNodeBase **)(v52 + 16);
    v54 = nullptr;
    if ( !v53 )
      goto LABEL_77;
    while ( 2 )
    {
      v55 = (_QWORD *)((char *)v53 + 24);
      v56 = operator<((char *)v53 + 24, v276);
      v57 = *((QMapNodeBase **)v53 + 1);
      if ( !v56 )
      {
        if ( !v57 )
          goto LABEL_91;
        v54 = v53;
        goto LABEL_73;
      }
      if ( *((_QWORD *)v53 + 2) )
      {
        v57 = *((QMapNodeBase **)v53 + 2);
LABEL_73:
        v53 = v57;
        continue;
      }
      break;
    }
    if ( !v54 )
      goto LABEL_77;
    v53 = v54;
    v55 = (_QWORD *)((char *)v54 + 24);
LABEL_91:
    if ( !(unsigned __int8)operator<(v276, v55) )
    {
      v69 = *((volatile signed __int32 **)v53 + 3);
      v70 = *(QMapDataBase **)(a1 + 328);
      if ( *v69 )
      {
        if ( *v69 == -1 || _InterlockedSub(v69, 1u) )
        {
LABEL_95:
          QMapDataBase::freeNodeAndRebalance(v70, v53);
          goto LABEL_96;
        }
        v69 = *((volatile signed __int32 **)v53 + 3);
      }
      QArrayData::deallocate(v69, 2, 8);
      goto LABEL_95;
    }
LABEL_77:
    LODWORD(v279) = 0;
LABEL_78:
    QString::~QString(v276);
    v40 = QHashData::nextNode(v278.m128i_i64[0]);
    v58 = (unsigned int)v279 == 1;
    LODWORD(v279) = (unsigned int)v279 ^ 1;
    v278.m128i_i64[0] = v40;
  }
  while ( !v58 && v278.m128i_i64[1] != v40 );
LABEL_80:
  v59 = ptr;
  v60 = *((_DWORD *)ptr + 4);
  if ( !v60 || v60 != -1 && (v61 = _InterlockedSub((volatile signed __int32 *)ptr + 4, 1u), v59 = ptr, !v61) )
  {
    QHashData::free_helper(v59);
    v62 = v270;
    v63 = *((_DWORD *)v270 + 4);
    v64 = (volatile signed __int32 *)((char *)v270 + 16);
    if ( v63 )
      goto LABEL_84;
    goto LABEL_535;
  }
  v62 = v270;
  v63 = *((_DWORD *)v270 + 4);
  v64 = (volatile signed __int32 *)((char *)v270 + 16);
  if ( !v63 )
  {
LABEL_535:
    QHashData::free_helper(v62);
    goto LABEL_86;
  }
LABEL_84:
  if ( v63 != -1 )
  {
    v65 = _InterlockedSub(v64, 1u);
    v62 = v270;
    if ( !v65 )
      goto LABEL_535;
  }
LABEL_86:
  QString::~QString(v271);
  QJsonObject::~QJsonObject((QJsonObject *)v275);
  ptr = (void *)(a1 + 16);
  QWriteLocker::relock((QWriteLocker *)&ptr);
  QJsonDocument::operator=(a1 + 272, v280);
  QJsonObject::operator=(a1 + 280, v281);
  QJsonArray::operator=(a1 + 296, v282);
  QJsonArray::operator=(a1 + 312, v283);
  if ( ptr && ((unsigned __int8)ptr & 1) != 0 )
  {
    ptr = (void *)((unsigned __int64)ptr & 0xFFFFFFFFFFFFFFFELL);
    QReadWriteLock::unlock((QReadWriteLock *)ptr);
  }
  QMetaObject::activate((QMetaObject *)a1, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)7, 0, v66);
  v67 = 1;
  QJsonArray::~QJsonArray((QJsonArray *)v283);
LABEL_88:
  QJsonArray::~QJsonArray((QJsonArray *)v282);
  QJsonObject::~QJsonObject((QJsonObject *)v281);
  QJsonDocument::~QJsonDocument((QJsonDocument *)v280);
  return v67;
}
