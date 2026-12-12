// EA 0x4fbeb0 vpnSession::refreshTunnels(QByteArray)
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
  QMapNodeBase *p_ptr; // rsi
  __int64 v36; // r12
  unsigned int *v37; // r12
  __int64 v38; // rax
  __int64 *v39; // rdx
  __int64 *v40; // rcx
  __int64 v41; // rax
  QMapDataBase *v42; // rdi
  _QWORD *v43; // r12
  _QWORD *v44; // r13
  _QWORD *v45; // rbx
  QMapNodeBase *v46; // r12
  char v47; // r8
  _QWORD *v48; // rax
  const char *v49; // r8
  QObject *v50; // r12
  QMapDataBase *v51; // rdi
  __int64 v52; // r12
  QMapNodeBase *v53; // r12
  QMapNodeBase *v54; // rbx
  QMapNodeBase *v55; // r13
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
  QMapDataBase *Data; // rax
  __int64 v80; // r12
  QMapDataBase *v81; // r13
  __int64 v82; // rdi
  unsigned __int64 *v83; // rax
  QMapDataBase *v84; // rax
  __int64 v85; // r12
  QMapDataBase *v86; // rbx
  __int64 v87; // rdi
  unsigned __int64 *v88; // rax
  __int64 v89; // rax
  __int64 v90; // rbx
  _QWORD *v91; // rbx
  __int64 v92; // rbx
  _QWORD *v93; // r14
  _QWORD *v94; // r13
  _QWORD *v95; // rbx
  __int64 v96; // rax
  __int64 v97; // rax
  _QWORD *v98; // rdi
  _QWORD *v99; // rdi
  _QWORD *v100; // rbx
  _QWORD *v101; // rdi
  _QWORD *v102; // rdi
  _QWORD *v103; // rbx
  _QWORD *v104; // r13
  _QWORD *v105; // rdi
  _QWORD *v106; // rdi
  _QWORD *v107; // rbx
  _QWORD *v108; // rdi
  _QWORD *v109; // rdi
  _QWORD *v110; // rbx
  _QWORD *v111; // r13
  _QWORD *v112; // r14
  _QWORD *v113; // rdi
  _QWORD *v114; // rdi
  _QWORD *v115; // r13
  _QWORD *v116; // rdi
  _QWORD *v117; // rdi
  _QWORD *v118; // rbx
  _QWORD *v119; // r13
  _QWORD *v120; // rdi
  _QWORD *v121; // rdi
  _QWORD *v122; // rbx
  _QWORD *v123; // rdi
  _QWORD *v124; // rdi
  _QWORD *v125; // rbx
  _QWORD *v126; // r13
  _QWORD *v127; // r14
  __int64 v128; // rax
  __int64 v129; // rax
  _QWORD *v130; // rdi
  _QWORD *v131; // rdi
  _QWORD *v132; // r14
  _QWORD *v133; // rdi
  _QWORD *v134; // rdi
  _QWORD *v135; // r13
  _QWORD *v136; // r14
  _QWORD *v137; // rdi
  _QWORD *v138; // rdi
  _QWORD *v139; // r13
  _QWORD *v140; // rdi
  _QWORD *v141; // rdi
  _QWORD *v142; // rbx
  _QWORD *v143; // r13
  _QWORD *v144; // r14
  _QWORD *v145; // rdi
  _QWORD *v146; // rdi
  _QWORD *v147; // r13
  _QWORD *v148; // rdi
  _QWORD *v149; // rdi
  _QWORD *v150; // rbx
  _QWORD *v151; // r13
  _QWORD *v152; // rdi
  _QWORD *v153; // rdi
  _QWORD *v154; // rbx
  _QWORD *v155; // rdi
  _QWORD *v156; // rdi
  _QWORD *v157; // rbx
  _QWORD *v158; // rbx
  _QWORD *v159; // r13
  _QWORD *v160; // r14
  __int64 v161; // rax
  __int64 v162; // rax
  _QWORD *v163; // rdi
  _QWORD *v164; // rdi
  _QWORD *v165; // r14
  _QWORD *v166; // rdi
  _QWORD *v167; // rdi
  _QWORD *v168; // r13
  _QWORD *v169; // r14
  _QWORD *v170; // rdi
  _QWORD *v171; // rdi
  _QWORD *v172; // r13
  _QWORD *v173; // rdi
  _QWORD *v174; // rdi
  _QWORD *v175; // rbx
  _QWORD *v176; // r13
  _QWORD *v177; // r14
  _QWORD *v178; // rdi
  _QWORD *v179; // rdi
  _QWORD *v180; // r13
  _QWORD *v181; // rdi
  _QWORD *v182; // rdi
  _QWORD *v183; // rbx
  _QWORD *v184; // r13
  _QWORD *v185; // rdi
  _QWORD *v186; // rdi
  _QWORD *v187; // rbx
  _QWORD *v188; // rdi
  _QWORD *v189; // rdi
  _QWORD *v190; // rbx
  _QWORD *v191; // r13
  _QWORD *v192; // r14
  __int64 v193; // rax
  QString *v194; // rax
  _QWORD *v195; // rdi
  _QWORD *v196; // rdi
  _QWORD *v197; // r14
  _QWORD *v198; // rdi
  _QWORD *v199; // rdi
  _QWORD *v200; // r13
  _QWORD *v201; // r14
  _QWORD *v202; // rdi
  _QWORD *v203; // rdi
  _QWORD *v204; // r13
  _QWORD *v205; // rdi
  _QWORD *v206; // rdi
  _QWORD *v207; // rbx
  _QWORD *v208; // r13
  _QWORD *v209; // r14
  _QWORD *v210; // rdi
  _QWORD *v211; // rdi
  _QWORD *v212; // r13
  _QWORD *v213; // rdi
  _QWORD *v214; // rdi
  _QWORD *v215; // rbx
  _QWORD *v216; // r13
  _QWORD *v217; // rdi
  _QWORD *v218; // rdi
  _QWORD *v219; // rbx
  _QWORD *v220; // rdi
  _QWORD *v221; // rdi
  __int64 v222; // rbx
  _QWORD *v223; // rbx
  _QWORD *v224; // rbx
  _QWORD *v225; // r13
  _QWORD *v226; // r14
  __int64 v227; // rax
  __int64 v228; // rax
  _QWORD *v229; // rdi
  _QWORD *v230; // rdi
  _QWORD *v231; // r14
  _QWORD *v232; // rdi
  _QWORD *v233; // rdi
  _QWORD *v234; // r13
  _QWORD *v235; // r14
  _QWORD *v236; // rdi
  _QWORD *v237; // rdi
  _QWORD *v238; // r13
  _QWORD *v239; // rdi
  _QWORD *v240; // rdi
  _QWORD *v241; // rbx
  _QWORD *v242; // r13
  _QWORD *v243; // r14
  _QWORD *v244; // rdi
  _QWORD *v245; // rdi
  _QWORD *v246; // r13
  _QWORD *v247; // rdi
  _QWORD *v248; // rdi
  _QWORD *v249; // rbx
  _QWORD *v250; // r13
  _QWORD *v251; // rdi
  _QWORD *v252; // rdi
  _QWORD *v253; // rbx
  _QWORD *v254; // rdi
  _QWORD *v255; // rdi
  _QWORD *v256; // rbx
  _QWORD *v257; // r13
  _QWORD *v258; // r14
  __int64 v259; // rax
  QString *v260; // rax
  _QWORD *v261; // rdi
  _QWORD *v262; // rdi
  _QWORD *v263; // r14
  _QWORD *v264; // rdi
  _QWORD *v265; // rdi
  _QWORD *v266; // r13
  _QWORD *v267; // r14
  _QWORD *v268; // rdi
  _QWORD *v269; // rdi
  _QWORD *v270; // r13
  _QWORD *v271; // rdi
  _QWORD *v272; // rdi
  _QWORD *v273; // rbx
  _QWORD *v274; // r13
  _QWORD *v275; // r14
  _QWORD *v276; // rdi
  _QWORD *v277; // rdi
  _QWORD *v278; // r13
  _QWORD *v279; // rdi
  _QWORD *v280; // rdi
  _QWORD *v281; // rbx
  _QWORD *v282; // r13
  _QWORD *v283; // rdi
  _QWORD *v284; // rdi
  _QWORD *v285; // rbx
  _QWORD *v286; // rdi
  _QWORD *v287; // rdi
  _QWORD *v288; // rbx
  _QWORD *v289; // r13
  _QWORD *v290; // r14
  __int64 v291; // rax
  __int64 v292; // rax
  QString *v293; // rax
  _QWORD *v294; // rdi
  _QWORD *v295; // rdi
  __int64 v296; // rax
  __int64 v297; // rax
  _QWORD *v298; // rdi
  _QWORD *v299; // rdi
  _QWORD *v300; // r14
  __int64 v301; // rax
  __int64 v302; // rax
  _QWORD *v303; // rdi
  _QWORD *v304; // rdi
  _QWORD *v305; // r14
  _QWORD *v306; // rdi
  _QWORD *v307; // rdi
  _QWORD *v308; // r13
  _QWORD *v309; // r14
  __int64 v310; // rax
  __int64 v311; // rax
  _QWORD *v312; // rdi
  _QWORD *v313; // rdi
  _QWORD *v314; // r14
  _QWORD *v315; // rdi
  _QWORD *v316; // rdi
  _QWORD *v317; // r13
  _QWORD *v318; // r14
  _QWORD *v319; // rdi
  _QWORD *v320; // rdi
  _QWORD *v321; // r13
  _QWORD *v322; // rdi
  _QWORD *v323; // rdi
  _QWORD *v324; // rbx
  _QWORD *v325; // r13
  _QWORD *v326; // r14
  __int64 v327; // rax
  __int64 v328; // rax
  _QWORD *v329; // rdi
  _QWORD *v330; // rdi
  _QWORD *v331; // r14
  _QWORD *v332; // rdi
  _QWORD *v333; // rdi
  _QWORD *v334; // r13
  _QWORD *v335; // r14
  _QWORD *v336; // rdi
  _QWORD *v337; // rdi
  _QWORD *v338; // r13
  _QWORD *v339; // rdi
  _QWORD *v340; // rdi
  _QWORD *v341; // rbx
  _QWORD *v342; // r13
  _QWORD *v343; // r14
  _QWORD *v344; // rdi
  _QWORD *v345; // rdi
  _QWORD *v346; // r13
  _QWORD *v347; // rdi
  _QWORD *v348; // rdi
  _QWORD *v349; // rbx
  _QWORD *v350; // r13
  _QWORD *v351; // rdi
  _QWORD *v352; // rdi
  _QWORD *v353; // rbx
  _QWORD *v354; // rdi
  _QWORD *v355; // rdi
  QMapDataBase *v356; // rax
  __int64 *v357; // rdi
  QMapDataBase *v358; // r12
  unsigned __int64 *v359; // rax
  QHashData *v360; // rbx
  unsigned int v361; // r12d
  __int64 v362; // rcx
  unsigned int v363; // r13d
  __int64 v364; // rdx
  QHashData **v365; // r12
  QHashData *v366; // rax
  char v367; // bl
  QHashData *v368; // r14
  QHashData *v369; // rdi
  QHashData *v370; // r13
  char v371; // bl
  char v372; // al
  int v373; // eax
  int v374; // esi
  QMapNodeBase *v375; // [rsp+8h] [rbp-130h]
  QMapNodeBase *v376; // [rsp+8h] [rbp-130h]
  QMapNodeBase *v377; // [rsp+28h] [rbp-110h]
  __int64 v378; // [rsp+28h] [rbp-110h]
  __int64 v379; // [rsp+28h] [rbp-110h]
  __int64 v380; // [rsp+28h] [rbp-110h]
  __int64 v381; // [rsp+28h] [rbp-110h]
  __int64 v382; // [rsp+28h] [rbp-110h]
  __int64 v383; // [rsp+28h] [rbp-110h]
  __int64 v384; // [rsp+28h] [rbp-110h]
  QString *v385; // [rsp+30h] [rbp-108h]
  QString *v386; // [rsp+30h] [rbp-108h]
  QString *v387; // [rsp+30h] [rbp-108h]
  QString *v388; // [rsp+30h] [rbp-108h]
  QString *v389; // [rsp+30h] [rbp-108h]
  QString *v390; // [rsp+30h] [rbp-108h]
  QString *v391; // [rsp+30h] [rbp-108h]
  __int64 v392; // [rsp+40h] [rbp-F8h]
  __int64 v393; // [rsp+40h] [rbp-F8h]
  __int64 v394; // [rsp+40h] [rbp-F8h]
  __int64 v395; // [rsp+40h] [rbp-F8h]
  unsigned int v396; // [rsp+48h] [rbp-F0h]
  __int64 v397; // [rsp+48h] [rbp-F0h]
  QHashData *v398; // [rsp+58h] [rbp-E0h] BYREF
  char v399[8]; // [rsp+60h] [rbp-D8h] BYREF
  char v400[8]; // [rsp+68h] [rbp-D0h] BYREF
  char v401[8]; // [rsp+70h] [rbp-C8h] BYREF
  __int64 v402; // [rsp+78h] [rbp-C0h] BYREF
  _BYTE v403[16]; // [rsp+80h] [rbp-B8h] BYREF
  QtPrivate::RefCount *v404[2]; // [rsp+90h] [rbp-A8h] BYREF
  void *ptr; // [rsp+A0h] [rbp-98h] BYREF
  __m128i v406; // [rsp+A8h] [rbp-90h]
  char *v407; // [rsp+B8h] [rbp-80h]
  char v408[8]; // [rsp+C0h] [rbp-78h] BYREF
  _BYTE v409[16]; // [rsp+C8h] [rbp-70h] BYREF
  _BYTE v410[16]; // [rsp+D8h] [rbp-60h] BYREF
  _BYTE v411[80]; // [rsp+E8h] [rbp-50h] BYREF

  gatewayConfig::gatewayConfig((gatewayConfig *)v408);
  if ( *(_DWORD *)(*(_QWORD *)a2 + 4LL) )
  {
    v67 = gatewayConfig::parseFromJSon((gatewayConfig *)v408, a2);
    if ( !(_BYTE)v67 )
    {
      QJsonArray::~QJsonArray((QJsonArray *)v411);
      goto LABEL_88;
    }
  }
  else
  {
    QJsonDocument::operator=(v408, a1 + 272);
    QJsonObject::operator=(v409, a1 + 280);
    QJsonArray::operator=(v410, a1 + 296);
    QJsonArray::operator=(v411, a1 + 312);
  }
  ptr = (void *)2;
  v407 = "default";
  v406 = 0u;
  QMessageLogger::debug((QMessageLogger *)&v402);
  v3 = v402;
  if ( *(int *)(v402 + 40) > 1 )
    *(_DWORD *)(v402 + 72) |= 1u;
  *(_BYTE *)(v3 + 32) = 0;
  QString::QString((QString *)v404, "  Vx%1 ");
  QString::arg(v403, v404, a1, 16, 16, 48);
  v4 = QDebug::operator<<(&v402, v403);
  QDebug::operator<<(v4, "Gateway config parsed succesfully");
  QString::~QString(v403);
  QString::~QString(v404);
  QDebug::~QDebug((QDebug *)&v402);
  ptr = (void *)QJsonArray::operator[](v411, 0);
  v406.m128i_i64[0] = v5;
  QJsonValueRef::toObject((QJsonValueRef *)v404);
  QJsonObject::QJsonObject((QJsonObject *)v403);
  QJsonObject::operator=(v403, v404);
  QJsonObject::~QJsonObject((QJsonObject *)v404);
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)v399, (__int64)v403, v6);
  v7 = *(_QWORD *)(a1 + 328);
  v8 = (QMapNodeBase *)(v7 + 8);
  v377 = (QMapNodeBase *)(v7 + 8);
  if ( *(_QWORD *)(v7 + 16) )
  {
    Node = *(QMapNodeBase **)(v7 + 32);
    v10 = (QHashData *)&QHashData::shared_null;
    v375 = Node;
    v398 = (QHashData *)&QHashData::shared_null;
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
      while ( v377 != Node );
      v12 = v398;
      v10 = v398;
    }
  }
  else
  {
    v10 = (QHashData *)&QHashData::shared_null;
    v375 = v8;
    v11 = 0;
    v398 = (QHashData *)&QHashData::shared_null;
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
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QHashData *)((char *)v398 + 16)) )
      QHashData::free_helper(v398);
    v398 = v13;
  }
  v14 = 1;
  if ( v11 > 0 )
    v14 = v11;
  QHashData::rehash(v13, -v14);
  for ( i = (__int64)v375; v377 != (QMapNodeBase *)i; v375 = (QMapNodeBase *)i )
  {
    v385 = (QString *)(i + 24);
    v16 = v398;
    if ( *((_DWORD *)v398 + 4) > 1u )
    {
      v16 = (QHashData *)QHashData::detach_helper(
                           v398,
                           QHash<QString,QHashDummyValue>::duplicateNode,
                           QHash<QString,QHashDummyValue>::deleteNode2,
                           24,
                           8);
      if ( !(unsigned __int8)QtPrivate::RefCount::deref((QHashData *)((char *)v398 + 16)) )
        QHashData::free_helper(v398);
      v398 = v16;
    }
    v396 = *((_DWORD *)v16 + 8);
    v17 = qHash(v385, *((_DWORD *)v16 + 9));
    v18 = v396;
    v19 = v17;
    if ( !v396 )
    {
      v21 = &v398;
      goto LABEL_29;
    }
    v20 = v17 % v396;
    v21 = (QHashData **)(*((_QWORD *)v16 + 1) + 8 * v20);
    v22 = *v21;
    if ( *v21 != v16 )
    {
      while ( 1 )
      {
        if ( v19 == *((_DWORD *)v22 + 2) )
        {
          v23 = operator==(v385, (char *)v22 + 16, v20, v18);
          v16 = v398;
          if ( v23 )
          {
            if ( v398 != *v21 )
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
      v30 = QHash<QString,QHashDummyValue>::findNode(&v398, v385, v19);
      v16 = v398;
      v21 = (QHashData **)v30;
    }
    v27 = QHashData::allocateNode(v16, 8);
    v28 = *v21;
    *(_DWORD *)(v27 + 8) = v19;
    *(_QWORD *)v27 = v28;
    v29 = *((QtPrivate::RefCount **)v375 + 3);
    *(_QWORD *)(v27 + 16) = v29;
    QtPrivate::RefCount::ref(v29);
    *v21 = (QHashData *)v27;
    ++*((_DWORD *)v398 + 5);
LABEL_23:
    i = QMapNodeBase::nextNode(v375);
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
        if ( (unsigned __int8)operator<(v25 + 24, v399) )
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
      if ( !(unsigned __int8)operator<(v399, v26) )
      {
        if ( !*((_DWORD *)v398 + 5) )
          goto LABEL_47;
        v360 = v398;
        if ( *((_DWORD *)v398 + 4) > 1u )
        {
          v360 = (QHashData *)QHashData::detach_helper(
                                v398,
                                QHash<QString,QHashDummyValue>::duplicateNode,
                                QHash<QString,QHashDummyValue>::deleteNode2,
                                24,
                                8);
          if ( !(unsigned __int8)QtPrivate::RefCount::deref((QHashData *)((char *)v398 + 16)) )
            QHashData::free_helper(v398);
          v361 = *((_DWORD *)v360 + 8);
          v398 = v360;
          if ( !v361 )
          {
LABEL_47:
            v36 = *(_QWORD *)QMap<QString,dynamicTunnel *>::operator[](
                               (QMapDataBase **)(a1 + 328),
                               (QMapNodeBase *)v399);
            QJsonObject::QJsonObject((QJsonObject *)&ptr, (const QJsonObject *)v403);
            QJsonObject::operator=(v36 + 144, &ptr);
            QJsonObject::~QJsonObject((QJsonObject *)&ptr);
            QNetworkCookie::QNetworkCookie((QNetworkCookie *)&ptr, (const QNetworkCookie *)(a1 + 256));
            p_ptr = (QMapNodeBase *)&ptr;
            dynamicTunnel::restart(v36, (__int64)&ptr);
            QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&ptr);
            goto LABEL_48;
          }
        }
        else
        {
          v361 = *((_DWORD *)v398 + 8);
          if ( !v361 )
            goto LABEL_47;
        }
        v363 = qHash((const QString *)v399, *((_DWORD *)v360 + 9));
        v364 = v363 % v361;
        v365 = (QHashData **)(*((_QWORD *)v360 + 1) + 8 * v364);
        v366 = *v365;
        if ( v360 == *v365 )
          goto LABEL_47;
        while ( 1 )
        {
          if ( v363 == *((_DWORD *)v366 + 2) )
          {
            if ( (unsigned __int8)operator==(v399, (char *)v366 + 16, v364, v362) )
            {
              v368 = *v365;
              v369 = v398;
              if ( v398 != *v365 )
              {
                while ( 1 )
                {
                  v370 = *(QHashData **)v368;
                  v371 = 0;
                  if ( *(QHashData **)v368 != v369 )
                  {
                    v372 = operator==((char *)v370 + 16, (char *)v368 + 16, v364, v362);
                    v368 = *v365;
                    v371 = v372;
                  }
                  QString::~QString((char *)v368 + 16);
                  QHashData::freeNode(v398, v368);
                  *v365 = v370;
                  v369 = v398;
                  v373 = *((_DWORD *)v398 + 5) - 1;
                  *((_DWORD *)v398 + 5) = v373;
                  if ( !v371 )
                    break;
                  v368 = *v365;
                }
                if ( v373 <= *((int *)v369 + 8) >> 3 )
                {
                  v374 = *((__int16 *)v369 + 14);
                  if ( *((_WORD *)v369 + 15) > *((_WORD *)v369 + 14) )
                  {
                    if ( *((__int16 *)v369 + 15) - 2 >= v374 )
                      v374 = *((__int16 *)v369 + 15) - 2;
                    QHashData::rehash(v369, v374);
                  }
                }
              }
              goto LABEL_47;
            }
            v360 = v398;
            v366 = *v365;
          }
          v365 = (QHashData **)v366;
          v366 = *(QHashData **)v366;
          if ( v366 == v360 )
            goto LABEL_47;
        }
      }
    }
  }
  QSslConfiguration::QSslConfiguration((QSslConfiguration *)&v402, (const QSslConfiguration *)(a1 + 112));
  QJsonObject::QJsonObject((QJsonObject *)&ptr, (const QJsonObject *)v403);
  gatewayConfig::getGatewayAddresses((gatewayConfig *)v404);
  v31 = operator new(0x158u);
  dynamicTunnel::dynamicTunnel(
    v31,
    (const QSslConfiguration *)&v402,
    (const QJsonObject *)&ptr,
    (__int64 *)v404,
    *(_QWORD *)(a1 + 64),
    a1);
  QHash<QHostAddress,QHashDummyValue>::~QHash(v404);
  QJsonObject::~QJsonObject((QJsonObject *)&ptr);
  QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v402);
  if ( *(_BYTE *)(a1 + 200)
    || *(_QWORD *)(a1 + 336)
    && (QSslCertificate::digest((QCryptographicHash *)&ptr),
        v367 = QList<QByteArray>::contains_impl(a1 + 208, &ptr),
        QByteArray::~QByteArray(&ptr),
        v367) )
  {
    *(_BYTE *)(v31 + 240) = 1;
  }
  *(_DWORD *)(v31 + 244) = *(_DWORD *)(a1 + 216);
  *(_QWORD *)(v31 + 248) = *(_QWORD *)(a1 + 228);
  *(_WORD *)(v31 + 264) = *(_WORD *)(a1 + 236);
  *(_BYTE *)(v31 + 268) = *(_BYTE *)(a1 + 238);
  QList<QString>::QList(v404, a1 + 72);
  if ( *(QtPrivate::RefCount **)(v31 + 176) != v404[0] )
  {
    QList<QString>::QList(&ptr, v404);
    v32 = *(void **)(v31 + 176);
    *(_QWORD *)(v31 + 176) = ptr;
    ptr = v32;
    QList<QString>::~QList(&ptr);
  }
  QList<QString>::~QList(v404);
  ptr = *(void **)(a1 + 80);
  QtPrivate::RefCount::ref((QtPrivate::RefCount *)ptr);
  QString::operator=(v31 + 184);
  QString::~QString(&ptr);
  QObject::connect(v400, v31, "2stateChanged()", a1, "1onTunnelStatusChanged()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v400);
  QObject::connect(v401, v31, "2destroyed(QObject*)", a1, "1onTunnelDeleted()", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v401);
  QObject::connect(&v402, v31, "2openWebPage(QUrl)", a1, "1onTunnelOpenWebPage(QUrl)", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)&v402);
  QObject::connect(v404, v31, "2startCommand(QString)", a1, "1onTunnelStartCommand(QString)", 0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v404);
  v33 = *(void (__fastcall **)(__int64, void **))(*(_QWORD *)v31 + 120LL);
  QNetworkCookie::QNetworkCookie((QNetworkCookie *)&ptr, (const QNetworkCookie *)(a1 + 256));
  v33(v31, &ptr);
  QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&ptr);
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)&ptr, (__int64)v403, v34);
  p_ptr = (QMapNodeBase *)&ptr;
  *(_QWORD *)QMap<QString,dynamicTunnel *>::operator[]((QMapDataBase **)(a1 + 328), (QMapNodeBase *)&ptr) = v31;
  QString::~QString(&ptr);
LABEL_48:
  ptr = v398;
  QtPrivate::RefCount::ref((QHashData *)((char *)v398 + 16));
  v37 = (unsigned int *)ptr;
  if ( (*((_BYTE *)ptr + 40) & 1) == 0 && *((_DWORD *)ptr + 4) > 1u )
  {
    p_ptr = (QMapNodeBase *)QHash<QString,QHashDummyValue>::duplicateNode;
    v37 = (unsigned int *)QHashData::detach_helper(
                            ptr,
                            QHash<QString,QHashDummyValue>::duplicateNode,
                            QHash<QString,QHashDummyValue>::deleteNode2,
                            24,
                            8);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)((char *)ptr + 16)) )
    {
      p_ptr = (QMapNodeBase *)QHash<QString,QHashDummyValue>::deleteNode2;
      QHashData::free_helper(ptr);
    }
    ptr = v37;
  }
  v38 = v37[8];
  v39 = *((__int64 **)v37 + 1);
  if ( (_DWORD)v38 )
  {
    v40 = &v39[v38];
    do
    {
      v41 = *v39;
      if ( (unsigned int *)*v39 != v37 )
        break;
      ++v39;
    }
    while ( v39 != v40 );
  }
  else
  {
    v41 = (__int64)v37;
  }
  LODWORD(v407) = 1;
  v406 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v41, (__m128i)(unsigned __int64)v37);
  if ( v37 == (unsigned int *)v41 )
    goto LABEL_80;
  do
  {
    v404[0] = *(QtPrivate::RefCount **)(v41 + 16);
    v42 = v404[0];
    QtPrivate::RefCount::ref(v404[0]);
    if ( !(_DWORD)v407 )
      goto LABEL_78;
    v43 = *(_QWORD **)(a1 + 328);
    if ( *(_DWORD *)v43 > 1u )
    {
      Data = (QMapDataBase *)QMapDataBase::createData(v42);
      v80 = *(_QWORD *)(a1 + 328);
      v81 = Data;
      v82 = *(_QWORD *)(v80 + 16);
      if ( v82 )
      {
        p_ptr = Data;
        v83 = QMapNode<QString,dynamicTunnel *>::copy(v82, Data);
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
      QMapData<QString,dynamicTunnel *>::destroy((QMapDataBase *)v80, p_ptr);
LABEL_118:
      *(_QWORD *)(a1 + 328) = v81;
      v42 = v81;
      QMapDataBase::recalcMostLeftNode(v81);
      v43 = *(_QWORD **)(a1 + 328);
    }
    v44 = (_QWORD *)v43[2];
    v45 = nullptr;
    if ( !v44 )
      goto LABEL_100;
    while ( 1 )
    {
      v46 = (QMapNodeBase *)(v44 + 3);
      p_ptr = (QMapNodeBase *)v404;
      v42 = (QMapDataBase *)(v44 + 3);
      v47 = operator<(v44 + 3, v404);
      v48 = (_QWORD *)v44[1];
      if ( v47 )
        break;
      if ( !v48 )
        goto LABEL_66;
      v45 = v44;
LABEL_60:
      v44 = v48;
    }
    if ( v44[2] )
    {
      v48 = (_QWORD *)v44[2];
      goto LABEL_60;
    }
    if ( !v45 )
      goto LABEL_99;
    v44 = v45;
    v46 = (QMapNodeBase *)(v45 + 3);
LABEL_66:
    p_ptr = v46;
    v42 = (QMapDataBase *)v404;
    if ( !(unsigned __int8)operator<(v404, v46) )
    {
      v50 = (QObject *)v44[4];
      goto LABEL_68;
    }
LABEL_99:
    v43 = *(_QWORD **)(a1 + 328);
LABEL_100:
    if ( *(_DWORD *)v43 <= 1u )
    {
      v71 = (QMapNodeBase *)v43[2];
      v72 = (QMapDataBase *)v43;
      if ( v71 )
        goto LABEL_102;
LABEL_520:
      v71 = (QMapNodeBase *)(v43 + 1);
      v76 = 1;
      goto LABEL_111;
    }
    v356 = (QMapDataBase *)QMapDataBase::createData(v42);
    v357 = *(__int64 **)(a1 + 328);
    v358 = v356;
    if ( v357[2] )
    {
      p_ptr = v356;
      v359 = QMapNode<QString,dynamicTunnel *>::copy(v357[2], v356);
      *((_QWORD *)v358 + 2) = v359;
      *v359 = ((unsigned __int64)v358 + 8) | *v359 & 3;
      v357 = *(__int64 **)(a1 + 328);
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v357) )
      QMapData<QString,dynamicTunnel *>::destroy(*(QMapDataBase **)(a1 + 328), p_ptr);
    *(_QWORD *)(a1 + 328) = v358;
    QMapDataBase::recalcMostLeftNode(v358);
    v43 = *(_QWORD **)(a1 + 328);
    v71 = (QMapNodeBase *)v43[2];
    v72 = (QMapDataBase *)v43;
    if ( !v71 )
      goto LABEL_520;
LABEL_102:
    v73 = nullptr;
    while ( 2 )
    {
      v75 = operator<((char *)v71 + 24, v404);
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
    if ( !(unsigned __int8)operator<(v404, (char *)v73 + 24) )
      goto LABEL_112;
LABEL_110:
    v72 = *(QMapDataBase **)(a1 + 328);
LABEL_111:
    v77 = QMapDataBase::createNode(v72, 40, 8, v71, v76);
    v78 = v404[0];
    v73 = (QMapNodeBase *)v77;
    *(QtPrivate::RefCount **)(v77 + 24) = v404[0];
    QtPrivate::RefCount::ref(v78);
LABEL_112:
    *((_QWORD *)v73 + 4) = 0;
    v50 = nullptr;
LABEL_68:
    p_ptr = nullptr;
    QObject::disconnect(v50, nullptr, nullptr, nullptr, v49);
    v51 = v50;
    (*(void (__fastcall **)(QObject *))(*(_QWORD *)v50 + 136LL))(v50);
    v52 = *(_QWORD *)(a1 + 328);
    if ( *(_DWORD *)v52 > 1u )
    {
      v84 = (QMapDataBase *)QMapDataBase::createData(v51);
      v85 = *(_QWORD *)(a1 + 328);
      v376 = v84;
      v86 = v84;
      v87 = *(_QWORD *)(v85 + 16);
      if ( v87 )
      {
        p_ptr = v84;
        v88 = QMapNode<QString,dynamicTunnel *>::copy(v87, v84);
        *((_QWORD *)v86 + 2) = v88;
        *v88 = ((unsigned __int64)v86 + 8) | *v88 & 3;
        v85 = *(_QWORD *)(a1 + 328);
      }
      if ( *(_DWORD *)v85 )
      {
        if ( *(_DWORD *)v85 == -1 || _InterlockedSub((volatile signed __int32 *)v85, 1u) )
          goto LABEL_124;
        v85 = *(_QWORD *)(a1 + 328);
      }
      v89 = *(_QWORD *)(v85 + 16);
      v378 = v89;
      if ( v89 )
      {
        v90 = *(_QWORD *)(v85 + 16);
        QString::~QString((void *)(v89 + 24));
        v91 = *(_QWORD **)(v90 + 8);
        v386 = (QString *)v91;
        if ( v91 )
        {
          QString::~QString(v91 + 3);
          v92 = v91[1];
          v392 = v92;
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
                    v397 = v95[1];
                    QString::~QString((void *)(v96 + 24));
                    v97 = v397;
                    v98 = *(_QWORD **)(v397 + 8);
                    if ( v98 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v98);
                      v97 = v397;
                    }
                    v99 = *(_QWORD **)(v97 + 16);
                    if ( v99 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v99);
                  }
                  v100 = (_QWORD *)v95[2];
                  if ( v100 )
                  {
                    QString::~QString(v100 + 3);
                    v101 = (_QWORD *)v100[1];
                    if ( v101 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v101);
                    v102 = (_QWORD *)v100[2];
                    if ( v102 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v102);
                  }
                }
                v103 = (_QWORD *)v94[2];
                if ( v103 )
                {
                  QString::~QString(v103 + 3);
                  v104 = (_QWORD *)v103[1];
                  if ( v104 )
                  {
                    QString::~QString(v104 + 3);
                    v105 = (_QWORD *)v104[1];
                    if ( v105 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v105);
                    v106 = (_QWORD *)v104[2];
                    if ( v106 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v106);
                  }
                  v107 = (_QWORD *)v103[2];
                  if ( v107 )
                  {
                    QString::~QString(v107 + 3);
                    v108 = (_QWORD *)v107[1];
                    if ( v108 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v108);
                    v109 = (_QWORD *)v107[2];
                    if ( v109 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v109);
                  }
                }
              }
              v110 = (_QWORD *)v93[2];
              if ( v110 )
              {
                QString::~QString(v110 + 3);
                v111 = (_QWORD *)v110[1];
                if ( v111 )
                {
                  QString::~QString(v111 + 3);
                  v112 = (_QWORD *)v111[1];
                  if ( v112 )
                  {
                    QString::~QString(v112 + 3);
                    v113 = (_QWORD *)v112[1];
                    if ( v113 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v113);
                    v114 = (_QWORD *)v112[2];
                    if ( v114 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v114);
                  }
                  v115 = (_QWORD *)v111[2];
                  if ( v115 )
                  {
                    QString::~QString(v115 + 3);
                    v116 = (_QWORD *)v115[1];
                    if ( v116 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v116);
                    v117 = (_QWORD *)v115[2];
                    if ( v117 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v117);
                  }
                }
                v118 = (_QWORD *)v110[2];
                if ( v118 )
                {
                  QString::~QString(v118 + 3);
                  v119 = (_QWORD *)v118[1];
                  if ( v119 )
                  {
                    QString::~QString(v119 + 3);
                    v120 = (_QWORD *)v119[1];
                    if ( v120 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v120);
                    v121 = (_QWORD *)v119[2];
                    if ( v121 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v121);
                  }
                  v122 = (_QWORD *)v118[2];
                  if ( v122 )
                  {
                    QString::~QString(v122 + 3);
                    v123 = (_QWORD *)v122[1];
                    if ( v123 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v123);
                    v124 = (_QWORD *)v122[2];
                    if ( v124 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v124);
                  }
                }
              }
            }
            v125 = *(_QWORD **)(v392 + 16);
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
                  v128 = v127[1];
                  if ( v128 )
                  {
                    v393 = v127[1];
                    QString::~QString((void *)(v128 + 24));
                    v129 = v393;
                    v130 = *(_QWORD **)(v393 + 8);
                    if ( v130 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v130);
                      v129 = v393;
                    }
                    v131 = *(_QWORD **)(v129 + 16);
                    if ( v131 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v131);
                  }
                  v132 = (_QWORD *)v127[2];
                  if ( v132 )
                  {
                    QString::~QString(v132 + 3);
                    v133 = (_QWORD *)v132[1];
                    if ( v133 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v133);
                    v134 = (_QWORD *)v132[2];
                    if ( v134 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v134);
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
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v137);
                    v138 = (_QWORD *)v136[2];
                    if ( v138 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v138);
                  }
                  v139 = (_QWORD *)v135[2];
                  if ( v139 )
                  {
                    QString::~QString(v139 + 3);
                    v140 = (_QWORD *)v139[1];
                    if ( v140 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v140);
                    v141 = (_QWORD *)v139[2];
                    if ( v141 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v141);
                  }
                }
              }
              v142 = (_QWORD *)v125[2];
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
                    v145 = (_QWORD *)v144[1];
                    if ( v145 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v145);
                    v146 = (_QWORD *)v144[2];
                    if ( v146 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v146);
                  }
                  v147 = (_QWORD *)v143[2];
                  if ( v147 )
                  {
                    QString::~QString(v147 + 3);
                    v148 = (_QWORD *)v147[1];
                    if ( v148 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v148);
                    v149 = (_QWORD *)v147[2];
                    if ( v149 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v149);
                  }
                }
                v150 = (_QWORD *)v142[2];
                if ( v150 )
                {
                  QString::~QString(v150 + 3);
                  v151 = (_QWORD *)v150[1];
                  if ( v151 )
                  {
                    QString::~QString(v151 + 3);
                    v152 = (_QWORD *)v151[1];
                    if ( v152 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v152);
                    v153 = (_QWORD *)v151[2];
                    if ( v153 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v153);
                  }
                  v154 = (_QWORD *)v150[2];
                  if ( v154 )
                  {
                    QString::~QString(v154 + 3);
                    v155 = (_QWORD *)v154[1];
                    if ( v155 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v155);
                    v156 = (_QWORD *)v154[2];
                    if ( v156 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v156);
                  }
                }
              }
            }
          }
          v157 = *((_QWORD **)v386 + 2);
          v387 = (QString *)v157;
          if ( v157 )
          {
            QString::~QString(v157 + 3);
            v158 = (_QWORD *)v157[1];
            if ( v158 )
            {
              QString::~QString(v158 + 3);
              v159 = (_QWORD *)v158[1];
              if ( v159 )
              {
                QString::~QString(v159 + 3);
                v160 = (_QWORD *)v159[1];
                if ( v160 )
                {
                  QString::~QString(v160 + 3);
                  v161 = v160[1];
                  if ( v161 )
                  {
                    v394 = v160[1];
                    QString::~QString((void *)(v161 + 24));
                    v162 = v394;
                    v163 = *(_QWORD **)(v394 + 8);
                    if ( v163 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v163);
                      v162 = v394;
                    }
                    v164 = *(_QWORD **)(v162 + 16);
                    if ( v164 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v164);
                  }
                  v165 = (_QWORD *)v160[2];
                  if ( v165 )
                  {
                    QString::~QString(v165 + 3);
                    v166 = (_QWORD *)v165[1];
                    if ( v166 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v166);
                    v167 = (_QWORD *)v165[2];
                    if ( v167 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v167);
                  }
                }
                v168 = (_QWORD *)v159[2];
                if ( v168 )
                {
                  QString::~QString(v168 + 3);
                  v169 = (_QWORD *)v168[1];
                  if ( v169 )
                  {
                    QString::~QString(v169 + 3);
                    v170 = (_QWORD *)v169[1];
                    if ( v170 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v170);
                    v171 = (_QWORD *)v169[2];
                    if ( v171 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v171);
                  }
                  v172 = (_QWORD *)v168[2];
                  if ( v172 )
                  {
                    QString::~QString(v172 + 3);
                    v173 = (_QWORD *)v172[1];
                    if ( v173 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v173);
                    v174 = (_QWORD *)v172[2];
                    if ( v174 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v174);
                  }
                }
              }
              v175 = (_QWORD *)v158[2];
              if ( v175 )
              {
                QString::~QString(v175 + 3);
                v176 = (_QWORD *)v175[1];
                if ( v176 )
                {
                  QString::~QString(v176 + 3);
                  v177 = (_QWORD *)v176[1];
                  if ( v177 )
                  {
                    QString::~QString(v177 + 3);
                    v178 = (_QWORD *)v177[1];
                    if ( v178 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v178);
                    v179 = (_QWORD *)v177[2];
                    if ( v179 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v179);
                  }
                  v180 = (_QWORD *)v176[2];
                  if ( v180 )
                  {
                    QString::~QString(v180 + 3);
                    v181 = (_QWORD *)v180[1];
                    if ( v181 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v181);
                    v182 = (_QWORD *)v180[2];
                    if ( v182 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v182);
                  }
                }
                v183 = (_QWORD *)v175[2];
                if ( v183 )
                {
                  QString::~QString(v183 + 3);
                  v184 = (_QWORD *)v183[1];
                  if ( v184 )
                  {
                    QString::~QString(v184 + 3);
                    v185 = (_QWORD *)v184[1];
                    if ( v185 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v185);
                    v186 = (_QWORD *)v184[2];
                    if ( v186 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v186);
                  }
                  v187 = (_QWORD *)v183[2];
                  if ( v187 )
                  {
                    QString::~QString(v187 + 3);
                    v188 = (_QWORD *)v187[1];
                    if ( v188 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v188);
                    v189 = (_QWORD *)v187[2];
                    if ( v189 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v189);
                  }
                }
              }
            }
            v190 = *((_QWORD **)v387 + 2);
            if ( v190 )
            {
              QString::~QString(v190 + 3);
              v191 = (_QWORD *)v190[1];
              if ( v191 )
              {
                QString::~QString(v191 + 3);
                v192 = (_QWORD *)v191[1];
                if ( v192 )
                {
                  QString::~QString(v192 + 3);
                  v193 = v192[1];
                  if ( v193 )
                  {
                    v388 = (QString *)v192[1];
                    QString::~QString((void *)(v193 + 24));
                    v194 = v388;
                    v195 = *((_QWORD **)v388 + 1);
                    if ( v195 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v195);
                      v194 = v388;
                    }
                    v196 = *((_QWORD **)v194 + 2);
                    if ( v196 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v196);
                  }
                  v197 = (_QWORD *)v192[2];
                  if ( v197 )
                  {
                    QString::~QString(v197 + 3);
                    v198 = (_QWORD *)v197[1];
                    if ( v198 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v198);
                    v199 = (_QWORD *)v197[2];
                    if ( v199 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v199);
                  }
                }
                v200 = (_QWORD *)v191[2];
                if ( v200 )
                {
                  QString::~QString(v200 + 3);
                  v201 = (_QWORD *)v200[1];
                  if ( v201 )
                  {
                    QString::~QString(v201 + 3);
                    v202 = (_QWORD *)v201[1];
                    if ( v202 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v202);
                    v203 = (_QWORD *)v201[2];
                    if ( v203 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v203);
                  }
                  v204 = (_QWORD *)v200[2];
                  if ( v204 )
                  {
                    QString::~QString(v204 + 3);
                    v205 = (_QWORD *)v204[1];
                    if ( v205 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v205);
                    v206 = (_QWORD *)v204[2];
                    if ( v206 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v206);
                  }
                }
              }
              v207 = (_QWORD *)v190[2];
              if ( v207 )
              {
                QString::~QString(v207 + 3);
                v208 = (_QWORD *)v207[1];
                if ( v208 )
                {
                  QString::~QString(v208 + 3);
                  v209 = (_QWORD *)v208[1];
                  if ( v209 )
                  {
                    QString::~QString(v209 + 3);
                    v210 = (_QWORD *)v209[1];
                    if ( v210 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v210);
                    v211 = (_QWORD *)v209[2];
                    if ( v211 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v211);
                  }
                  v212 = (_QWORD *)v208[2];
                  if ( v212 )
                  {
                    QString::~QString(v212 + 3);
                    v213 = (_QWORD *)v212[1];
                    if ( v213 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v213);
                    v214 = (_QWORD *)v212[2];
                    if ( v214 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v214);
                  }
                }
                v215 = (_QWORD *)v207[2];
                if ( v215 )
                {
                  QString::~QString(v215 + 3);
                  v216 = (_QWORD *)v215[1];
                  if ( v216 )
                  {
                    QString::~QString(v216 + 3);
                    v217 = (_QWORD *)v216[1];
                    if ( v217 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v217);
                    v218 = (_QWORD *)v216[2];
                    if ( v218 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v218);
                  }
                  v219 = (_QWORD *)v215[2];
                  if ( v219 )
                  {
                    QString::~QString(v219 + 3);
                    v220 = (_QWORD *)v219[1];
                    if ( v220 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v220);
                    v221 = (_QWORD *)v219[2];
                    if ( v221 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v221);
                  }
                }
              }
            }
          }
        }
        v222 = *(_QWORD *)(v378 + 16);
        v379 = v222;
        if ( v222 )
        {
          QString::~QString((void *)(v222 + 24));
          v223 = *(_QWORD **)(v222 + 8);
          v389 = (QString *)v223;
          if ( v223 )
          {
            QString::~QString(v223 + 3);
            v224 = (_QWORD *)v223[1];
            if ( v224 )
            {
              QString::~QString(v224 + 3);
              v225 = (_QWORD *)v224[1];
              if ( v225 )
              {
                QString::~QString(v225 + 3);
                v226 = (_QWORD *)v225[1];
                if ( v226 )
                {
                  QString::~QString(v226 + 3);
                  v227 = v226[1];
                  if ( v227 )
                  {
                    v395 = v226[1];
                    QString::~QString((void *)(v227 + 24));
                    v228 = v395;
                    v229 = *(_QWORD **)(v395 + 8);
                    if ( v229 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v229);
                      v228 = v395;
                    }
                    v230 = *(_QWORD **)(v228 + 16);
                    if ( v230 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v230);
                  }
                  v231 = (_QWORD *)v226[2];
                  if ( v231 )
                  {
                    QString::~QString(v231 + 3);
                    v232 = (_QWORD *)v231[1];
                    if ( v232 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v232);
                    v233 = (_QWORD *)v231[2];
                    if ( v233 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v233);
                  }
                }
                v234 = (_QWORD *)v225[2];
                if ( v234 )
                {
                  QString::~QString(v234 + 3);
                  v235 = (_QWORD *)v234[1];
                  if ( v235 )
                  {
                    QString::~QString(v235 + 3);
                    v236 = (_QWORD *)v235[1];
                    if ( v236 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v236);
                    v237 = (_QWORD *)v235[2];
                    if ( v237 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v237);
                  }
                  v238 = (_QWORD *)v234[2];
                  if ( v238 )
                  {
                    QString::~QString(v238 + 3);
                    v239 = (_QWORD *)v238[1];
                    if ( v239 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v239);
                    v240 = (_QWORD *)v238[2];
                    if ( v240 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v240);
                  }
                }
              }
              v241 = (_QWORD *)v224[2];
              if ( v241 )
              {
                QString::~QString(v241 + 3);
                v242 = (_QWORD *)v241[1];
                if ( v242 )
                {
                  QString::~QString(v242 + 3);
                  v243 = (_QWORD *)v242[1];
                  if ( v243 )
                  {
                    QString::~QString(v243 + 3);
                    v244 = (_QWORD *)v243[1];
                    if ( v244 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v244);
                    v245 = (_QWORD *)v243[2];
                    if ( v245 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v245);
                  }
                  v246 = (_QWORD *)v242[2];
                  if ( v246 )
                  {
                    QString::~QString(v246 + 3);
                    v247 = (_QWORD *)v246[1];
                    if ( v247 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v247);
                    v248 = (_QWORD *)v246[2];
                    if ( v248 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v248);
                  }
                }
                v249 = (_QWORD *)v241[2];
                if ( v249 )
                {
                  QString::~QString(v249 + 3);
                  v250 = (_QWORD *)v249[1];
                  if ( v250 )
                  {
                    QString::~QString(v250 + 3);
                    v251 = (_QWORD *)v250[1];
                    if ( v251 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v251);
                    v252 = (_QWORD *)v250[2];
                    if ( v252 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v252);
                  }
                  v253 = (_QWORD *)v249[2];
                  if ( v253 )
                  {
                    QString::~QString(v253 + 3);
                    v254 = (_QWORD *)v253[1];
                    if ( v254 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v254);
                    v255 = (_QWORD *)v253[2];
                    if ( v255 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v255);
                  }
                }
              }
            }
            v256 = *((_QWORD **)v389 + 2);
            if ( v256 )
            {
              QString::~QString(v256 + 3);
              v257 = (_QWORD *)v256[1];
              if ( v257 )
              {
                QString::~QString(v257 + 3);
                v258 = (_QWORD *)v257[1];
                if ( v258 )
                {
                  QString::~QString(v258 + 3);
                  v259 = v258[1];
                  if ( v259 )
                  {
                    v390 = (QString *)v258[1];
                    QString::~QString((void *)(v259 + 24));
                    v260 = v390;
                    v261 = *((_QWORD **)v390 + 1);
                    if ( v261 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v261);
                      v260 = v390;
                    }
                    v262 = *((_QWORD **)v260 + 2);
                    if ( v262 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v262);
                  }
                  v263 = (_QWORD *)v258[2];
                  if ( v263 )
                  {
                    QString::~QString(v263 + 3);
                    v264 = (_QWORD *)v263[1];
                    if ( v264 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v264);
                    v265 = (_QWORD *)v263[2];
                    if ( v265 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v265);
                  }
                }
                v266 = (_QWORD *)v257[2];
                if ( v266 )
                {
                  QString::~QString(v266 + 3);
                  v267 = (_QWORD *)v266[1];
                  if ( v267 )
                  {
                    QString::~QString(v267 + 3);
                    v268 = (_QWORD *)v267[1];
                    if ( v268 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v268);
                    v269 = (_QWORD *)v267[2];
                    if ( v269 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v269);
                  }
                  v270 = (_QWORD *)v266[2];
                  if ( v270 )
                  {
                    QString::~QString(v270 + 3);
                    v271 = (_QWORD *)v270[1];
                    if ( v271 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v271);
                    v272 = (_QWORD *)v270[2];
                    if ( v272 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v272);
                  }
                }
              }
              v273 = (_QWORD *)v256[2];
              if ( v273 )
              {
                QString::~QString(v273 + 3);
                v274 = (_QWORD *)v273[1];
                if ( v274 )
                {
                  QString::~QString(v274 + 3);
                  v275 = (_QWORD *)v274[1];
                  if ( v275 )
                  {
                    QString::~QString(v275 + 3);
                    v276 = (_QWORD *)v275[1];
                    if ( v276 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v276);
                    v277 = (_QWORD *)v275[2];
                    if ( v277 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v277);
                  }
                  v278 = (_QWORD *)v274[2];
                  if ( v278 )
                  {
                    QString::~QString(v278 + 3);
                    v279 = (_QWORD *)v278[1];
                    if ( v279 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v279);
                    v280 = (_QWORD *)v278[2];
                    if ( v280 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v280);
                  }
                }
                v281 = (_QWORD *)v273[2];
                if ( v281 )
                {
                  QString::~QString(v281 + 3);
                  v282 = (_QWORD *)v281[1];
                  if ( v282 )
                  {
                    QString::~QString(v282 + 3);
                    v283 = (_QWORD *)v282[1];
                    if ( v283 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v283);
                    v284 = (_QWORD *)v282[2];
                    if ( v284 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v284);
                  }
                  v285 = (_QWORD *)v281[2];
                  if ( v285 )
                  {
                    QString::~QString(v285 + 3);
                    v286 = (_QWORD *)v285[1];
                    if ( v286 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v286);
                    v287 = (_QWORD *)v285[2];
                    if ( v287 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v287);
                  }
                }
              }
            }
          }
          v288 = *(_QWORD **)(v379 + 16);
          if ( v288 )
          {
            QString::~QString(v288 + 3);
            v289 = (_QWORD *)v288[1];
            if ( v289 )
            {
              QString::~QString(v289 + 3);
              v290 = (_QWORD *)v289[1];
              if ( v290 )
              {
                QString::~QString(v290 + 3);
                v291 = v290[1];
                if ( v291 )
                {
                  v380 = v290[1];
                  QString::~QString((void *)(v291 + 24));
                  v292 = *(_QWORD *)(v380 + 8);
                  if ( v292 )
                  {
                    v391 = *(QString **)(v380 + 8);
                    QString::~QString((void *)(v292 + 24));
                    v293 = v391;
                    v294 = *((_QWORD **)v391 + 1);
                    if ( v294 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v294);
                      v293 = v391;
                    }
                    v295 = *((_QWORD **)v293 + 2);
                    if ( v295 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v295);
                  }
                  v296 = *(_QWORD *)(v380 + 16);
                  if ( v296 )
                  {
                    v381 = *(_QWORD *)(v380 + 16);
                    QString::~QString((void *)(v296 + 24));
                    v297 = v381;
                    v298 = *(_QWORD **)(v381 + 8);
                    if ( v298 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v298);
                      v297 = v381;
                    }
                    v299 = *(_QWORD **)(v297 + 16);
                    if ( v299 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v299);
                  }
                }
                v300 = (_QWORD *)v290[2];
                if ( v300 )
                {
                  QString::~QString(v300 + 3);
                  v301 = v300[1];
                  if ( v301 )
                  {
                    v382 = v300[1];
                    QString::~QString((void *)(v301 + 24));
                    v302 = v382;
                    v303 = *(_QWORD **)(v382 + 8);
                    if ( v303 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v303);
                      v302 = v382;
                    }
                    v304 = *(_QWORD **)(v302 + 16);
                    if ( v304 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v304);
                  }
                  v305 = (_QWORD *)v300[2];
                  if ( v305 )
                  {
                    QString::~QString(v305 + 3);
                    v306 = (_QWORD *)v305[1];
                    if ( v306 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v306);
                    v307 = (_QWORD *)v305[2];
                    if ( v307 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v307);
                  }
                }
              }
              v308 = (_QWORD *)v289[2];
              if ( v308 )
              {
                QString::~QString(v308 + 3);
                v309 = (_QWORD *)v308[1];
                if ( v309 )
                {
                  QString::~QString(v309 + 3);
                  v310 = v309[1];
                  if ( v310 )
                  {
                    v383 = v309[1];
                    QString::~QString((void *)(v310 + 24));
                    v311 = v383;
                    v312 = *(_QWORD **)(v383 + 8);
                    if ( v312 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v312);
                      v311 = v383;
                    }
                    v313 = *(_QWORD **)(v311 + 16);
                    if ( v313 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v313);
                  }
                  v314 = (_QWORD *)v309[2];
                  if ( v314 )
                  {
                    QString::~QString(v314 + 3);
                    v315 = (_QWORD *)v314[1];
                    if ( v315 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v315);
                    v316 = (_QWORD *)v314[2];
                    if ( v316 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v316);
                  }
                }
                v317 = (_QWORD *)v308[2];
                if ( v317 )
                {
                  QString::~QString(v317 + 3);
                  v318 = (_QWORD *)v317[1];
                  if ( v318 )
                  {
                    QString::~QString(v318 + 3);
                    v319 = (_QWORD *)v318[1];
                    if ( v319 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v319);
                    v320 = (_QWORD *)v318[2];
                    if ( v320 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v320);
                  }
                  v321 = (_QWORD *)v317[2];
                  if ( v321 )
                  {
                    QString::~QString(v321 + 3);
                    v322 = (_QWORD *)v321[1];
                    if ( v322 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v322);
                    v323 = (_QWORD *)v321[2];
                    if ( v323 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v323);
                  }
                }
              }
            }
            v324 = (_QWORD *)v288[2];
            if ( v324 )
            {
              QString::~QString(v324 + 3);
              v325 = (_QWORD *)v324[1];
              if ( v325 )
              {
                QString::~QString(v325 + 3);
                v326 = (_QWORD *)v325[1];
                if ( v326 )
                {
                  QString::~QString(v326 + 3);
                  v327 = v326[1];
                  if ( v327 )
                  {
                    v384 = v326[1];
                    QString::~QString((void *)(v327 + 24));
                    v328 = v384;
                    v329 = *(_QWORD **)(v384 + 8);
                    if ( v329 )
                    {
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v329);
                      v328 = v384;
                    }
                    v330 = *(_QWORD **)(v328 + 16);
                    if ( v330 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v330);
                  }
                  v331 = (_QWORD *)v326[2];
                  if ( v331 )
                  {
                    QString::~QString(v331 + 3);
                    v332 = (_QWORD *)v331[1];
                    if ( v332 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v332);
                    v333 = (_QWORD *)v331[2];
                    if ( v333 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v333);
                  }
                }
                v334 = (_QWORD *)v325[2];
                if ( v334 )
                {
                  QString::~QString(v334 + 3);
                  v335 = (_QWORD *)v334[1];
                  if ( v335 )
                  {
                    QString::~QString(v335 + 3);
                    v336 = (_QWORD *)v335[1];
                    if ( v336 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v336);
                    v337 = (_QWORD *)v335[2];
                    if ( v337 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v337);
                  }
                  v338 = (_QWORD *)v334[2];
                  if ( v338 )
                  {
                    QString::~QString(v338 + 3);
                    v339 = (_QWORD *)v338[1];
                    if ( v339 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v339);
                    v340 = (_QWORD *)v338[2];
                    if ( v340 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v340);
                  }
                }
              }
              v341 = (_QWORD *)v324[2];
              if ( v341 )
              {
                QString::~QString(v341 + 3);
                v342 = (_QWORD *)v341[1];
                if ( v342 )
                {
                  QString::~QString(v342 + 3);
                  v343 = (_QWORD *)v342[1];
                  if ( v343 )
                  {
                    QString::~QString(v343 + 3);
                    v344 = (_QWORD *)v343[1];
                    if ( v344 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v344);
                    v345 = (_QWORD *)v343[2];
                    if ( v345 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v345);
                  }
                  v346 = (_QWORD *)v342[2];
                  if ( v346 )
                  {
                    QString::~QString(v346 + 3);
                    v347 = (_QWORD *)v346[1];
                    if ( v347 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v347);
                    v348 = (_QWORD *)v346[2];
                    if ( v348 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v348);
                  }
                }
                v349 = (_QWORD *)v341[2];
                if ( v349 )
                {
                  QString::~QString(v349 + 3);
                  v350 = (_QWORD *)v349[1];
                  if ( v350 )
                  {
                    QString::~QString(v350 + 3);
                    v351 = (_QWORD *)v350[1];
                    if ( v351 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v351);
                    v352 = (_QWORD *)v350[2];
                    if ( v352 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v352);
                  }
                  v353 = (_QWORD *)v349[2];
                  if ( v353 )
                  {
                    QString::~QString(v353 + 3);
                    v354 = (_QWORD *)v353[1];
                    if ( v354 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v354);
                    v355 = (_QWORD *)v353[2];
                    if ( v355 )
                      QMapNode<QString,dynamicTunnel *>::destroySubTree(v355);
                  }
                }
              }
            }
          }
        }
        p_ptr = *(QMapNodeBase **)(v85 + 16);
        QMapDataBase::freeTree((QMapDataBase *)v85, p_ptr, 8);
      }
      QMapDataBase::freeData((QMapDataBase *)v85, p_ptr);
LABEL_124:
      *(_QWORD *)(a1 + 328) = v376;
      QMapDataBase::recalcMostLeftNode(v376);
LABEL_96:
      v52 = *(_QWORD *)(a1 + 328);
    }
    v53 = *(QMapNodeBase **)(v52 + 16);
    v54 = nullptr;
    if ( !v53 )
      goto LABEL_77;
    while ( 2 )
    {
      v55 = (QMapNodeBase *)((char *)v53 + 24);
      p_ptr = (QMapNodeBase *)v404;
      v56 = operator<((char *)v53 + 24, v404);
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
    v55 = (QMapNodeBase *)((char *)v54 + 24);
LABEL_91:
    p_ptr = v55;
    if ( !(unsigned __int8)operator<(v404, v55) )
    {
      v69 = *((volatile signed __int32 **)v53 + 3);
      v70 = *(QMapDataBase **)(a1 + 328);
      if ( *v69 )
      {
        if ( *v69 == -1 || _InterlockedSub(v69, 1u) )
        {
LABEL_95:
          p_ptr = v53;
          QMapDataBase::freeNodeAndRebalance(v70, v53);
          goto LABEL_96;
        }
        v69 = *((volatile signed __int32 **)v53 + 3);
      }
      QArrayData::deallocate(v69, 2, 8);
      goto LABEL_95;
    }
LABEL_77:
    LODWORD(v407) = 0;
LABEL_78:
    QString::~QString(v404);
    v41 = QHashData::nextNode(v406.m128i_i64[0]);
    v58 = (unsigned int)v407 == 1;
    LODWORD(v407) = (unsigned int)v407 ^ 1;
    v406.m128i_i64[0] = v41;
  }
  while ( !v58 && v406.m128i_i64[1] != v41 );
LABEL_80:
  v59 = ptr;
  v60 = *((_DWORD *)ptr + 4);
  if ( !v60 || v60 != -1 && (v61 = _InterlockedSub((volatile signed __int32 *)ptr + 4, 1u), v59 = ptr, !v61) )
  {
    QHashData::free_helper(v59);
    v62 = v398;
    v63 = *((_DWORD *)v398 + 4);
    v64 = (volatile signed __int32 *)((char *)v398 + 16);
    if ( v63 )
      goto LABEL_84;
    goto LABEL_535;
  }
  v62 = v398;
  v63 = *((_DWORD *)v398 + 4);
  v64 = (volatile signed __int32 *)((char *)v398 + 16);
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
    v62 = v398;
    if ( !v65 )
      goto LABEL_535;
  }
LABEL_86:
  QString::~QString(v399);
  QJsonObject::~QJsonObject((QJsonObject *)v403);
  ptr = (void *)(a1 + 16);
  QWriteLocker::relock((QWriteLocker *)&ptr);
  QJsonDocument::operator=(a1 + 272, v408);
  QJsonObject::operator=(a1 + 280, v409);
  QJsonArray::operator=(a1 + 296, v410);
  QJsonArray::operator=(a1 + 312, v411);
  if ( ptr && ((unsigned __int8)ptr & 1) != 0 )
  {
    ptr = (void *)((unsigned __int64)ptr & 0xFFFFFFFFFFFFFFFELL);
    QReadWriteLock::unlock((QReadWriteLock *)ptr);
  }
  QMetaObject::activate((QMetaObject *)a1, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)7, 0, v66);
  v67 = 1;
  QJsonArray::~QJsonArray((QJsonArray *)v411);
LABEL_88:
  QJsonArray::~QJsonArray((QJsonArray *)v410);
  QJsonObject::~QJsonObject((QJsonObject *)v409);
  QJsonDocument::~QJsonDocument((QJsonDocument *)v408);
  return v67;
}
