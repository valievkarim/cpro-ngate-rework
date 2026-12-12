// EA 0x4dd620 _ZN9tunDevice15configureRoutesER5QListI8tunRouteEt
__int64 __fastcall tunDevice::configureRoutes(QObject *a1, __int64 a2, unsigned __int16 a3)
{
  _DWORD *v3; // rax
  QtPrivate::RefCount *v4; // rax
  __int64 v5; // rbx
  __int64 v6; // rdx
  __int64 v7; // rax
  int *v8; // rdx
  QString *v9; // rbx
  QString *v10; // rbp
  __m128i si128; // xmm1
  __int64 v12; // rsi
  __int64 v13; // r9
  __int64 v14; // rcx
  char *v15; // rdx
  __int64 v16; // rdx
  char *v17; // rax
  int v18; // edx
  volatile signed __int32 *v19; // rdi
  signed __int32 v20; // et0
  QtPrivate::RefCount *v21; // rdi
  int v22; // eax
  signed __int32 v23; // et0
  volatile signed __int32 *v24; // rdi
  int v25; // eax
  signed __int32 v26; // et0
  volatile signed __int32 *v27; // rdi
  int v28; // eax
  signed __int32 v29; // et0
  __int64 v30; // rdi
  signed __int32 v31; // et0
  QtPrivate::RefCount *v32; // rdi
  signed __int32 v33; // et0
  volatile signed __int32 *v34; // rdi
  int v35; // eax
  signed __int32 v36; // et0
  QtPrivate::RefCount **v37; // rax
  QtPrivate::RefCount *v38; // rdx
  _DWORD *v39; // rax
  __int64 v40; // r15
  __int64 v41; // rbx
  QString *v42; // r15
  char v43; // r9
  __int64 v44; // rax
  int v45; // edx
  int v46; // edx
  int v47; // edx
  __int64 v48; // rsi
  __m128i v49; // xmm0
  __int64 v50; // r9
  __int64 v51; // rcx
  __int64 v52; // rdx
  QtPrivate::RefCount *v53; // rdx
  QtPrivate::RefCount *v54; // rax
  int v55; // edx
  int v56; // edx
  int v57; // edx
  QtPrivate::RefCount *v58; // rdi
  signed __int32 v59; // et0
  QtPrivate::RefCount *v60; // rdi
  signed __int32 v61; // et0
  volatile signed __int32 *v62; // rdi
  int v63; // eax
  signed __int32 v64; // et0
  volatile signed __int32 *v65; // rdi
  volatile signed __int32 v66; // eax
  signed __int32 v67; // et0
  volatile signed __int32 *v68; // rdi
  int v69; // eax
  signed __int32 v70; // et0
  volatile signed __int32 *v71; // rdi
  int v72; // eax
  signed __int32 v73; // et0
  volatile signed __int32 *v74; // rdi
  int v75; // eax
  signed __int32 v76; // et0
  volatile signed __int32 *v77; // rdi
  volatile signed __int32 v78; // eax
  signed __int32 v79; // et0
  volatile signed __int32 *v80; // rdi
  volatile signed __int32 v81; // eax
  signed __int32 v82; // et0
  QObject *v83; // r15
  char v84; // r14
  QtPrivate::RefCount *v85; // rdi
  signed __int32 v86; // et0
  QtPrivate::RefCount *v87; // rdi
  signed __int32 v88; // et0
  QtPrivate::RefCount *v89; // rdi
  bool v90; // zf
  QtPrivate::RefCount *v91; // rax
  QHostAddress *v92; // rdi
  unsigned int v93; // r15d
  QtPrivate::RefCount *v94; // rdx
  __int64 v95; // rax
  bool v96; // cc
  QHostAddress *v97; // r15
  __int64 v98; // rbp
  __int64 v99; // rax
  __int64 v100; // rax
  void *v101; // rbx
  __int64 v102; // rbp
  __int64 v103; // rax
  QtPrivate::RefCount *v104; // rax
  void *v105; // r14
  _DWORD *v106; // r8
  _DWORD *v107; // rax
  __int64 v108; // r15
  __int64 v109; // rbx
  __int64 v110; // r15
  char v111; // r9
  __int64 v112; // rax
  __int64 v113; // r8
  QtPrivate::RefCount **v114; // r15
  volatile signed __int32 *v115; // rdx
  int v116; // edx
  int v117; // edx
  int v118; // edx
  int v119; // edx
  int v120; // edx
  QtPrivate::RefCount *v121; // rdi
  signed __int32 v122; // et0
  QMapDataBase *v123; // rdi
  QString *v124; // r15
  char v125; // al
  QString *v126; // rcx
  char v127; // r15
  int v128; // edx
  int v129; // edx
  int v130; // edx
  int v131; // edx
  int v132; // edx
  QtPrivate::RefCount *v133; // rax
  void *v134; // r15
  char v135; // r15
  QDebug *v136; // rbx
  void *v138; // r14
  __int64 v139; // rdi
  int v140; // r8d
  char v141; // r8
  __int64 Node; // rax
  QtPrivate::RefCount *v143; // rdi
  QtPrivate::RefCount *v144; // rdi
  int *v145; // r14
  __int64 v146; // rbx
  __int64 v147; // r13
  __int64 v148; // rax
  QObject *v149; // rbx
  const QHostAddress **v150; // r13
  __int64 v151; // r15
  __int64 v152; // rcx
  QHostAddress **v153; // r12
  QHostAddress *v154; // rax
  const QHostAddress *v155; // rbx
  QHostAddress *v156; // rbp
  volatile signed __int32 *v157; // rdx
  __m128i v158; // [rsp+0h] [rbp-1E8h] BYREF
  QHostAddress *v159; // [rsp+10h] [rbp-1D8h] BYREF
  QHostAddress *v160; // [rsp+18h] [rbp-1D0h]
  void *v161; // [rsp+20h] [rbp-1C8h]
  QObject *v162; // [rsp+28h] [rbp-1C0h]
  char *v163; // [rsp+30h] [rbp-1B8h]
  void *v164; // [rsp+38h] [rbp-1B0h]
  _QWORD *v165; // [rsp+40h] [rbp-1A8h]
  QHostAddress *v166; // [rsp+48h] [rbp-1A0h]
  __m128 v167; // [rsp+50h] [rbp-198h] BYREF
  void *v168; // [rsp+60h] [rbp-188h]
  unsigned __int16 v169; // [rsp+6Eh] [rbp-17Ah]
  __int64 v170; // [rsp+70h] [rbp-178h]
  QString *v171; // [rsp+78h] [rbp-170h]
  QString *v172; // [rsp+80h] [rbp-168h]
  void *v173; // [rsp+88h] [rbp-160h]
  int *v174; // [rsp+90h] [rbp-158h]
  QtPrivate::RefCount **v175; // [rsp+98h] [rbp-150h]
  int v176[2]; // [rsp+A8h] [rbp-140h] BYREF
  QtPrivate::RefCount *v177; // [rsp+B0h] [rbp-138h] BYREF
  QtPrivate::RefCount *v178; // [rsp+B8h] [rbp-130h] BYREF
  _DWORD *v179; // [rsp+C0h] [rbp-128h] BYREF
  volatile signed __int32 *v180; // [rsp+C8h] [rbp-120h] BYREF
  volatile signed __int32 *v181; // [rsp+D0h] [rbp-118h] BYREF
  volatile signed __int32 *v182; // [rsp+D8h] [rbp-110h] BYREF
  QtPrivate::RefCount *v183; // [rsp+E0h] [rbp-108h] BYREF
  unsigned int v184; // [rsp+E8h] [rbp-100h]
  __m128i v185; // [rsp+F0h] [rbp-F8h] BYREF
  __int64 v186; // [rsp+100h] [rbp-E8h]
  _QWORD v187[4]; // [rsp+110h] [rbp-D8h] BYREF
  _QWORD v188[4]; // [rsp+130h] [rbp-B8h] BYREF
  __m128i v189; // [rsp+150h] [rbp-98h] BYREF
  __int64 v190; // [rsp+160h] [rbp-88h]
  QtPrivate::RefCount *v191[4]; // [rsp+170h] [rbp-78h] BYREF
  QtPrivate::RefCount *v192; // [rsp+190h] [rbp-58h] BYREF
  __int64 v193; // [rsp+198h] [rbp-50h]
  __int64 v194; // [rsp+1A0h] [rbp-48h]
  char *v195; // [rsp+1A8h] [rbp-40h]

  v162 = a1;
  *(_QWORD *)v176 = QListData::shared_null;
  v3 = *(_DWORD **)a2;
  v175 = (QtPrivate::RefCount **)a2;
  v169 = a3;
  if ( *v3 > 1u )
  {
    v139 = a2;
    a2 = (unsigned int)v3[1];
    v174 = v176;
    QList<tunRoute>::detach_helper(v139, a2);
  }
  v4 = *v175;
  v5 = (__int64)*v175 + 8 * *((int *)*v175 + 2) + 16;
  if ( *(_DWORD *)*v175 > 1u )
  {
    a2 = *((unsigned int *)v4 + 1);
    v174 = v176;
    QList<tunRoute>::detach_helper(v175, a2);
    v4 = *v175;
  }
  v6 = *((int *)v4 + 3);
  v158.m128i_i64[1] = v5;
  v7 = (__int64)v4 + 8 * v6 + 16;
  v8 = v176;
  v170 = v7;
  v174 = v176;
  if ( v5 == v7 )
  {
    v165 = &tunDevice::mNetworkManagerConsolePath;
LABEL_85:
    if ( !*(_DWORD *)(*v165 + 4LL) )
    {
LABEL_86:
      v89 = *v175;
      if ( *((QtPrivate::RefCount **)v162 + 279) == *v175 )
      {
        v93 = 1;
      }
      else
      {
        v183 = *v175;
        v90 = (unsigned __int8)QtPrivate::RefCount::ref(v89) == 0;
        v91 = v183;
        if ( v90 )
        {
          a2 = *((unsigned int *)v183 + 1);
          v160 = (QHostAddress *)&v183;
          QListData::detach((QListData *)&v183, a2);
          v150 = (const QHostAddress **)((char *)*v175 + 8 * *((int *)*v175 + 2) + 16);
          v91 = v183;
          v151 = (__int64)v183 + 8 * *((int *)v183 + 3) + 16;
          v152 = (__int64)v183 + 8 * *((int *)v183 + 2) + 16;
          v158.m128i_i64[0] = v152;
          if ( v151 != v152 )
          {
            v153 = (QHostAddress **)v152;
            do
            {
              while ( 1 )
              {
                v154 = (QHostAddress *)operator new(0x20u);
                v155 = *v150;
                v156 = v154;
                QHostAddress::QHostAddress(v154, *v150);
                QHostAddress::QHostAddress((QHostAddress *)((char *)v156 + 8), (const QHostAddress *)((char *)v155 + 8));
                a2 = (__int64)v155 + 16;
                QHostAddress::QHostAddress(
                  (QHostAddress *)((char *)v156 + 16),
                  (const QHostAddress *)((char *)v155 + 16));
                v157 = *((volatile signed __int32 **)v155 + 3);
                *((_QWORD *)v156 + 3) = v157;
                if ( (unsigned int)(*v157 + 1) > 1 )
                  break;
                *v153++ = v156;
                ++v150;
                if ( (QHostAddress **)v151 == v153 )
                  goto LABEL_190;
              }
              _InterlockedAdd(v157, 1u);
              *v153++ = v156;
              ++v150;
            }
            while ( v153 != (QHostAddress **)v151 );
LABEL_190:
            v91 = v183;
          }
        }
        else
        {
          v160 = (QHostAddress *)&v183;
        }
        v92 = v160;
        v93 = 1;
        v94 = *((QtPrivate::RefCount **)v162 + 279);
        *((_QWORD *)v162 + 279) = v91;
        v183 = v94;
        QList<tunRoute>::~QList(v92);
      }
      goto LABEL_166;
    }
    v145 = v174;
    QList<QString>::detach(v174);
    v146 = *(_QWORD *)v176 + 8LL * *(int *)(*(_QWORD *)v176 + 8LL) + 16;
    QList<QString>::detach(v145);
    v147 = *(_QWORD *)v176 + 8LL * *(int *)(*(_QWORD *)v176 + 12LL) + 16;
    if ( v146 == v147 )
    {
LABEL_183:
      if ( !*((_BYTE *)v162 + 2272) )
        goto LABEL_86;
      v189.m128i_i64[0] = (__int64)QListData::shared_null;
      QList<QString>::append(&v189, v165);
      QString::QString((QString *)v191, "device");
      QList<QString>::append(&v189, v191);
      QString::QString((QString *)&v192, "reapply");
      QList<QString>::append(&v189, &v192);
      v149 = v162;
      QList<QString>::append(&v189, (char *)v162 + 64);
      QString::~QString(&v192);
      QString::~QString(v191);
      QList<QString>::QList(&v192, &v189);
      a2 = (__int64)v149;
      v93 = tunDevice::execCmd((QListData *)&v192, v149);
      QList<QString>::~QList(&v192, v149);
      if ( (_BYTE)v93 )
      {
        QList<QString>::~QList(&v189, v149);
        goto LABEL_86;
      }
    }
    else
    {
      while ( 1 )
      {
        v189.m128i_i64[0] = (__int64)QListData::shared_null;
        QList<QString>::append(&v189, v165);
        QString::QString((QString *)v191, "device");
        QList<QString>::append(&v189, v191);
        QString::QString((QString *)&v192, "reapply");
        QList<QString>::append(&v189, &v192);
        QList<QString>::append(&v189, v146);
        QString::~QString(&v192);
        QString::~QString(v191);
        QList<QString>::QList(&v192, &v189);
        a2 = (__int64)v162;
        v93 = tunDevice::execCmd((QListData *)&v192, v162);
        QList<QString>::~QList(&v192, a2);
        if ( !(_BYTE)v93 )
          break;
        QList<QString>::~QList(&v189, a2);
        v146 += 8;
        if ( v147 == v146 )
          goto LABEL_183;
      }
    }
    QList<QString>::~QList(&v189, a2);
    goto LABEL_166;
  }
  v159 = (QHostAddress *)v188;
  v158.m128i_i64[0] = (__int64)v191;
  v166 = (QHostAddress *)v187;
  v167 = _mm_loadh_ps((const double *)&v159);
  while ( 2 )
  {
    v9 = *(QString **)v158.m128i_i64[1];
    v179 = QListData::shared_null;
    v189.m128i_i64[0] = QString::fromAscii_helper((QString *)"%1/%2", (const char *)5, (int)v8);
    v163 = (char *)v9 + 8;
    QHostAddress::toString((QHostAddress *)v158.m128i_i64[0]);
    v10 = (QString *)&v192;
    QHostAddress::toString((QHostAddress *)&v192);
    si128 = _mm_load_si128((const __m128i *)&v167);
    v161 = &v182;
    v12 = *(int *)(v189.m128i_i64[0] + 4);
    v13 = *(_QWORD *)(v189.m128i_i64[0] + 16) + v189.m128i_i64[0];
    v14 = *((int *)v191[0] + 1);
    v15 = (char *)v191[0] + *((_QWORD *)v191[0] + 2);
    LOBYTE(v188[0]) = 2;
    v188[2] = v15;
    v188[1] = v14;
    v16 = *((int *)v192 + 1);
    v17 = (char *)v192 + *((_QWORD *)v192 + 2);
    LOBYTE(v187[0]) = 2;
    v187[2] = v17;
    v187[1] = v16;
    v186 = 0;
    v164 = &v185;
    v185 = si128;
    QtPrivate::argToQString(&v182, v12, v13, 2, &v185);
    v160 = (QHostAddress *)&v183;
    QHostAddress::parseSubnet((QHostAddress *)&v183, (const QString *)&v182);
    v19 = v182;
    if ( *v182 && (*v182 == -1 || (v20 = _InterlockedSub(v182, 1u), v19 = v182, v20)) )
    {
      v21 = v192;
      v22 = *(_DWORD *)v192;
      if ( !*(_DWORD *)v192 )
        goto LABEL_91;
    }
    else
    {
      QArrayData::deallocate(v19, 2, 8);
      v21 = v192;
      v22 = *(_DWORD *)v192;
      if ( !*(_DWORD *)v192 )
        goto LABEL_91;
    }
    if ( v22 == -1 || (v23 = _InterlockedSub((volatile signed __int32 *)v21, 1u), v21 = v192, v23) )
    {
      v24 = (volatile signed __int32 *)v191[0];
      v25 = *(_DWORD *)v191[0];
      if ( !*(_DWORD *)v191[0] )
        goto LABEL_92;
      goto LABEL_14;
    }
LABEL_91:
    QArrayData::deallocate(v21, 2, 8);
    v24 = (volatile signed __int32 *)v191[0];
    v25 = *(_DWORD *)v191[0];
    if ( !*(_DWORD *)v191[0] )
      goto LABEL_92;
LABEL_14:
    if ( v25 != -1 )
    {
      v26 = _InterlockedSub(v24, 1u);
      v24 = (volatile signed __int32 *)v191[0];
      if ( !v26 )
      {
LABEL_92:
        QArrayData::deallocate(v24, 2, 8);
        v27 = (volatile signed __int32 *)v189.m128i_i64[0];
        v28 = *(_DWORD *)v189.m128i_i64[0];
        if ( !*(_DWORD *)v189.m128i_i64[0] )
          goto LABEL_93;
        goto LABEL_17;
      }
    }
    v27 = (volatile signed __int32 *)v189.m128i_i64[0];
    v28 = *(_DWORD *)v189.m128i_i64[0];
    if ( !*(_DWORD *)v189.m128i_i64[0] )
      goto LABEL_93;
LABEL_17:
    if ( v28 == -1 || (v29 = _InterlockedSub(v27, 1u), v27 = (volatile signed __int32 *)v189.m128i_i64[0], v29) )
    {
      if ( v184 > 0x20 )
        goto LABEL_94;
      goto LABEL_20;
    }
LABEL_93:
    QArrayData::deallocate(v27, 2, 8);
    if ( v184 > 0x20 )
    {
LABEL_94:
      v192 = (QtPrivate::RefCount *)2;
      v193 = 0;
      v194 = 0;
      v195 = "default";
      QMessageLogger::critical(v159);
      v95 = v188[0];
      v96 = *(_DWORD *)(v188[0] + 40LL) <= 1;
      *(_BYTE *)(v188[0] + 32LL) = 0;
      if ( !v96 )
        *(_DWORD *)(v95 + 72) |= 1u;
      v97 = v159;
      v98 = QDebug::operator<<(v159, "Bad route netmask (");
      QHostAddress::toString((QHostAddress *)&v189);
      v99 = QDebug::operator<<(v98, v189.m128i_i64[0]);
      v100 = QDebug::operator<<(v99, "/");
      v101 = (void *)v158.m128i_i64[0];
      v102 = v100;
      QHostAddress::toString((QHostAddress *)v158.m128i_i64[0]);
      v103 = QDebug::operator<<(v102, v191[0]);
      a2 = (__int64)")";
      QDebug::operator<<(v103, ")");
      QString::~QString(v101);
      QString::~QString(&v189);
      QDebug::~QDebug(v97);
      goto LABEL_165;
    }
LABEL_20:
    v191[0] = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"%1/%2", (const char *)5, v18);
    QHostAddress::toString((QHostAddress *)&v192);
    QString::arg(&v189, v158.m128i_i64[0], &v192, 0, 32);
    v168 = &v178;
    QString::arg(&v178, &v189, (int)v184, 0, 10, 32);
    v30 = v189.m128i_i64[0];
    if ( !*(_DWORD *)v189.m128i_i64[0]
      || *(_DWORD *)v189.m128i_i64[0] != -1
      && (v31 = _InterlockedSub((volatile signed __int32 *)v189.m128i_i64[0], 1u), v30 = v189.m128i_i64[0], !v31) )
    {
      QArrayData::deallocate(v30, 2, 8);
    }
    v32 = v192;
    if ( *(_DWORD *)v192
      && (*(_DWORD *)v192 == -1 || (v33 = _InterlockedSub((volatile signed __int32 *)v192, 1u), v32 = v192, v33)) )
    {
      v34 = (volatile signed __int32 *)v191[0];
      v35 = *(_DWORD *)v191[0];
      if ( *(_DWORD *)v191[0] )
      {
LABEL_27:
        if ( v35 == -1 )
          goto LABEL_29;
        v36 = _InterlockedSub(v34, 1u);
        v34 = (volatile signed __int32 *)v191[0];
        if ( v36 )
          goto LABEL_29;
      }
    }
    else
    {
      QArrayData::deallocate(v32, 2, 8);
      v34 = (volatile signed __int32 *)v191[0];
      v35 = *(_DWORD *)v191[0];
      if ( *(_DWORD *)v191[0] )
        goto LABEL_27;
    }
    QArrayData::deallocate(v34, 2, 8);
LABEL_29:
    v37 = (QtPrivate::RefCount **)((char *)v9 + 24);
    if ( !*(_DWORD *)(*((_QWORD *)v9 + 3) + 4LL) )
      v37 = (QtPrivate::RefCount **)((char *)v162 + 64);
    v38 = *v37;
    v177 = v38;
    if ( (unsigned int)(*(_DWORD *)v38 + 1) > 1 )
      _InterlockedAdd((volatile signed __int32 *)v38, 1u);
    v165 = &tunDevice::mNetworkManagerConsolePath;
    if ( !*(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL)
      || *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) && !(unsigned __int8)operator==(&v177, (char *)v162 + 64) )
    {
      if ( *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
      {
        QList<QString>::append(&v179, &tunDevice::mIpRoute2Path);
        v180 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"route", (const char *)5, v45);
        QList<QString>::append(&v179, &v180);
        v181 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"add", (const char *)3, v46);
        v171 = (QString *)&v181;
        QList<QString>::append(&v179, &v181);
        v185.m128i_i64[0] = QString::fromAscii_helper((QString *)"%1/%2", (const char *)5, v47);
        QHostAddress::toString(v166);
        QHostAddress::toString(v159);
        v48 = *(int *)(v185.m128i_i64[0] + 4);
        v49 = _mm_unpacklo_epi64(_mm_loadl_epi64(&v158), (__m128i)(unsigned __int64)&v192);
        v50 = *(_QWORD *)(v185.m128i_i64[0] + 16) + v185.m128i_i64[0];
        v51 = *(int *)(v187[0] + 4LL);
        v52 = *(_QWORD *)(v187[0] + 16LL) + v187[0];
        LOBYTE(v192) = 2;
        v194 = v52;
        v193 = v51;
        v53 = (QtPrivate::RefCount *)*(int *)(v188[0] + 4LL);
        v54 = (QtPrivate::RefCount *)(*(_QWORD *)(v188[0] + 16LL) + v188[0]);
        LOBYTE(v191[0]) = 2;
        v191[1] = v53;
        v191[2] = v54;
        v190 = 0;
        v189 = v49;
        QtPrivate::argToQString(v161, v48, v50, 2, &v189);
        QList<QString>::append(&v179, v161);
        v189.m128i_i64[0] = QString::fromAscii_helper((QString *)"via", (const char *)3, v55);
        QList<QString>::append(&v179, &v189);
        QHostAddress::toString((QHostAddress *)v158.m128i_i64[0]);
        QList<QString>::append(&v179, v158.m128i_i64[0]);
        v192 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"dev", (const char *)3, v56);
        QList<QString>::append(&v179, &v192);
        QList<QString>::append(&v179, &v177);
        v58 = v192;
        if ( !*(_DWORD *)v192
          || *(_DWORD *)v192 != -1 && (v59 = _InterlockedSub((volatile signed __int32 *)v192, 1u), v58 = v192, !v59) )
        {
          QArrayData::deallocate(v58, 2, 8);
        }
        v60 = v191[0];
        if ( *(_DWORD *)v191[0]
          && (*(_DWORD *)v191[0] == -1
           || (v61 = _InterlockedSub((volatile signed __int32 *)v191[0], 1u), v60 = v191[0], v61)) )
        {
          v62 = (volatile signed __int32 *)v189.m128i_i64[0];
          v63 = *(_DWORD *)v189.m128i_i64[0];
          if ( !*(_DWORD *)v189.m128i_i64[0] )
            goto LABEL_103;
        }
        else
        {
          QArrayData::deallocate(v60, 2, 8);
          v62 = (volatile signed __int32 *)v189.m128i_i64[0];
          v63 = *(_DWORD *)v189.m128i_i64[0];
          if ( !*(_DWORD *)v189.m128i_i64[0] )
            goto LABEL_103;
        }
        if ( v63 == -1 || (v64 = _InterlockedSub(v62, 1u), v62 = (volatile signed __int32 *)v189.m128i_i64[0], v64) )
        {
          v65 = v182;
          v66 = *v182;
          if ( !*v182 )
            goto LABEL_104;
LABEL_58:
          if ( v66 == -1 || (v67 = _InterlockedSub(v65, 1u), v65 = v182, v67) )
          {
            v68 = (volatile signed __int32 *)v188[0];
            v69 = *(_DWORD *)v188[0];
            if ( !*(_DWORD *)v188[0] )
              goto LABEL_105;
LABEL_61:
            if ( v69 == -1 || (v70 = _InterlockedSub(v68, 1u), v68 = (volatile signed __int32 *)v188[0], v70) )
            {
              v71 = (volatile signed __int32 *)v187[0];
              v72 = *(_DWORD *)v187[0];
              if ( !*(_DWORD *)v187[0] )
                goto LABEL_106;
LABEL_64:
              if ( v72 == -1 || (v73 = _InterlockedSub(v71, 1u), v71 = (volatile signed __int32 *)v187[0], v73) )
              {
                v74 = (volatile signed __int32 *)v185.m128i_i64[0];
                v75 = *(_DWORD *)v185.m128i_i64[0];
                if ( !*(_DWORD *)v185.m128i_i64[0] )
                  goto LABEL_107;
LABEL_67:
                if ( v75 == -1
                  || (v76 = _InterlockedSub(v74, 1u), v74 = (volatile signed __int32 *)v185.m128i_i64[0], v76) )
                {
                  v77 = v181;
                  v78 = *v181;
                  if ( !*v181 )
                    goto LABEL_108;
LABEL_70:
                  if ( v78 == -1 || (v79 = _InterlockedSub(v77, 1u), v77 = v181, v79) )
                  {
                    v80 = v180;
                    v81 = *v180;
                    if ( !*v180 )
                      goto LABEL_109;
LABEL_73:
                    if ( v81 == -1 || (v82 = _InterlockedSub(v80, 1u), v80 = v180, v82) )
                    {
                      if ( !v169 )
                        goto LABEL_76;
LABEL_110:
                      v104 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"metric", (const char *)6, v57);
                      v105 = (void *)v158.m128i_i64[0];
                      v191[0] = v104;
                      QList<QString>::append(&v179, v158.m128i_i64[0]);
                      QString::number((QString *)&v192, v169, 10);
                      QList<QString>::append(&v179, &v192);
                      QString::~QString(&v192);
                      QString::~QString(v105);
                      goto LABEL_76;
                    }
LABEL_109:
                    QArrayData::deallocate(v80, 2, 8);
                    if ( !v169 )
                      goto LABEL_76;
                    goto LABEL_110;
                  }
LABEL_108:
                  QArrayData::deallocate(v77, 2, 8);
                  v80 = v180;
                  v81 = *v180;
                  if ( !*v180 )
                    goto LABEL_109;
                  goto LABEL_73;
                }
LABEL_107:
                QArrayData::deallocate(v74, 2, 8);
                v77 = v181;
                v78 = *v181;
                if ( !*v181 )
                  goto LABEL_108;
                goto LABEL_70;
              }
LABEL_106:
              QArrayData::deallocate(v71, 2, 8);
              v74 = (volatile signed __int32 *)v185.m128i_i64[0];
              v75 = *(_DWORD *)v185.m128i_i64[0];
              if ( !*(_DWORD *)v185.m128i_i64[0] )
                goto LABEL_107;
              goto LABEL_67;
            }
LABEL_105:
            QArrayData::deallocate(v68, 2, 8);
            v71 = (volatile signed __int32 *)v187[0];
            v72 = *(_DWORD *)v187[0];
            if ( !*(_DWORD *)v187[0] )
              goto LABEL_106;
            goto LABEL_64;
          }
LABEL_104:
          QArrayData::deallocate(v65, 2, 8);
          v68 = (volatile signed __int32 *)v188[0];
          v69 = *(_DWORD *)v188[0];
          if ( !*(_DWORD *)v188[0] )
            goto LABEL_105;
          goto LABEL_61;
        }
LABEL_103:
        QArrayData::deallocate(v62, 2, 8);
        v65 = v182;
        v66 = *v182;
        if ( !*v182 )
          goto LABEL_104;
        goto LABEL_58;
      }
      v136 = (QDebug *)v158.m128i_i64[0];
      v192 = (QtPrivate::RefCount *)2;
      v193 = 0;
      v195 = "default";
      v194 = 0;
      QMessageLogger::critical((QMessageLogger *)v158.m128i_i64[0]);
      a2 = (__int64)"Nor nmcli, nor iproute2 wasn't found. Tunnel route wasn't configured.";
      QDebug::operator<<(v136, "Nor nmcli, nor iproute2 wasn't found. Tunnel route wasn't configured.");
LABEL_163:
      QDebug::~QDebug(v136);
      goto LABEL_164;
    }
    if ( *tunDevice::mNetworkManagerDeviceToConnection > 1u )
      QMap<QString,QString>::detach_helper(&tunDevice::mNetworkManagerDeviceToConnection);
    v171 = (QString *)(tunDevice::mNetworkManagerDeviceToConnection + 2);
    if ( *tunDevice::mNetworkManagerDeviceToConnection > 1u )
      QMap<QString,QString>::detach_helper(&tunDevice::mNetworkManagerDeviceToConnection);
    v39 = tunDevice::mNetworkManagerDeviceToConnection;
    v40 = *((_QWORD *)tunDevice::mNetworkManagerDeviceToConnection + 2);
    if ( !v40 )
      goto LABEL_125;
    v172 = v9;
    v41 = v40;
    v42 = nullptr;
    v173 = &v192;
    while ( 1 )
    {
      v43 = operator<(v41 + 24, &v177);
      v44 = *(_QWORD *)(v41 + 8);
      if ( v43 )
        break;
      v42 = (QString *)v41;
      if ( !v44 )
      {
        v106 = (_DWORD *)(v41 + 24);
        v9 = v172;
        v10 = (QString *)v173;
        goto LABEL_113;
      }
LABEL_42:
      v41 = v44;
    }
    if ( *(_QWORD *)(v41 + 16) )
    {
      v44 = *(_QWORD *)(v41 + 16);
      goto LABEL_42;
    }
    v9 = v172;
    v10 = (QString *)v173;
    if ( !v42 )
      goto LABEL_124;
    v106 = (_DWORD *)((char *)v42 + 24);
LABEL_113:
    if ( !(unsigned __int8)operator<(&v177, v106) )
      goto LABEL_114;
LABEL_124:
    v39 = tunDevice::mNetworkManagerDeviceToConnection;
LABEL_125:
    v42 = (QString *)(v39 + 2);
LABEL_114:
    if ( v171 == v42 )
    {
      v136 = (QDebug *)v158.m128i_i64[0];
      v192 = (QtPrivate::RefCount *)2;
      v193 = 0;
      v195 = "default";
      v194 = 0;
      QMessageLogger::critical((QMessageLogger *)v158.m128i_i64[0]);
      *((_BYTE *)v191[0] + 32) = 0;
      v148 = QDebug::operator<<(v136, "Unable to find Network Manager connection name for device ");
      a2 = (__int64)v177;
      QDebug::operator<<(v148, v177);
      goto LABEL_163;
    }
    if ( *tunDevice::mNetworkManagerDeviceToConnection > 1u )
      QMap<QString,QString>::detach_helper(&tunDevice::mNetworkManagerDeviceToConnection);
    v107 = tunDevice::mNetworkManagerDeviceToConnection;
    v108 = *((_QWORD *)tunDevice::mNetworkManagerDeviceToConnection + 2);
    if ( !v108 )
      goto LABEL_148;
    v171 = v9;
    v109 = v108;
    v110 = 0;
    v172 = v10;
    while ( 2 )
    {
      v111 = operator<(v109 + 24, &v177);
      v112 = *(_QWORD *)(v109 + 8);
      if ( !v111 )
      {
        v110 = v109;
        if ( !v112 )
        {
          v113 = v109 + 24;
          v9 = v171;
          v10 = v172;
          goto LABEL_129;
        }
        goto LABEL_120;
      }
      if ( *(_QWORD *)(v109 + 16) )
      {
        v112 = *(_QWORD *)(v109 + 16);
LABEL_120:
        v109 = v112;
        continue;
      }
      break;
    }
    v9 = v171;
    v10 = v172;
    if ( !v110 )
      goto LABEL_147;
    v113 = v110 + 24;
LABEL_129:
    v114 = (QtPrivate::RefCount **)(v110 + 32);
    if ( !(unsigned __int8)operator<(&v177, v113) )
      goto LABEL_130;
LABEL_147:
    v107 = tunDevice::mNetworkManagerDeviceToConnection;
LABEL_148:
    v192 = (QtPrivate::RefCount *)&QArrayData::shared_null;
    if ( *v107 > 1u )
      QMap<QString,QString>::detach_helper(&tunDevice::mNetworkManagerDeviceToConnection);
    v171 = nullptr;
    v123 = (QMapDataBase *)tunDevice::mNetworkManagerDeviceToConnection;
    v124 = *((QString **)tunDevice::mNetworkManagerDeviceToConnection + 2);
    if ( v124 )
    {
      while ( 1 )
      {
        while ( 1 )
        {
          v125 = operator<((char *)v124 + 24, &v177);
          v126 = *((QString **)v124 + 1);
          if ( v125 )
            break;
          v171 = v124;
          if ( !v126 )
          {
            v140 = 1;
            goto LABEL_168;
          }
          v124 = v126;
        }
        if ( !*((_QWORD *)v124 + 2) )
          break;
        v124 = *((QString **)v124 + 2);
      }
      v140 = 0;
      if ( !v171 )
      {
        v141 = 0;
        v123 = (QMapDataBase *)tunDevice::mNetworkManagerDeviceToConnection;
        goto LABEL_170;
      }
LABEL_168:
      LODWORD(v172) = v140;
      if ( (unsigned __int8)operator<(&v177, (char *)v171 + 24) )
      {
        v141 = (char)v172;
        v123 = (QMapDataBase *)tunDevice::mNetworkManagerDeviceToConnection;
        goto LABEL_170;
      }
      v114 = (QtPrivate::RefCount **)((char *)v171 + 32);
      QString::operator=((char *)v171 + 32, v10);
    }
    else
    {
      v124 = (QString *)(tunDevice::mNetworkManagerDeviceToConnection + 2);
      v141 = 1;
LABEL_170:
      Node = QMapDataBase::createNode(v123, 40, 8, v124, v141);
      v143 = v177;
      v114 = (QtPrivate::RefCount **)(Node + 32);
      *(_QWORD *)(Node + 24) = v177;
      QtPrivate::RefCount::ref(v143);
      v144 = v192;
      *v114 = v192;
      QtPrivate::RefCount::ref(v144);
    }
    QString::~QString(v10);
LABEL_130:
    v115 = (volatile signed __int32 *)*v114;
    v182 = v115;
    if ( (unsigned int)(*v115 + 1) > 1 )
      _InterlockedAdd(v115, 1u);
    v189.m128i_i64[0] = QString::fromAscii_helper((QString *)"0.0.0.0", (const char *)7, (int)v115);
    QHostAddress::QHostAddress(v159, (const QString *)&v189);
    LOBYTE(v171) = QHostAddress::operator==(v9, v159);
    if ( !(_BYTE)v171 )
    {
      QHostAddress::~QHostAddress(v159);
      QString::~QString(&v189);
      goto LABEL_134;
    }
    v192 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"128.0.0.0", (const char *)9, v116);
    QHostAddress::QHostAddress((QHostAddress *)v158.m128i_i64[0], v10);
    v127 = QHostAddress::operator==(v163, v158.m128i_i64[0]);
    QHostAddress::~QHostAddress((QHostAddress *)v158.m128i_i64[0]);
    QString::~QString(v10);
    QHostAddress::~QHostAddress(v159);
    QString::~QString(&v189);
    if ( v127 )
    {
      QList<QString>::append(&v179, v165);
      v185.m128i_i64[0] = QString::fromAscii_helper((QString *)"connection", (const char *)0xA, v128);
      QList<QString>::append(&v179, v164);
      v187[0] = QString::fromAscii_helper((QString *)"modify", (const char *)6, v129);
      QList<QString>::append(&v179, v166);
      QList<QString>::append(&v179, v161);
      v188[0] = QString::fromAscii_helper((QString *)"ipv4.route-metric", (const char *)0x11, v130);
      QList<QString>::append(&v179, v159);
      v189.m128i_i64[0] = QString::fromAscii_helper((QString *)"50", (const char *)2, v131);
      QList<QString>::append(&v179, &v189);
      v133 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"ipv4.gateway", (const char *)0xC, v132);
      v134 = (void *)v158.m128i_i64[0];
      v191[0] = v133;
      QList<QString>::append(&v179, v158.m128i_i64[0]);
      QHostAddress::toString(v10);
      QList<QString>::append(&v179, v10);
      QString::~QString(v10);
      QString::~QString(v134);
      QString::~QString(&v189);
      QString::~QString(v159);
      QString::~QString(v166);
      QString::~QString(v164);
      goto LABEL_143;
    }
LABEL_134:
    v189.m128i_i64[0] = QString::fromAscii_helper((QString *)"128.0.0.0", (const char *)9, v117);
    QHostAddress::QHostAddress(v159, (const QString *)&v189);
    LOBYTE(v171) = QHostAddress::operator==(v9, v159);
    if ( (_BYTE)v171 )
    {
      QString::QString(v10, "128.0.0.0");
      QHostAddress::QHostAddress((QHostAddress *)v158.m128i_i64[0], v10);
      a2 = v158.m128i_i64[0];
      v135 = QHostAddress::operator==(v163, v158.m128i_i64[0]);
      QHostAddress::~QHostAddress((QHostAddress *)v158.m128i_i64[0]);
      QString::~QString(v10);
      QHostAddress::~QHostAddress(v159);
      QString::~QString(&v189);
      if ( !v135 )
        goto LABEL_136;
      QString::~QString(v161);
      QString::~QString(&v177);
      QString::~QString(v168);
      QHostAddress::~QHostAddress(v160);
      QList<QString>::~QList(&v179, a2);
LABEL_84:
      v158.m128i_i64[1] += 8;
      if ( v170 == v158.m128i_i64[1] )
        goto LABEL_85;
      continue;
    }
    break;
  }
  QHostAddress::~QHostAddress(v159);
  QString::~QString(&v189);
LABEL_136:
  QList<QString>::append(&v179, v165);
  v185.m128i_i64[0] = QString::fromAscii_helper((QString *)"connection", (const char *)0xA, v118);
  QList<QString>::append(&v179, v164);
  v187[0] = QString::fromAscii_helper((QString *)"modify", (const char *)6, v119);
  QList<QString>::append(&v179, v166);
  QList<QString>::append(&v179, v161);
  v188[0] = QString::fromAscii_helper((QString *)"+ipv4.routes", (const char *)0xC, v120);
  QList<QString>::append(&v179, v159);
  QHostAddress::toString((QHostAddress *)&v189);
  v191[0] = v178;
  if ( (unsigned int)(*(_DWORD *)v178 + 1) > 1 )
    _InterlockedAdd((volatile signed __int32 *)v178, 1u);
  QString::fromUtf8_helper(v10, " ", 1);
  QString::append((QString *)v158.m128i_i64[0], v10);
  v121 = v192;
  if ( !*(_DWORD *)v192
    || *(_DWORD *)v192 != -1 && (v122 = _InterlockedSub((volatile signed __int32 *)v192, 1u), v121 = v192, !v122) )
  {
    QArrayData::deallocate(v121, 2, 8);
  }
  v192 = v191[0];
  QtPrivate::RefCount::ref(v191[0]);
  QString::append(v10, (const QString *)&v189);
  QList<QString>::append(&v179, v10);
  QString::~QString(v10);
  QString::~QString((void *)v158.m128i_i64[0]);
  QString::~QString(&v189);
  QString::~QString(v159);
  QString::~QString(v166);
  QString::~QString(v164);
  if ( v169 )
  {
    v138 = (void *)v158.m128i_i64[0];
    QString::QString((QString *)v158.m128i_i64[0], "ipv4.route-metric");
    QList<QString>::append(&v179, v138);
    QString::number(v10, v169, 10);
    QList<QString>::append(&v179, v10);
    QString::~QString(v10);
    QString::~QString(v138);
  }
LABEL_143:
  if ( !(unsigned __int8)operator==(&v177, (char *)v162 + 64) )
    QList<QString>::append(v174, &v177);
  QString::~QString(v161);
LABEL_76:
  QList<QString>::QList(v10, &v179);
  v83 = v162;
  a2 = (__int64)v162;
  v84 = tunDevice::execCmd(v10, v162);
  QList<QString>::~QList(v10, a2);
  if ( v84 )
  {
    a2 = (__int64)v9;
    QList<tunRoute>::append((char *)v83 + 2232, v9);
    v85 = v177;
    if ( !*(_DWORD *)v177
      || *(_DWORD *)v177 != -1 && (v86 = _InterlockedSub((volatile signed __int32 *)v177, 1u), v85 = v177, !v86) )
    {
      a2 = 2;
      QArrayData::deallocate(v85, 2, 8);
    }
    v87 = v178;
    if ( !*(_DWORD *)v178
      || *(_DWORD *)v178 != -1 && (v88 = _InterlockedSub((volatile signed __int32 *)v178, 1u), v87 = v178, !v88) )
    {
      a2 = 2;
      QArrayData::deallocate(v87, 2, 8);
    }
    QHostAddress::~QHostAddress(v160);
    QList<QString>::~QList(&v179, a2);
    goto LABEL_84;
  }
LABEL_164:
  QString::~QString(&v177);
  QString::~QString(v168);
LABEL_165:
  v93 = 0;
  QHostAddress::~QHostAddress(v160);
  QList<QString>::~QList(&v179, a2);
LABEL_166:
  QList<QString>::~QList(v174, a2);
  return v93;
}
