// EA 0x4df150 _ZN9tunDevice17deconfigureRoutesEv
__int64 __fastcall tunDevice::deconfigureRoutes(tunDevice *this, __int64 a2)
{
  __int64 v2; // rax
  int v3; // edx
  __int64 v4; // rcx
  QtPrivate::RefCount **v5; // rbp
  QtPrivate::RefCount **v6; // rbx
  __m128i v7; // xmm0
  __int64 v8; // rsi
  __int64 v9; // r9
  __int64 v10; // rcx
  char *v11; // rdx
  QtPrivate::RefCount *v12; // rdx
  QtPrivate::RefCount *v13; // rax
  int v14; // edx
  volatile signed __int32 *v15; // rdi
  signed __int32 v16; // et0
  volatile signed __int32 *v17; // rdi
  int v18; // eax
  signed __int32 v19; // et0
  volatile signed __int32 *v20; // rdi
  int v21; // eax
  signed __int32 v22; // et0
  volatile signed __int32 *v23; // rdi
  int v24; // eax
  signed __int32 v25; // et0
  __int64 v26; // rdi
  signed __int32 v27; // et0
  QtPrivate::RefCount *v28; // rdi
  signed __int32 v29; // et0
  volatile signed __int32 *v30; // rdi
  int v31; // eax
  signed __int32 v32; // et0
  QtPrivate::RefCount **v33; // rax
  QtPrivate::RefCount *v34; // rdx
  _DWORD *v35; // rax
  __int64 v36; // r15
  __int64 v37; // rbx
  QMapNodeBase *v38; // r15
  char v39; // r9
  __int64 v40; // rax
  int v41; // edx
  int v42; // edx
  int v43; // edx
  int v44; // edx
  QtPrivate::RefCount *v45; // rdi
  signed __int32 v46; // et0
  QtPrivate::RefCount *v47; // rdi
  signed __int32 v48; // et0
  __int64 v49; // rdi
  signed __int32 v50; // et0
  volatile signed __int32 *v51; // rdi
  signed __int32 v52; // et0
  volatile signed __int32 *v53; // rdi
  signed __int32 v54; // et0
  char v55; // bl
  unsigned __int8 v56; // cl
  QtPrivate::RefCount *v57; // rdi
  signed __int32 v58; // et0
  QtPrivate::RefCount *v59; // rdi
  signed __int32 v60; // et0
  _DWORD **v61; // r14
  __int64 v62; // rbx
  __int64 v63; // r14
  int v64; // edx
  int v65; // edx
  char v66; // r15
  unsigned __int8 v67; // dl
  char v68; // bl
  unsigned __int8 v69; // cl
  volatile signed __int32 *v70; // rax
  bool v71; // cc
  __int64 v72; // r12
  __int64 v73; // rax
  __int64 v74; // r12
  __int64 v75; // rax
  _DWORD *v77; // rax
  __int64 v78; // r15
  __int64 v79; // rbx
  __int64 v80; // r15
  char v81; // r9
  __int64 v82; // rax
  _DWORD *v83; // r8
  __int64 v84; // rax
  QMapDataBase *v85; // rdi
  QMapNodeBase *v86; // r15
  QMapNodeBase *v87; // rbx
  QtPrivate::RefCount **v88; // r13
  QMapNodeBase *v89; // rbp
  QMapNodeBase *v90; // rax
  char v91; // r8
  __int64 v92; // r8
  QtPrivate::RefCount **v93; // r15
  volatile signed __int32 *v94; // rdx
  int v95; // edx
  int v96; // edx
  int v97; // edx
  int v98; // edx
  int v99; // edx
  QtPrivate::RefCount *v100; // rdi
  signed __int32 v101; // et0
  char v102; // r15
  int v103; // edx
  int v104; // edx
  int v105; // edx
  int v106; // edx
  int v107; // edx
  int v108; // edx
  char v109; // r15
  QMapNodeBase *v110; // rax
  QMapNodeBase *v111; // r15
  int v112; // r8d
  bool v113; // r8
  __int64 Node; // rax
  QtPrivate::RefCount *v115; // rdi
  QtPrivate::RefCount *v116; // rdi
  QtPrivate::RefCount *v117; // rax
  QtPrivate::RefCount ***v118; // [rsp+0h] [rbp-178h]
  unsigned __int8 v119; // [rsp+2Fh] [rbp-149h]
  __m128i v121; // [rsp+50h] [rbp-128h] BYREF
  _DWORD **v122; // [rsp+60h] [rbp-118h]
  __int64 v123; // [rsp+68h] [rbp-110h]
  QMapNodeBase *v124; // [rsp+70h] [rbp-108h]
  bool v125[8]; // [rsp+78h] [rbp-100h]
  QtPrivate::RefCount **v126; // [rsp+80h] [rbp-F8h]
  _DWORD **v127; // [rsp+88h] [rbp-F0h]
  _DWORD *v128; // [rsp+90h] [rbp-E8h] BYREF
  QtPrivate::RefCount *v129; // [rsp+98h] [rbp-E0h] BYREF
  QtPrivate::RefCount *v130; // [rsp+A0h] [rbp-D8h] BYREF
  _DWORD *v131; // [rsp+A8h] [rbp-D0h] BYREF
  volatile signed __int32 *v132; // [rsp+B0h] [rbp-C8h] BYREF
  __int64 v133; // [rsp+B8h] [rbp-C0h] BYREF
  volatile signed __int32 *v134; // [rsp+C0h] [rbp-B8h] BYREF
  volatile signed __int32 *v135; // [rsp+C8h] [rbp-B0h] BYREF
  char v136[8]; // [rsp+D0h] [rbp-A8h] BYREF
  unsigned int v137; // [rsp+D8h] [rbp-A0h]
  __m128i v138; // [rsp+E0h] [rbp-98h] BYREF
  __int64 v139; // [rsp+F0h] [rbp-88h]
  QtPrivate::RefCount *v140[4]; // [rsp+100h] [rbp-78h] BYREF
  QtPrivate::RefCount *v141; // [rsp+120h] [rbp-58h] BYREF
  __int64 v142; // [rsp+128h] [rbp-50h]
  char *v143; // [rsp+130h] [rbp-48h]
  char *v144; // [rsp+138h] [rbp-40h]

  v2 = *((_QWORD *)this + 279);
  v3 = v2 + 16;
  v128 = QListData::shared_null;
  v4 = v2 + 16 + 8LL * *(int *)(v2 + 8);
  v123 = v2 + 16 + 8LL * *(int *)(v2 + 12);
  if ( v123 == v4 )
  {
    v119 = 1;
    v127 = &v128;
    goto LABEL_69;
  }
  v118 = (QtPrivate::RefCount ***)v4;
  v127 = &v128;
  v5 = (QtPrivate::RefCount **)&v131;
  v119 = 1;
  v121 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v140, (__m128i)(unsigned __int64)&v141);
  do
  {
    v6 = *v118;
    v131 = QListData::shared_null;
    v133 = QString::fromAscii_helper((QString *)"%1/%2", (const char *)5, v3);
    v122 = (_DWORD **)(v6 + 1);
    QHostAddress::toString((QHostAddress *)&v134);
    QHostAddress::toString((QHostAddress *)&v135);
    v7 = _mm_load_si128(&v121);
    v8 = *(int *)(v133 + 4);
    v9 = *(_QWORD *)(v133 + 16) + v133;
    v10 = *((int *)v134 + 1);
    v11 = (char *)v134 + *((_QWORD *)v134 + 2);
    LOBYTE(v141) = 2;
    v143 = v11;
    v142 = v10;
    v12 = (QtPrivate::RefCount *)*((int *)v135 + 1);
    v13 = (QtPrivate::RefCount *)((char *)v135 + *((_QWORD *)v135 + 2));
    LOBYTE(v140[0]) = 2;
    v140[1] = v12;
    v140[2] = v13;
    v139 = 0;
    v138 = v7;
    QtPrivate::argToQString(&v132, v8, v9, 2, &v138);
    QHostAddress::parseSubnet((QHostAddress *)v136, (const QString *)&v132);
    v15 = v132;
    if ( *v132 && (*v132 == -1 || (v16 = _InterlockedSub(v132, 1u), v15 = v132, v16)) )
    {
      v17 = v135;
      v18 = *v135;
      if ( !*v135 )
        goto LABEL_79;
    }
    else
    {
      QArrayData::deallocate(v15, 2, 8);
      v17 = v135;
      v18 = *v135;
      if ( !*v135 )
        goto LABEL_79;
    }
    if ( v18 == -1 || (v19 = _InterlockedSub(v17, 1u), v17 = v135, v19) )
    {
      v20 = v134;
      v21 = *v134;
      if ( !*v134 )
        goto LABEL_80;
      goto LABEL_10;
    }
LABEL_79:
    QArrayData::deallocate(v17, 2, 8);
    v20 = v134;
    v21 = *v134;
    if ( !*v134 )
      goto LABEL_80;
LABEL_10:
    if ( v21 != -1 )
    {
      v22 = _InterlockedSub(v20, 1u);
      v20 = v134;
      if ( !v22 )
      {
LABEL_80:
        QArrayData::deallocate(v20, 2, 8);
        v23 = (volatile signed __int32 *)v133;
        v24 = *(_DWORD *)v133;
        if ( !*(_DWORD *)v133 )
          goto LABEL_81;
        goto LABEL_13;
      }
    }
    v23 = (volatile signed __int32 *)v133;
    v24 = *(_DWORD *)v133;
    if ( !*(_DWORD *)v133 )
      goto LABEL_81;
LABEL_13:
    if ( v24 == -1 || (v25 = _InterlockedSub(v23, 1u), v23 = (volatile signed __int32 *)v133, v25) )
    {
      if ( v137 > 0x20 )
        goto LABEL_82;
      goto LABEL_16;
    }
LABEL_81:
    QArrayData::deallocate(v23, 2, 8);
    if ( v137 > 0x20 )
    {
LABEL_82:
      v141 = (QtPrivate::RefCount *)2;
      v142 = 0;
      v143 = nullptr;
      v144 = "default";
      QMessageLogger::critical((QMessageLogger *)&v135);
      v70 = v135;
      v71 = *((_DWORD *)v135 + 10) <= 1;
      *((_BYTE *)v135 + 32) = 0;
      if ( !v71 )
        *((_DWORD *)v70 + 18) |= 1u;
      v72 = QDebug::operator<<(&v135, "Bad route netmask (");
      QHostAddress::toString((QHostAddress *)&v138);
      v73 = QDebug::operator<<(v72, v138.m128i_i64[0]);
      v74 = QDebug::operator<<(v73, "/");
      QHostAddress::toString((QHostAddress *)v140);
      v75 = QDebug::operator<<(v74, v140[0]);
      a2 = (__int64)")";
      QDebug::operator<<(v75, ")");
      QString::~QString(v140);
      QString::~QString(&v138);
      QDebug::~QDebug((QDebug *)&v135);
      goto LABEL_85;
    }
LABEL_16:
    v140[0] = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"%1/%2", (const char *)5, v14);
    QHostAddress::toString((QHostAddress *)&v141);
    QString::arg(&v138, v140, &v141, 0, 32);
    QString::arg(&v130, &v138, (int)v137, 0, 10, 32);
    v26 = v138.m128i_i64[0];
    if ( !*(_DWORD *)v138.m128i_i64[0]
      || *(_DWORD *)v138.m128i_i64[0] != -1
      && (v27 = _InterlockedSub((volatile signed __int32 *)v138.m128i_i64[0], 1u), v26 = v138.m128i_i64[0], !v27) )
    {
      QArrayData::deallocate(v26, 2, 8);
    }
    v28 = v141;
    if ( *(_DWORD *)v141
      && (*(_DWORD *)v141 == -1 || (v29 = _InterlockedSub((volatile signed __int32 *)v141, 1u), v28 = v141, v29)) )
    {
      v30 = (volatile signed __int32 *)v140[0];
      v31 = *(_DWORD *)v140[0];
      if ( *(_DWORD *)v140[0] )
        goto LABEL_23;
    }
    else
    {
      QArrayData::deallocate(v28, 2, 8);
      v30 = (volatile signed __int32 *)v140[0];
      v31 = *(_DWORD *)v140[0];
      if ( *(_DWORD *)v140[0] )
      {
LABEL_23:
        if ( v31 == -1 )
          goto LABEL_25;
        v32 = _InterlockedSub(v30, 1u);
        v30 = (volatile signed __int32 *)v140[0];
        if ( v32 )
          goto LABEL_25;
      }
    }
    QArrayData::deallocate(v30, 2, 8);
LABEL_25:
    v33 = v6 + 3;
    if ( !*((_DWORD *)v6[3] + 1) )
      v33 = (QtPrivate::RefCount **)((char *)this + 64);
    v34 = *v33;
    v129 = v34;
    if ( (unsigned int)(*(_DWORD *)v34 + 1) > 1 )
      _InterlockedAdd((volatile signed __int32 *)v34, 1u);
    if ( !*(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL)
      || *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) && !(unsigned __int8)operator==(&v129, (char *)this + 64) )
    {
      if ( *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
      {
        QList<QString>::append(v5, &tunDevice::mIpRoute2Path);
        v134 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"route", (const char *)5, v41);
        QList<QString>::append(v5, &v134);
        v135 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"del", (const char *)3, v42);
        QList<QString>::append(v5, &v135);
        QList<QString>::append(v5, &v130);
        v138.m128i_i64[0] = QString::fromAscii_helper((QString *)"via", (const char *)3, v43);
        QList<QString>::append(v5, &v138);
        QHostAddress::toString((QHostAddress *)v140);
        QList<QString>::append(v5, v140);
        v141 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"dev", (const char *)3, v44);
        QList<QString>::append(v5, &v141);
        QList<QString>::append(v5, &v129);
        v45 = v141;
        if ( !*(_DWORD *)v141
          || *(_DWORD *)v141 != -1 && (v46 = _InterlockedSub((volatile signed __int32 *)v141, 1u), v45 = v141, !v46) )
        {
          QArrayData::deallocate(v45, 2, 8);
        }
        v47 = v140[0];
        if ( !*(_DWORD *)v140[0]
          || *(_DWORD *)v140[0] != -1
          && (v48 = _InterlockedSub((volatile signed __int32 *)v140[0], 1u), v47 = v140[0], !v48) )
        {
          QArrayData::deallocate(v47, 2, 8);
        }
        v49 = v138.m128i_i64[0];
        if ( !*(_DWORD *)v138.m128i_i64[0]
          || *(_DWORD *)v138.m128i_i64[0] != -1
          && (v50 = _InterlockedSub((volatile signed __int32 *)v138.m128i_i64[0], 1u), v49 = v138.m128i_i64[0], !v50) )
        {
          QArrayData::deallocate(v49, 2, 8);
        }
        v51 = v135;
        if ( !*v135 || *v135 != -1 && (v52 = _InterlockedSub(v135, 1u), v51 = v135, !v52) )
          QArrayData::deallocate(v51, 2, 8);
        v53 = v134;
        if ( !*v134 || *v134 != -1 && (v54 = _InterlockedSub(v134, 1u), v53 = v134, !v54) )
          QArrayData::deallocate(v53, 2, 8);
        goto LABEL_59;
      }
      v141 = (QtPrivate::RefCount *)2;
      v142 = 0;
      v144 = "default";
      v143 = nullptr;
      QMessageLogger::critical((QMessageLogger *)v140);
      a2 = (__int64)"Nor nmcli, nor iproute2 wasn't found. Tunnel route wasn't deconfigured.";
      QDebug::operator<<(v140, "Nor nmcli, nor iproute2 wasn't found. Tunnel route wasn't deconfigured.");
LABEL_156:
      QDebug::~QDebug((QDebug *)v140);
      QString::~QString(&v129);
      QString::~QString(&v130);
LABEL_85:
      QHostAddress::~QHostAddress((QHostAddress *)v136);
      QList<QString>::~QList(v5, a2);
      v119 = 0;
      goto LABEL_86;
    }
    if ( *tunDevice::mNetworkManagerDeviceToConnection > 1u )
      QMap<QString,QString>::detach_helper(&tunDevice::mNetworkManagerDeviceToConnection);
    v124 = (QMapNodeBase *)(tunDevice::mNetworkManagerDeviceToConnection + 2);
    if ( *tunDevice::mNetworkManagerDeviceToConnection > 1u )
      QMap<QString,QString>::detach_helper(&tunDevice::mNetworkManagerDeviceToConnection);
    v35 = tunDevice::mNetworkManagerDeviceToConnection;
    v36 = *((_QWORD *)tunDevice::mNetworkManagerDeviceToConnection + 2);
    if ( !v36 )
      goto LABEL_99;
    *(_QWORD *)v125 = v6;
    v37 = v36;
    v38 = nullptr;
    v126 = v5;
    while ( 1 )
    {
      v39 = operator<(v37 + 24, &v129);
      v40 = *(_QWORD *)(v37 + 8);
      if ( v39 )
        break;
      v38 = (QMapNodeBase *)v37;
      if ( !v40 )
      {
        v83 = (_DWORD *)(v37 + 24);
        v6 = *(QtPrivate::RefCount ***)v125;
        v5 = v126;
        goto LABEL_110;
      }
LABEL_38:
      v37 = v40;
    }
    if ( *(_QWORD *)(v37 + 16) )
    {
      v40 = *(_QWORD *)(v37 + 16);
      goto LABEL_38;
    }
    v6 = *(QtPrivate::RefCount ***)v125;
    v5 = v126;
    if ( !v38 )
      goto LABEL_98;
    v83 = (_DWORD *)((char *)v38 + 24);
LABEL_110:
    if ( (unsigned __int8)operator<(&v129, v83) )
    {
LABEL_98:
      v35 = tunDevice::mNetworkManagerDeviceToConnection;
LABEL_99:
      if ( v124 == (QMapNodeBase *)(v35 + 2) )
        goto LABEL_112;
      goto LABEL_100;
    }
    if ( v124 == v38 )
    {
LABEL_112:
      v141 = (QtPrivate::RefCount *)2;
      v142 = 0;
      v144 = "default";
      v143 = nullptr;
      QMessageLogger::critical((QMessageLogger *)v140);
      *((_BYTE *)v140[0] + 32) = 0;
      v84 = QDebug::operator<<(v140, "Unable to find Network Manager connection name for device ");
      a2 = (__int64)v129;
      QDebug::operator<<(v84, v129);
      goto LABEL_156;
    }
LABEL_100:
    if ( *tunDevice::mNetworkManagerDeviceToConnection > 1u )
      QMap<QString,QString>::detach_helper(&tunDevice::mNetworkManagerDeviceToConnection);
    v77 = tunDevice::mNetworkManagerDeviceToConnection;
    v78 = *((_QWORD *)tunDevice::mNetworkManagerDeviceToConnection + 2);
    if ( !v78 )
      goto LABEL_115;
    v124 = (QMapNodeBase *)v6;
    v79 = v78;
    v80 = 0;
    *(_QWORD *)v125 = v5;
    while ( 2 )
    {
      v81 = operator<(v79 + 24, &v129);
      v82 = *(_QWORD *)(v79 + 8);
      if ( !v81 )
      {
        v80 = v79;
        if ( !v82 )
        {
          v92 = v79 + 24;
          v6 = (QtPrivate::RefCount **)v124;
          v5 = *(QtPrivate::RefCount ***)v125;
          goto LABEL_126;
        }
        goto LABEL_105;
      }
      if ( *(_QWORD *)(v79 + 16) )
      {
        v82 = *(_QWORD *)(v79 + 16);
LABEL_105:
        v79 = v82;
        continue;
      }
      break;
    }
    v6 = (QtPrivate::RefCount **)v124;
    v5 = *(QtPrivate::RefCount ***)v125;
    if ( !v80 )
      goto LABEL_114;
    v92 = v80 + 24;
LABEL_126:
    v93 = (QtPrivate::RefCount **)(v80 + 32);
    if ( !(unsigned __int8)operator<(&v129, v92) )
      goto LABEL_127;
LABEL_114:
    v77 = tunDevice::mNetworkManagerDeviceToConnection;
LABEL_115:
    v141 = (QtPrivate::RefCount *)&QArrayData::shared_null;
    if ( *v77 > 1u )
      QMap<QString,QString>::detach_helper(&tunDevice::mNetworkManagerDeviceToConnection);
    v124 = nullptr;
    v85 = (QMapDataBase *)tunDevice::mNetworkManagerDeviceToConnection;
    v86 = *((QMapNodeBase **)tunDevice::mNetworkManagerDeviceToConnection + 2);
    if ( !v86 )
    {
      v111 = (QMapNodeBase *)(tunDevice::mNetworkManagerDeviceToConnection + 2);
      v113 = 1;
LABEL_152:
      Node = QMapDataBase::createNode(v85, 40, 8, v111, v113);
      v115 = v129;
      v93 = (QtPrivate::RefCount **)(Node + 32);
      *(_QWORD *)(Node + 24) = v129;
      QtPrivate::RefCount::ref(v115);
      v116 = v141;
      *v93 = v141;
      QtPrivate::RefCount::ref(v116);
      goto LABEL_153;
    }
    *(_QWORD *)v125 = v6;
    v87 = nullptr;
    v88 = v5;
    v89 = v86;
    while ( 2 )
    {
      v91 = operator<((char *)v89 + 24, &v129);
      v90 = *((QMapNodeBase **)v89 + 1);
      if ( !v91 )
      {
        if ( !v90 )
        {
          v111 = v89;
          v6 = *(QtPrivate::RefCount ***)v125;
          v5 = v88;
          v124 = v111;
          v112 = 1;
          v110 = v111;
          goto LABEL_150;
        }
        v87 = v89;
        goto LABEL_121;
      }
      if ( *((_QWORD *)v89 + 2) )
      {
        v90 = *((QMapNodeBase **)v89 + 2);
LABEL_121:
        v89 = v90;
        continue;
      }
      break;
    }
    v110 = v87;
    v124 = v87;
    v111 = v89;
    v6 = *(QtPrivate::RefCount ***)v125;
    v5 = v88;
    v112 = 0;
    if ( !v110 )
    {
      v113 = 0;
      v85 = (QMapDataBase *)tunDevice::mNetworkManagerDeviceToConnection;
      goto LABEL_152;
    }
LABEL_150:
    *(_DWORD *)v125 = v112;
    if ( (unsigned __int8)operator<(&v129, (char *)v110 + 24) )
    {
      v113 = v125[0];
      v85 = (QMapDataBase *)tunDevice::mNetworkManagerDeviceToConnection;
      goto LABEL_152;
    }
    v93 = (QtPrivate::RefCount **)((char *)v124 + 32);
    QString::operator=((char *)v124 + 32, &v141);
LABEL_153:
    QString::~QString(&v141);
LABEL_127:
    v94 = (volatile signed __int32 *)*v93;
    v132 = v94;
    if ( (unsigned int)(*v94 + 1) > 1 )
      _InterlockedAdd(v94, 1u);
    v138.m128i_i64[0] = QString::fromAscii_helper((QString *)"0.0.0.0", (const char *)7, (int)v94);
    QHostAddress::QHostAddress((QHostAddress *)&v135, (const QString *)&v138);
    if ( !(unsigned __int8)QHostAddress::operator==(v6, &v135) )
    {
      QHostAddress::~QHostAddress((QHostAddress *)&v135);
      QString::~QString(&v138);
      goto LABEL_131;
    }
    v141 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"128.0.0.0", (const char *)9, v95);
    QHostAddress::QHostAddress((QHostAddress *)v140, (const QString *)&v141);
    v102 = QHostAddress::operator==(v122, v140);
    QHostAddress::~QHostAddress((QHostAddress *)v140);
    QString::~QString(&v141);
    QHostAddress::~QHostAddress((QHostAddress *)&v135);
    QString::~QString(&v138);
    if ( v102 )
    {
      QList<QString>::append(v5, &tunDevice::mNetworkManagerConsolePath);
      v133 = QString::fromAscii_helper((QString *)"connection", (const char *)0xA, v103);
      QList<QString>::append(v5, &v133);
      v134 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"modify", (const char *)6, v104);
      QList<QString>::append(v5, &v134);
      QList<QString>::append(v5, &v132);
      v135 = (volatile signed __int32 *)QString::fromAscii_helper(
                                          (QString *)"ipv4.route-metric",
                                          (const char *)0x11,
                                          v105);
      QList<QString>::append(v5, &v135);
      v138.m128i_i64[0] = QString::fromAscii_helper((QString *)"", nullptr, v106);
      QList<QString>::append(v5, &v138);
      v140[0] = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"ipv4.gateway", (const char *)0xC, v107);
      QList<QString>::append(v5, v140);
      v141 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"", nullptr, v108);
      QList<QString>::append(v5, &v141);
      QString::~QString(&v141);
      goto LABEL_139;
    }
LABEL_131:
    v138.m128i_i64[0] = QString::fromAscii_helper((QString *)"128.0.0.0", (const char *)9, v96);
    QHostAddress::QHostAddress((QHostAddress *)&v135, (const QString *)&v138);
    if ( (unsigned __int8)QHostAddress::operator==(v6, &v135) )
    {
      QString::QString((QString *)&v141, "128.0.0.0");
      QHostAddress::QHostAddress((QHostAddress *)v140, (const QString *)&v141);
      a2 = (__int64)v140;
      v109 = QHostAddress::operator==(v122, v140);
      QHostAddress::~QHostAddress((QHostAddress *)v140);
      QString::~QString(&v141);
      QHostAddress::~QHostAddress((QHostAddress *)&v135);
      QString::~QString(&v138);
      if ( !v109 )
        goto LABEL_133;
      QString::~QString(&v132);
      QString::~QString(&v129);
      QString::~QString(&v130);
      QHostAddress::~QHostAddress((QHostAddress *)v136);
      QList<QString>::~QList(v5, v140);
    }
    else
    {
      QHostAddress::~QHostAddress((QHostAddress *)&v135);
      QString::~QString(&v138);
LABEL_133:
      QList<QString>::append(v5, &tunDevice::mNetworkManagerConsolePath);
      v133 = QString::fromAscii_helper((QString *)"connection", (const char *)0xA, v97);
      QList<QString>::append(v5, &v133);
      v134 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"modify", (const char *)6, v98);
      QList<QString>::append(v5, &v134);
      QList<QString>::append(v5, &v132);
      v135 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"-ipv4.routes", (const char *)0xC, v99);
      QList<QString>::append(v5, &v135);
      QHostAddress::toString((QHostAddress *)&v138);
      v140[0] = v130;
      if ( (unsigned int)(*(_DWORD *)v130 + 1) > 1 )
        _InterlockedAdd((volatile signed __int32 *)v130, 1u);
      QString::fromUtf8_helper((QString *)&v141, " ", 1);
      QString::append((QString *)v140, (const QString *)&v141);
      v100 = v141;
      if ( !*(_DWORD *)v141
        || *(_DWORD *)v141 != -1 && (v101 = _InterlockedSub((volatile signed __int32 *)v141, 1u), v100 = v141, !v101) )
      {
        QArrayData::deallocate(v100, 2, 8);
      }
      v141 = v140[0];
      QtPrivate::RefCount::ref(v140[0]);
      QString::append((QString *)&v141, (const QString *)&v138);
      QList<QString>::append(v5, &v141);
      QString::~QString(&v141);
LABEL_139:
      QString::~QString(v140);
      QString::~QString(&v138);
      QString::~QString(&v135);
      QString::~QString(&v134);
      QString::~QString(&v133);
      if ( !(unsigned __int8)operator==(&v129, (char *)this + 64) )
        QList<QString>::append(v127, &v129);
      QString::~QString(&v132);
LABEL_59:
      QList<QString>::QList(&v141, v5);
      a2 = (__int64)this;
      v55 = tunDevice::execCmd((QListData *)&v141, this);
      QList<QString>::~QList(&v141, this);
      v56 = v119;
      v57 = v129;
      if ( !v55 )
        v56 = 0;
      v119 = v56;
      if ( !*(_DWORD *)v129
        || *(_DWORD *)v129 != -1 && (v58 = _InterlockedSub((volatile signed __int32 *)v129, 1u), v57 = v129, !v58) )
      {
        a2 = 2;
        QArrayData::deallocate(v57, 2, 8);
      }
      v59 = v130;
      if ( !*(_DWORD *)v130
        || *(_DWORD *)v130 != -1 && (v60 = _InterlockedSub((volatile signed __int32 *)v130, 1u), v59 = v130, !v60) )
      {
        a2 = 2;
        QArrayData::deallocate(v59, 2, 8);
      }
      QHostAddress::~QHostAddress((QHostAddress *)v136);
      QList<QString>::~QList(v5, a2);
    }
    ++v118;
  }
  while ( (QtPrivate::RefCount ***)v123 != v118 );
LABEL_69:
  if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
  {
    v61 = v127;
    QList<QString>::detach(v127);
    v62 = (__int64)&v128[2 * v128[2] + 4];
    QList<QString>::detach(v61);
    v63 = (__int64)&v128[2 * v128[3] + 4];
    while ( v63 != v62 )
    {
      v138.m128i_i64[0] = (__int64)QListData::shared_null;
      QList<QString>::append(&v138, &tunDevice::mNetworkManagerConsolePath);
      v140[0] = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"device", (const char *)6, v64);
      QList<QString>::append(&v138, v140);
      v141 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"reapply", (const char *)7, v65);
      QList<QString>::append(&v138, &v141);
      QList<QString>::append(&v138, v62);
      QString::~QString(&v141);
      QString::~QString(v140);
      QList<QString>::QList(&v141, &v138);
      a2 = (__int64)this;
      v66 = tunDevice::execCmd((QListData *)&v141, this);
      QList<QString>::~QList(&v141, this);
      v67 = v119;
      if ( !v66 )
        v67 = 0;
      v62 += 8;
      v119 = v67;
      QList<QString>::~QList(&v138, this);
    }
    if ( *((_BYTE *)this + 2272) )
    {
      v138.m128i_i64[0] = (__int64)QListData::shared_null;
      QList<QString>::append(&v138, &tunDevice::mNetworkManagerConsolePath);
      QString::QString((QString *)v140, "device");
      QList<QString>::append(&v138, v140);
      QString::QString((QString *)&v141, "reapply");
      QList<QString>::append(&v138, &v141);
      QList<QString>::append(&v138, (char *)this + 64);
      QString::~QString(&v141);
      QString::~QString(v140);
      QList<QString>::QList(&v141, &v138);
      a2 = (__int64)this;
      v68 = tunDevice::execCmd((QListData *)&v141, this);
      QList<QString>::~QList(&v141, this);
      v69 = v119;
      if ( !v68 )
        v69 = 0;
      v119 = v69;
      QList<QString>::~QList(&v138, this);
    }
  }
  v141 = (QtPrivate::RefCount *)QListData::shared_null;
  v117 = *((QtPrivate::RefCount **)this + 279);
  *((_QWORD *)this + 279) = QListData::shared_null;
  v140[0] = v117;
  QList<tunRoute>::~QList(v140);
  QList<tunRoute>::~QList(&v141);
LABEL_86:
  QList<QString>::~QList(v127, a2);
  return v119;
}
