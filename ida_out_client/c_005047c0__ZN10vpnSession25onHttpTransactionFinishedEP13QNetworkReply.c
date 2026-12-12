// EA 0x5047c0 _ZN10vpnSession25onHttpTransactionFinishedEP13QNetworkReply
void __fastcall vpnSession::onHttpTransactionFinished(vpnSession *this, QNetworkReply *a2)
{
  int *v3; // rax
  int *v4; // rdx
  __int64 v5; // rax
  __int64 v6; // rsi
  QTimer **v7; // rax
  QTimer **v8; // rdx
  int v9; // r15d
  int v10; // edx
  int v11; // ecx
  int v12; // r8d
  int v13; // r9d
  int v14; // eax
  int v15; // r15d
  __int64 v16; // rdx
  __int64 v17; // rcx
  int v18; // r15d
  int v19; // r15d
  int v20; // r15d
  __int64 v21; // rax
  __int64 v22; // rax
  __int64 v23; // r15
  __int64 v24; // rax
  __int64 v25; // r15
  int v26; // esi
  __int64 v27; // rax
  __int64 v28; // rax
  __int64 v29; // r15
  int v30; // ecx
  __int64 v31; // rax
  __int64 v32; // rax
  __int64 v33; // rax
  __int64 v34; // rax
  QObject *v35; // rax
  const QNetworkCookie *v36; // rsi
  __int64 v37; // rax
  const QNetworkCookie *v38; // rax
  bool v39; // zf
  int v40; // r15d
  const QNetworkCookie *v41; // rsi
  __int64 v42; // rax
  const QNetworkCookie *v43; // rax
  int v44; // r15d
  int v45; // ebx
  void *v46; // rdi
  __int64 v47; // rax
  QtPrivate::RefCount *v48; // rax
  __int64 v49; // rax
  __int64 v50; // r12
  __int64 v51; // rax
  __int64 v52; // rdx
  __int64 v53; // rcx
  char v54; // r15
  int v55; // ebx
  __int64 v56; // rax
  __int64 v57; // rax
  __int64 v58; // rax
  __int64 v59; // rax
  __int64 v60; // rax
  __int64 v61; // rax
  int v62; // ebx
  __int64 v63; // rax
  __int64 v64; // rax
  int v65; // ebx
  QReadWriteLock *v66; // rax
  __int64 v67; // rax
  __int64 v68; // rax
  __int64 v69; // rax
  __int64 v70; // rax
  __int64 v71; // rax
  unsigned int v72; // eax
  __int64 v73; // rax
  __int64 v74; // rax
  __int64 v75; // rax
  __int64 v76; // rax
  __int64 v77; // rax
  __int64 v78; // rax
  __int64 v79; // rax
  __int64 v80; // rax
  __int64 v81; // rax
  __int64 v82; // rax
  __int64 v83; // rax
  __int64 v84; // rax
  __int64 v85; // rax
  __int64 v86; // rax
  __int64 v87; // rax
  __int64 v88; // rax
  __int64 v89; // rax
  __int64 v90; // rax
  __int64 v91; // rax
  __int64 v92; // rax
  __int64 v93; // rax
  __int64 v94; // rax
  __int64 v95; // rax
  __int64 v96; // rax
  int v97; // eax
  __int64 v98; // rax
  __int64 v99; // rax
  __int64 v100; // rax
  __int64 v101; // rax
  __int64 v102; // rax
  __int64 v103; // rax
  __int64 v104; // rax
  __int64 v105; // rax
  __int64 v106; // rax
  __int64 v107; // rax
  __int64 v108; // rax
  __int64 v109; // rax
  __int64 v110; // rax
  __int64 v111; // rax
  __int64 v112; // rax
  __int64 v113; // rax
  QtPrivate::RefCount *v114; // rax
  __int64 v115; // rax
  __int64 v116; // r12
  __int64 v117; // rax
  __int64 v118; // rdx
  __int64 v119; // rcx
  char v120; // r15
  __int64 v121; // rax
  __int64 v122; // rax
  __int64 v123; // rax
  __int64 v124; // rax
  __int64 v125; // rdx
  __int64 v126; // rcx
  char v127; // r15
  __int64 v128; // rax
  __int64 v129; // rax
  __int64 v130; // rax
  __int64 v131; // rax
  __int64 v132; // rax
  __int64 v133; // rax
  __int64 v134; // rax
  __int64 v135; // rax
  __int64 v136; // rax
  __int64 v137; // rax
  __int64 v138; // rax
  __int64 v139; // rax
  QReadWriteLock *v140; // rax
  int v141; // edx
  const char *v142; // r15
  int v143; // ecx
  _BYTE *v144; // rax
  int v145; // edx
  QtPrivate::RefCount *v146; // rax
  QtPrivate::RefCount *v147; // rdx
  __int64 v148; // rax
  __int64 v149; // rax
  __int64 v150; // rax
  __int64 v151; // rax
  __int64 v152; // rax
  __int64 v153; // rax
  __int64 v154; // rax
  __int64 v155; // rax
  __int64 v156; // rax
  __int64 v157; // rax
  __int64 v158; // rax
  __int64 v159; // rax
  __int64 v160; // rax
  __int64 v161; // rax
  __int64 v162; // rax
  __int64 v163; // rax
  __int64 v164; // rax
  __int64 v165; // rax
  void *v166; // [rsp+0h] [rbp-F8h]
  __int64 v167; // [rsp+0h] [rbp-F8h]
  QNetworkReply *v169; // [rsp+8h] [rbp-F0h]
  QMessageLogger *v170; // [rsp+10h] [rbp-E8h]
  int v171; // [rsp+10h] [rbp-E8h]
  QtPrivate::RefCount **v172; // [rsp+10h] [rbp-E8h]
  char v173; // [rsp+10h] [rbp-E8h]
  int v174; // [rsp+18h] [rbp-E0h]
  int v175; // [rsp+18h] [rbp-E0h]
  char *v176; // [rsp+18h] [rbp-E0h]
  char Tunnels; // [rsp+18h] [rbp-E0h]
  int v178; // [rsp+20h] [rbp-D8h]
  int v179; // [rsp+20h] [rbp-D8h]
  char refreshed; // [rsp+20h] [rbp-D8h]
  int v181; // [rsp+20h] [rbp-D8h]
  char v182; // [rsp+20h] [rbp-D8h]
  int v183; // [rsp+20h] [rbp-D8h]
  int v184; // [rsp+20h] [rbp-D8h]
  int v185; // [rsp+20h] [rbp-D8h]
  int v186; // [rsp+20h] [rbp-D8h]
  char hasRawHeader; // [rsp+20h] [rbp-D8h]
  int v188; // [rsp+20h] [rbp-D8h]
  int v189; // [rsp+28h] [rbp-D0h]
  int v190; // [rsp+30h] [rbp-C8h]
  int v191; // [rsp+38h] [rbp-C0h]
  __int64 v192; // [rsp+38h] [rbp-C0h]
  int v193; // [rsp+40h] [rbp-B8h]
  int v194; // [rsp+48h] [rbp-B0h]
  int v195; // [rsp+4Ch] [rbp-ACh] BYREF
  __int64 v196; // [rsp+50h] [rbp-A8h] BYREF
  int v197; // [rsp+58h] [rbp-A0h] BYREF
  int v198; // [rsp+60h] [rbp-98h] BYREF
  QtPrivate::RefCount *v199; // [rsp+68h] [rbp-90h] BYREF
  QtPrivate::RefCount *v200; // [rsp+70h] [rbp-88h] BYREF
  __int64 v201; // [rsp+78h] [rbp-80h] BYREF
  QReadWriteLock *v202[2]; // [rsp+80h] [rbp-78h] BYREF
  int v203[2]; // [rsp+90h] [rbp-68h] BYREF
  __int64 v204; // [rsp+A0h] [rbp-58h] BYREF
  __int64 v205; // [rsp+A8h] [rbp-50h]
  QTimer **i; // [rsp+B0h] [rbp-48h]
  char *v207; // [rsp+B8h] [rbp-40h]

  *(_QWORD *)v203 = &QArrayData::shared_null;
  v202[0] = (QReadWriteLock *)QListData::shared_null;
  qt_qFindChildren_helper(a2, v203, &QTimer::staticMetaObject, v202, 1);
  v3 = (int *)v202[0];
  v202[0] = (QReadWriteLock *)QListData::shared_null;
  v204 = (__int64)v3;
  v4 = v3 + 4;
  v205 = (__int64)&v3[2 * v3[2] + 4];
  v5 = v3[3];
  LODWORD(v207) = 1;
  i = (QTimer **)&v4[2 * v5];
  QList<QTimer *>::~QList(v202, v203);
  QString::~QString(v203);
  v6 = (unsigned int)v207;
  if ( (_DWORD)v207 )
  {
    v7 = (QTimer **)v205;
    v8 = i;
    while ( v7 != v8 )
    {
      QTimer::stop(*v7);
      v8 = i;
      LODWORD(v207) = 1;
      v7 = (QTimer **)(v205 + 8);
      v205 += 8;
    }
  }
  QList<QTimer *>::~QList(&v204, v6);
  QNetworkReply::attribute((QVariant *)&v204);
  v9 = QVariant::toUInt((QVariant *)&v204, nullptr);
  QVariant::~QVariant((QVariant *)&v204);
  if ( v9 )
    vpnSession::printReply(this, a2);
  QNetworkReply::sslConfiguration((QNetworkReply *)&v204);
  QSslConfiguration::peerCertificateChain((QSslConfiguration *)v203);
  vpnSession::setPeerCertChain(
    (int)this,
    (int)v203,
    v10,
    v11,
    v12,
    v13,
    v166,
    a2,
    v170,
    v174,
    v178,
    v189,
    v190,
    v191,
    v193,
    v194,
    v196,
    v197,
    v198,
    (int)v199,
    v200);
  QList<QSslCertificate>::~QList(v203, v203);
  QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v204);
  if ( *((_BYTE *)this + 239) )
  {
    v14 = *(_DWORD *)(*((_QWORD *)this + 42) + 80LL);
    if ( v14 != 811 && (unsigned int)(v14 - 979) > 1 )
    {
      v204 = 2;
      v207 = "default";
      v205 = 0;
      i = nullptr;
      QMessageLogger::critical((QMessageLogger *)&v201);
      v33 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v33 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v34 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(v34, "GOST based communication required but peer gateway using non GOST certificate.");
      QString::~QString(v202);
      QString::~QString(v203);
      QDebug::~QDebug((QDebug *)&v201);
      LODWORD(v204) = 33;
      QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
      vpnSession::stop(this, (int)&v204);
LABEL_43:
      v35 = v169;
      if ( *((QNetworkReply **)this + 31) != v169 )
        return;
LABEL_73:
      QObject::deleteLater(v35);
      *((_QWORD *)this + 31) = 0;
      return;
    }
  }
  QObject::property((QObject *)&v204, (const char *)v169);
  v15 = QVariant::toInt((QVariant *)&v204, nullptr);
  QVariant::~QVariant((QVariant *)&v204);
  if ( !v15 )
  {
    QByteArray::QByteArray((QByteArray *)&v204, "X-NG-Password-Change", -1);
    QNetworkReply::rawHeader((QNetworkReply *)v203, v169);
    QString::QString((QString *)&v197, (const QByteArray *)v203);
    QByteArray::~QByteArray(v203);
    QByteArray::~QByteArray(&v204);
    QString::QString((QString *)&v198, "prohibited");
    v18 = (unsigned __int8)operator==(&v197, &v198, v16, v17);
    QString::~QString(&v198);
    if ( !(_BYTE)v18 )
    {
      QString::QString((QString *)&v199, "allowed");
      v54 = operator==(&v197, &v199, v52, v53);
      QString::~QString(&v199);
      if ( v54 )
      {
        *((_DWORD *)this + 39) = 1;
        goto LABEL_13;
      }
      QString::QString((QString *)&v200, "suggested");
      v120 = operator==(&v197, &v200, v118, v119);
      QString::~QString(&v200);
      if ( v120 )
      {
        *((_DWORD *)this + 39) = 2;
        goto LABEL_13;
      }
      QString::QString((QString *)&v204, "required");
      v127 = operator==(&v197, &v204, v125, v126);
      QString::~QString(&v204);
      if ( v127 )
      {
        *((_DWORD *)this + 39) = 3;
        goto LABEL_13;
      }
    }
    *((_DWORD *)this + 39) = 0;
LABEL_13:
    *((_DWORD *)this + 38) = 0;
    QByteArray::QByteArray((QByteArray *)&v204, "X-NG-Request-Password", -1);
    QNetworkReply::rawHeader((QNetworkReply *)&v201, v169);
    v171 = qstrcmp((const QByteArray *)&v201, "0");
    QByteArray::~QByteArray(&v201);
    QByteArray::~QByteArray(&v204);
    if ( v171 )
      *((_DWORD *)this + 38) |= 1u;
    QByteArray::QByteArray((QByteArray *)&v204, "X-NG-Request-OTP-PIN", -1);
    QNetworkReply::rawHeader((QNetworkReply *)v202, v169);
    v19 = qstrcmp((const QByteArray *)v202, "1");
    QByteArray::~QByteArray(v202);
    QByteArray::~QByteArray(&v204);
    if ( !v19 )
      *((_DWORD *)this + 38) |= 2u;
    QByteArray::QByteArray((QByteArray *)&v204, "X-NG-Request-OTP", -1);
    QNetworkReply::rawHeader((QNetworkReply *)v203, v169);
    v20 = qstrcmp((const QByteArray *)v203, "1");
    QByteArray::~QByteArray(v203);
    QByteArray::~QByteArray(&v204);
    if ( !v20 )
      *((_DWORD *)this + 38) |= 4u;
    QString::~QString(&v197);
  }
  if ( !(unsigned int)QNetworkReply::error(v169) )
  {
    QObject::property((QObject *)&v204, (const char *)v169);
    v29 = (unsigned int)QVariant::toInt((QVariant *)&v204, nullptr);
    QVariant::~QVariant((QVariant *)&v204);
    switch ( v29 )
    {
      case 0LL:
        if ( *((_DWORD *)this + 39) != 3 )
          goto LABEL_46;
        v204 = 2;
        v207 = "default";
        v205 = 0;
        i = nullptr;
        QMessageLogger::critical((QMessageLogger *)&v201);
        v108 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v108 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v109 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v109, "Gateway demanded user password change.");
        goto LABEL_39;
      case 1LL:
LABEL_46:
        QIODevice::readAll((QIODevice *)&v199);
        QNetworkReply::header((QVariant *)&v204);
        QtPrivate::QVariantValueHelper<QList<QNetworkCookie>>::metaType(&v198, &v204);
        QVariant::~QVariant((QVariant *)&v204);
        v176 = (char *)this + 256;
        QNetworkCookie::QNetworkCookie((QNetworkCookie *)&v197, (vpnSession *)((char *)this + 256));
        QList<QNetworkCookie>::QList(&v204, &v198);
        v36 = (const QNetworkCookie *)(v204 + 16 + 8LL * *(int *)(v204 + 8));
        v205 = (__int64)v36;
        v37 = *(int *)(v204 + 12);
        LODWORD(v207) = 1;
        v38 = (const QNetworkCookie *)(v204 + 16 + 8 * v37);
        for ( i = (QTimer **)v38; v38 != v36; v38 = (const QNetworkCookie *)i )
        {
          QNetworkCookie::QNetworkCookie((QNetworkCookie *)v203, v36);
          if ( (_DWORD)v207 )
          {
            QNetworkCookie::name((QNetworkCookie *)&v200);
            v40 = qstrcmp((const QByteArray *)&v200, "nginxauth");
            QByteArray::~QByteArray(&v200);
            if ( !v40 )
              QNetworkCookie::operator=(v176, v203);
            LODWORD(v207) = 0;
          }
          QNetworkCookie::~QNetworkCookie((QNetworkCookie *)v203);
          v39 = (unsigned int)v207 == 1;
          LODWORD(v207) = (unsigned int)v207 ^ 1;
          v36 = (const QNetworkCookie *)(v205 + 8);
          v205 += 8;
          if ( v39 )
            break;
        }
        QList<QNetworkCookie>::~QList(&v204);
        QNetworkCookie::value((QNetworkCookie *)v203);
        v55 = *(_DWORD *)(*(_QWORD *)v203 + 4LL);
        QByteArray::~QByteArray(v203);
        if ( !v55 )
        {
          v204 = 2;
          v207 = "default";
          v205 = 0;
          i = nullptr;
          QMessageLogger::critical((QMessageLogger *)&v201);
          v56 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v56 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v57 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v57, "No auth cookie found on LoginTransaction stage. VPN session closed.");
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          vpnSession::stop(this, (int)"No auth cookie found on LoginTransaction stage. VPN session closed.");
LABEL_80:
          QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&v197);
          QList<QNetworkCookie>::~QList(&v198);
          QByteArray::~QByteArray(&v199);
LABEL_70:
          v204 = 2;
          v205 = 0;
          i = nullptr;
          v207 = "default";
          QMessageLogger::debug((QMessageLogger *)&v199);
          v48 = v199;
          if ( *((int *)v199 + 10) > 1 )
            *((_DWORD *)v199 + 18) |= 1u;
          *((_BYTE *)v48 + 32) = 0;
          QString::QString((QString *)&v201, "  Vx%1 ");
          QString::arg(&v200, &v201, this, 16, 16, 48);
          v49 = QDebug::operator<<(&v199, &v200);
          v50 = QDebug::operator<<(v49, "VPN session ");
          QObject::property((QObject *)v203, (const char *)v169);
          QVariant::toString((QVariant *)v202);
          v51 = QDebug::operator<<(v50, v202);
          QDebug::operator<<(v51, " finished");
          QString::~QString(v202);
          QVariant::~QVariant((QVariant *)v203);
          QString::~QString(&v200);
          QString::~QString(&v201);
          QDebug::~QDebug((QDebug *)&v199);
          v35 = v169;
          if ( *((QNetworkReply **)this + 31) == v169 )
            goto LABEL_73;
          return;
        }
        if ( !(unsigned __int8)QNetworkCookie::operator==(v176, &v197) )
        {
          QNetworkCookie::value((QNetworkCookie *)&v204);
          vpnSession::computeSessionId(v203, &v204);
          QString::fromLatin1((QString *)&v201, (const QByteArray *)v203);
          v58 = *((_QWORD *)this + 33);
          *((_QWORD *)this + 33) = v201;
          v201 = v58;
          QString::~QString(&v201);
          QByteArray::~QByteArray(v203);
          QByteArray::~QByteArray(&v204);
          v204 = 2;
          v205 = 0;
          i = nullptr;
          v207 = "default";
          QMessageLogger::debug((QMessageLogger *)&v201);
          v59 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v59 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v60 = QDebug::operator<<(&v201, v202);
          v61 = QDebug::operator<<(v60, "Current SessionId is ");
          QDebug::operator<<(v61, (char *)this + 264);
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
        }
        QNetworkReply::attribute((QVariant *)&v204);
        v62 = QVariant::toUInt((QVariant *)&v204, nullptr);
        QVariant::~QVariant((QVariant *)&v204);
        if ( v62 == 200 )
        {
          if ( *((_DWORD *)this + 39) == 2 )
            vpnSession::credentialsChangeSuggested(this);
          _InterlockedExchange((volatile __int32 *)this + 6, 8);
          vpnSession::stateUpdated(this);
          v204 = (__int64)v199;
          QtPrivate::RefCount::ref(v199);
          Tunnels = vpnSession::createTunnels((__int64)this, (QByteArray *)&v204);
          QByteArray::~QByteArray(&v204);
          if ( Tunnels )
            goto LABEL_80;
        }
        else
        {
          if ( v62 == 302 )
          {
            QByteArray::QByteArray((QByteArray *)v203, "X-NG-Extra-auth-type", -1);
            if ( (unsigned __int8)QNetworkReply::hasRawHeader(v169, (const QByteArray *)v203) )
            {
              QByteArray::QByteArray((QByteArray *)&v204, "Location", -1);
              if ( (unsigned __int8)QNetworkReply::hasRawHeader(v169, (const QByteArray *)&v204) )
              {
                QByteArray::~QByteArray(&v204);
                QByteArray::~QByteArray(v203);
                QByteArray::QByteArray((QByteArray *)&v204, "X-NG-Extra-auth-type", -1);
                QNetworkReply::rawHeader((QNetworkReply *)v203, v169);
                QString::fromLatin1((QString *)&v200, (const QByteArray *)v203);
                QByteArray::~QByteArray(v203);
                QByteArray::~QByteArray(&v204);
                QByteArray::QByteArray((QByteArray *)&v204, "X-NG-Extra-auth-message", -1);
                QNetworkReply::rawHeader((QNetworkReply *)v203, v169);
                QUrl::fromPercentEncoding((QUrl *)v202, (const QByteArray *)v203);
                v140 = *((QReadWriteLock **)this + 20);
                *((QReadWriteLock **)this + 20) = v202[0];
                v202[0] = v140;
                QString::~QString(v202);
                QByteArray::~QByteArray(v203);
                QByteArray::~QByteArray(&v204);
                QByteArray::QByteArray((QByteArray *)v203, "Location", -1);
                QNetworkReply::rawHeader((QNetworkReply *)v202, v169);
                if ( (unsigned __int8)QByteArray::isNull((QByteArray *)v202) )
                {
                  v146 = (QtPrivate::RefCount *)&QArrayData::shared_null;
                }
                else
                {
                  v141 = *((_DWORD *)v202[0] + 1);
                  v142 = (char *)v202[0] + *((_QWORD *)v202[0] + 2);
                  if ( v141 )
                  {
                    v143 = 0;
                    v144 = (char *)v202[0] + *((_QWORD *)v202[0] + 2);
                    do
                    {
                      if ( !*v144 )
                        break;
                      ++v143;
                      ++v144;
                    }
                    while ( v141 != v143 );
                    v145 = v143;
                    if ( v143 == -1 )
                      v145 = strlen((const char *)v202[0] + *((_QWORD *)v202[0] + 2));
                  }
                  else
                  {
                    v145 = 0;
                  }
                  QString::fromUtf8_helper((QString *)&v204, v142, v145);
                  v146 = (QtPrivate::RefCount *)v204;
                }
                v147 = *((QtPrivate::RefCount **)this + 21);
                *((_QWORD *)this + 21) = v146;
                v204 = (__int64)v147;
                QString::~QString(&v204);
                QByteArray::~QByteArray(v202);
                QByteArray::~QByteArray(v203);
                if ( (unsigned __int8)QString::operator==(v200, "OTP") )
                {
                  v39 = *((_QWORD *)this + 22) == (_QWORD)&QArrayData::shared_null;
                  v204 = 2;
                  v205 = 0;
                  i = nullptr;
                  v207 = "default";
                  if ( v39 )
                  {
                    QMessageLogger::debug((QMessageLogger *)&v201);
                    v152 = v201;
                    if ( *(int *)(v201 + 40) > 1 )
                      *(_DWORD *)(v201 + 72) |= 1u;
                    *(_BYTE *)(v152 + 32) = 0;
                    QString::QString((QString *)v203, "  Vx%1 ");
                    QString::arg(v202, v203, this, 16, 16, 48);
                    v153 = QDebug::operator<<(&v201, v202);
                    QDebug::operator<<(v153, "Gateway requested OTP extra authentication.");
                  }
                  else
                  {
                    QMessageLogger::critical((QMessageLogger *)&v201);
                    v148 = v201;
                    if ( *(int *)(v201 + 40) > 1 )
                      *(_DWORD *)(v201 + 72) |= 1u;
                    *(_BYTE *)(v148 + 32) = 0;
                    QString::QString((QString *)v203, "  Vx%1 ");
                    QString::arg(v202, v203, this, 16, 16, 48);
                    v149 = QDebug::operator<<(&v201, v202);
                    QDebug::operator<<(v149, "Gateway refused to authenticate on provided OTP.");
                  }
                  QString::~QString(v202);
                  QString::~QString(v203);
                  QDebug::~QDebug((QDebug *)&v201);
                  v204 = *((_QWORD *)this + 20);
                  QtPrivate::RefCount::ref((QtPrivate::RefCount *)v204);
                  vpnSession::otpRequested(this, &v204);
                  QString::~QString(&v204);
                  _InterlockedExchange((volatile __int32 *)this + 6, 6);
                  vpnSession::stateUpdated(this);
                  QString::~QString(&v200);
                  QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&v197);
                  QList<QNetworkCookie>::~QList(&v198);
                  QByteArray::~QByteArray(&v199);
                  return;
                }
                v204 = 2;
                v207 = "default";
                v205 = 0;
                i = nullptr;
                QMessageLogger::critical((QMessageLogger *)&v201);
                v150 = v201;
                if ( *(int *)(v201 + 40) > 1 )
                  *(_DWORD *)(v201 + 72) |= 1u;
                *(_BYTE *)(v150 + 32) = 0;
                QString::QString((QString *)v203, "  Vx%1 ");
                QString::arg(v202, v203, this, 16, 16, 48);
                v151 = QDebug::operator<<(&v201, v202);
                QDebug::operator<<(v151, "Requested extra authentication of unknown type.");
                QString::~QString(v202);
                QString::~QString(v203);
                QDebug::~QDebug((QDebug *)&v201);
                LODWORD(v204) = 21;
                QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
                QString::~QString(&v200);
                goto LABEL_167;
              }
              QByteArray::~QByteArray(&v204);
              QByteArray::~QByteArray(v203);
            }
            else
            {
              QByteArray::~QByteArray(v203);
            }
            v204 = 2;
            v207 = "default";
            v205 = 0;
            i = nullptr;
            QMessageLogger::critical((QMessageLogger *)&v201);
            v63 = v201;
            if ( *(int *)(v201 + 40) > 1 )
              *(_DWORD *)(v201 + 72) |= 1u;
            *(_BYTE *)(v63 + 32) = 0;
            QString::QString((QString *)v203, "  Vx%1 ");
            QString::arg(v202, v203, this, 16, 16, 48);
            v64 = QDebug::operator<<(&v201, v202);
            QDebug::operator<<(
              v64,
              "Operation with gateway failed with error as redirect reply does not contain headers for extra auth.");
          }
          else
          {
            v204 = 2;
            v207 = "default";
            v205 = 0;
            i = nullptr;
            QMessageLogger::critical((QMessageLogger *)&v201);
            v106 = v201;
            if ( *(int *)(v201 + 40) > 1 )
              *(_DWORD *)(v201 + 72) |= 1u;
            *(_BYTE *)(v106 + 32) = 0;
            QString::QString((QString *)v203, "  Vx%1 ");
            QString::arg(v202, v203, this, 16, 16, 48);
            v107 = QDebug::operator<<(&v201, v202);
            QDebug::operator<<(
              v107,
              "Operation with gateway failed with unused HTTP reply received in Login or ExtraAuth phase.");
          }
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          LODWORD(v204) = 21;
          QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
        }
LABEL_167:
        vpnSession::stop(this, (int)&v204);
        goto LABEL_80;
      case 2LL:
        v202[0] = (vpnSession *)((char *)this + 16);
        QWriteLocker::relock((QWriteLocker *)v202);
        v46 = *((void **)this + 43);
        *((_OWORD *)this + 21) = 0;
        if ( v46 )
          QSharedPointer<certificateRevocationList>::deref(v46);
        v47 = *((_QWORD *)this + 44);
        *((_QWORD *)this + 44) = QListData::shared_null;
        v204 = (__int64)QListData::shared_null;
        *(_QWORD *)v203 = v47;
        QList<QSslCertificate>::~QList(v203, 0);
        QList<QSslCertificate>::~QList(&v204, 0);
        if ( v202[0] && ((__int64)v202[0] & 1) != 0 )
        {
          v202[0] = (QReadWriteLock *)((unsigned __int64)v202[0] & ~1uLL);
          QReadWriteLock::unlock(v202[0]);
        }
        _InterlockedExchange((volatile __int32 *)this + 6, 0);
        vpnSession::stateUpdated(this);
        vpnSession::stopped(this);
        goto LABEL_70;
      case 3LL:
        QIODevice::readAll((QIODevice *)&v200);
        QNetworkReply::header((QVariant *)&v204);
        QtPrivate::QVariantValueHelper<QList<QNetworkCookie>>::metaType(&v199, &v204);
        QVariant::~QVariant((QVariant *)&v204);
        QList<QNetworkCookie>::QList(&v204, &v199);
        v41 = (const QNetworkCookie *)(v204 + 16 + 8LL * *(int *)(v204 + 8));
        v205 = (__int64)v41;
        v42 = *(int *)(v204 + 12);
        LODWORD(v207) = 1;
        v43 = (const QNetworkCookie *)(v204 + 16 + 8 * v42);
        for ( i = (QTimer **)v43; v43 != v41; v43 = (const QNetworkCookie *)i )
        {
          QNetworkCookie::QNetworkCookie((QNetworkCookie *)v202, v41);
          if ( (_DWORD)v207 )
          {
            QNetworkCookie::name((QNetworkCookie *)v203);
            v44 = qstrcmp((const QByteArray *)v203, "nginxauth");
            QByteArray::~QByteArray(v203);
            if ( !v44 )
              QNetworkCookie::operator=((char *)this + 256, v202);
            LODWORD(v207) = 0;
          }
          QNetworkCookie::~QNetworkCookie((QNetworkCookie *)v202);
          v39 = (unsigned int)v207 == 1;
          LODWORD(v207) = (unsigned int)v207 ^ 1;
          v41 = (const QNetworkCookie *)(v205 + 8);
          v205 += 8;
          if ( v39 )
            break;
        }
        QList<QNetworkCookie>::~QList(&v204);
        QNetworkCookie::value((QNetworkCookie *)&v204);
        v65 = *(_DWORD *)(v204 + 4);
        QByteArray::~QByteArray(&v204);
        if ( v65 )
        {
          QNetworkCookie::value((QNetworkCookie *)&v204);
          vpnSession::computeSessionId(v203, &v204);
          QString::fromLatin1((QString *)v202, (const QByteArray *)v203);
          v66 = *((QReadWriteLock **)this + 33);
          *((QReadWriteLock **)this + 33) = v202[0];
          v202[0] = v66;
          QString::~QString(v202);
          QByteArray::~QByteArray(v203);
          QByteArray::~QByteArray(&v204);
          v204 = 2;
          v205 = 0;
          i = nullptr;
          v207 = "default";
          QMessageLogger::debug((QMessageLogger *)&v201);
          v67 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v67 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v68 = QDebug::operator<<(&v201, v202);
          v69 = QDebug::operator<<(v68, "Current SessionId changed to ");
          QDebug::operator<<(v69, (char *)this + 264);
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          _InterlockedExchange((volatile __int32 *)this + 6, 14);
          vpnSession::stateUpdated(this);
          v204 = (__int64)v200;
          QtPrivate::RefCount::ref(v200);
          refreshed = vpnSession::refreshTunnels((__int64)this, (QByteArray *)&v204);
          QByteArray::~QByteArray(&v204);
          if ( !refreshed )
            vpnSession::stop(this, (int)&v204);
        }
        else
        {
          v204 = 2;
          v207 = "default";
          v205 = 0;
          i = nullptr;
          QMessageLogger::critical((QMessageLogger *)&v201);
          v102 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v102 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v103 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v103, "No auth cookie found on RefreshTransaction stage. VPN session closed.");
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          vpnSession::stop(this, (int)"No auth cookie found on RefreshTransaction stage. VPN session closed.");
        }
        QList<QNetworkCookie>::~QList(&v199);
        QByteArray::~QByteArray(&v200);
        goto LABEL_70;
      case 4LL:
        QNetworkReply::attribute((QVariant *)&v204);
        v45 = QVariant::toUInt((QVariant *)&v204, nullptr);
        QVariant::~QVariant((QVariant *)&v204);
        if ( v45 == 200 )
        {
          if ( *((_UNKNOWN **)this + 16) != &QArrayData::shared_null )
          {
            v204 = *((_QWORD *)this + 16);
            *((_QWORD *)this + 16) = &QArrayData::shared_null;
            QString::~QString(&v204);
          }
          vpnSession::login(this);
        }
        else
        {
          v204 = 2;
          v207 = "default";
          v205 = 0;
          i = nullptr;
          QMessageLogger::critical((QMessageLogger *)&v201);
          v104 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v104 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v105 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v105, "Unexpected status code change password on remote gate return. VPN session closed.");
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          LODWORD(v204) = 28;
          QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
          _InterlockedExchange((volatile __int32 *)this + 6, 0);
          vpnSession::stateUpdated(this);
          vpnSession::stopped(this);
        }
        goto LABEL_70;
      default:
        goto LABEL_70;
    }
  }
  v204 = 2;
  v205 = 0;
  i = nullptr;
  v207 = "default";
  QMessageLogger::debug((QMessageLogger *)&v196);
  v21 = v196;
  if ( *(int *)(v196 + 40) > 1 )
    *(_DWORD *)(v196 + 72) |= 1u;
  *(_BYTE *)(v21 + 32) = 0;
  QString::QString((QString *)&v198, "  Vx%1 ");
  QString::arg(&v197, &v198, this, 16, 16, 48);
  v22 = QDebug::operator<<(&v196, &v197);
  v23 = QDebug::operator<<(v22, "VPN session ");
  QObject::property((QObject *)v202, (const char *)v169);
  v172 = &v199;
  QVariant::toString((QVariant *)&v199);
  v24 = QDebug::operator<<(v23, &v199);
  v25 = QDebug::operator<<(v24, " finished with error: ");
  v195 = QNetworkReply::error(v169);
  v26 = QMetaTypeId<QNetworkReply::NetworkError>::qt_metatype_id(void)::metatype_id;
  if ( !QMetaTypeId<QNetworkReply::NetworkError>::qt_metatype_id(void)::metatype_id )
  {
    QMetaObject::normalizedType((QMetaObject *)v203, "QNetworkReply::NetworkError");
    v175 = QMetaType::registerNormalizedType(
             v203,
             QtMetaTypePrivate::QMetaTypeFunctionHelper<QNetworkReply::NetworkError,true>::Destruct,
             QtMetaTypePrivate::QMetaTypeFunctionHelper<QNetworkReply::NetworkError,true>::Construct,
             4,
             276,
             &QNetworkReply::staticMetaObject,
             v167,
             v169,
             &v199);
    QByteArray::~QByteArray(v203);
    v26 = v175;
    QMetaTypeId<QNetworkReply::NetworkError>::qt_metatype_id(void)::metatype_id = v175;
  }
  QVariant::QVariant((QVariant *)v203, v26, &v195, 0);
  QVariant::toString((QVariant *)&v200);
  v27 = QDebug::operator<<(v25, &v200);
  v192 = QDebug::operator<<(v27, ", ");
  QIODevice::errorString((QIODevice *)&v201);
  QDebug::operator<<(v192, &v201);
  QString::~QString(&v201);
  QString::~QString(&v200);
  QVariant::~QVariant((QVariant *)v203);
  QString::~QString(v172);
  QVariant::~QVariant((QVariant *)v202);
  QString::~QString(&v197);
  QString::~QString(&v198);
  QDebug::~QDebug((QDebug *)&v196);
  v28 = QNetworkReply::error(v169);
  if ( (unsigned int)v28 > 0x69 )
  {
    if ( (_DWORD)v28 == 204 )
    {
      QObject::property((QObject *)&v204, (const char *)v169);
      v179 = QVariant::toInt((QVariant *)&v204, nullptr);
      QVariant::~QVariant((QVariant *)&v204);
      switch ( v179 )
      {
        case 1:
          v204 = 2;
          v205 = 0;
          i = nullptr;
          v207 = "default";
          QMessageLogger::critical((QMessageLogger *)&v201);
          v110 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v110 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v111 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v111, "Gateway refused provided OTP.");
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          LODWORD(v204) = 13;
          QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
          break;
        case 4:
          QByteArray::QByteArray((QByteArray *)&v204, "X-NG-Auth-Error-Code", -1);
          hasRawHeader = QNetworkReply::hasRawHeader(v169, (const QByteArray *)&v204);
          QByteArray::~QByteArray(&v204);
          if ( !hasRawHeader )
            goto LABEL_225;
          QByteArray::QByteArray((QByteArray *)&v204, "X-NG-Auth-Error-Code", -1);
          QNetworkReply::rawHeader((QNetworkReply *)v203, v169);
          v188 = QByteArray::toInt((QByteArray *)v203, nullptr, 10);
          QByteArray::~QByteArray(v203);
          QByteArray::~QByteArray(&v204);
          switch ( v188 )
          {
            case 3:
              v204 = 2;
              v205 = 0;
              i = nullptr;
              v207 = "default";
              QMessageLogger::debug((QMessageLogger *)&v201);
              v164 = v201;
              if ( *(int *)(v201 + 40) > 1 )
                *(_DWORD *)(v201 + 72) |= 1u;
              *(_BYTE *)(v164 + 32) = 0;
              QString::QString((QString *)v203, "  Vx%1 ");
              QString::arg(v202, v203, this, 16, 16, 48);
              v165 = QDebug::operator<<(&v201, v202);
              QDebug::operator<<(
                v165,
                "Gateway refused password change proposal. LDAP error. Contact your administrator.");
              QString::~QString(v202);
              QString::~QString(v203);
              QDebug::~QDebug((QDebug *)&v201);
              LODWORD(v204) = 31;
              QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
              goto LABEL_101;
            case 9:
              v204 = 2;
              v205 = 0;
              i = nullptr;
              v207 = "default";
              QMessageLogger::debug((QMessageLogger *)&v201);
              v160 = v201;
              if ( *(int *)(v201 + 40) > 1 )
                *(_DWORD *)(v201 + 72) |= 1u;
              *(_BYTE *)(v160 + 32) = 0;
              QString::QString((QString *)v203, "  Vx%1 ");
              QString::arg(v202, v203, this, 16, 16, 48);
              v161 = QDebug::operator<<(&v201, v202);
              QDebug::operator<<(v161, "Gateway refused password change proposal. Unacceptable new password.");
              QString::~QString(v202);
              QString::~QString(v203);
              QDebug::~QDebug((QDebug *)&v201);
              LODWORD(v204) = 30;
              QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
              goto LABEL_101;
            case 2:
              v204 = 2;
              v205 = 0;
              i = nullptr;
              v207 = "default";
              QMessageLogger::debug((QMessageLogger *)&v201);
              v162 = v201;
              if ( *(int *)(v201 + 40) > 1 )
                *(_DWORD *)(v201 + 72) |= 1u;
              *(_BYTE *)(v162 + 32) = 0;
              QString::QString((QString *)v203, "  Vx%1 ");
              QString::arg(v202, v203, this, 16, 16, 48);
              v163 = QDebug::operator<<(&v201, v202);
              QDebug::operator<<(v163, "Gateway refused password change proposal. Wrong current password.");
              QString::~QString(v202);
              QString::~QString(v203);
              QDebug::~QDebug((QDebug *)&v201);
              LODWORD(v204) = 29;
              QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
              break;
            default:
LABEL_225:
              v204 = 2;
              v205 = 0;
              i = nullptr;
              v207 = "default";
              QMessageLogger::debug((QMessageLogger *)&v201);
              v136 = v201;
              if ( *(int *)(v201 + 40) > 1 )
                *(_DWORD *)(v201 + 72) |= 1u;
              *(_BYTE *)(v136 + 32) = 0;
              QString::QString((QString *)v203, "  Vx%1 ");
              QString::arg(v202, v203, this, 16, 16, 48);
              v137 = QDebug::operator<<(&v201, v202);
              QDebug::operator<<(v137, "Gateway refused password change proposal. Unknown error.");
              QString::~QString(v202);
              QString::~QString(v203);
              QDebug::~QDebug((QDebug *)&v201);
              LODWORD(v204) = 28;
              QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
              break;
          }
          break;
        case 0:
          v30 = *(_DWORD *)(*((_QWORD *)this + 15) + 4LL);
          v207 = "default";
          v204 = 2;
          v205 = 0;
          i = nullptr;
          if ( v30 )
          {
            QMessageLogger::critical((QMessageLogger *)&v201);
            v138 = v201;
            if ( *(int *)(v201 + 40) > 1 )
              *(_DWORD *)(v201 + 72) |= 1u;
            *(_BYTE *)(v138 + 32) = 0;
            QString::QString((QString *)v203, "  Vx%1 ");
            QString::arg(v202, v203, this, 16, 16, 48);
            v139 = QDebug::operator<<(&v201, v202);
            QDebug::operator<<(v139, "Gateway refused provided user credentials.");
          }
          else
          {
            QMessageLogger::debug((QMessageLogger *)&v201);
            v31 = v201;
            if ( *(int *)(v201 + 40) > 1 )
              *(_DWORD *)(v201 + 72) |= 1u;
            *(_BYTE *)(v31 + 32) = 0;
            QString::QString((QString *)v203, "  Vx%1 ");
            QString::arg(v202, v203, this, 16, 16, 48);
            v32 = QDebug::operator<<(&v201, v202);
            QDebug::operator<<(v32, "Gateway requested authentication.");
          }
LABEL_39:
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          _InterlockedExchange((volatile __int32 *)this + 6, 3);
          vpnSession::stateUpdated(this);
          vpnSession::credentialsRequested(this);
          return;
      }
LABEL_101:
      QObject::property((QObject *)&v204, (const char *)v169);
      v181 = QVariant::toInt((QVariant *)&v204, nullptr);
      QVariant::~QVariant((QVariant *)&v204);
      switch ( v181 )
      {
        case 0:
          v204 = 2;
          v205 = 0;
          i = nullptr;
          v207 = "default";
          QMessageLogger::critical((QMessageLogger *)&v201);
          v79 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v79 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v80 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v80, "Unable to login to remote gate. VPN session closed.");
          goto LABEL_113;
        case 1:
          v204 = 2;
          v205 = 0;
          i = nullptr;
          v207 = "default";
          QMessageLogger::critical((QMessageLogger *)&v201);
          v77 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v77 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v78 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v78, "Unable to perform extra authentication on remote gate. VPN session closed.");
          goto LABEL_113;
        case 2:
          v204 = 2;
          v205 = 0;
          i = nullptr;
          v207 = "default";
          QMessageLogger::critical((QMessageLogger *)&v201);
          v75 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v75 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v76 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v76, "Unable to correctly logout from remote gate. VPN session closed.");
          goto LABEL_113;
        case 3:
          v72 = QNetworkReply::error(v169);
          if ( v72 == 5 )
          {
            QObject::dynamicPropertyNames((QObject *)v203);
            QByteArray::QByteArray((QByteArray *)&v204, "WatchdogTimeout", -1);
            v173 = QList<QByteArray>::contains_impl(v203, &v204);
            QByteArray::~QByteArray(&v204);
            QList<QByteArray>::~QList(v203);
            if ( !v173 )
              goto LABEL_107;
            v204 = 2;
            v205 = 0;
            i = nullptr;
            v207 = "default";
            QMessageLogger::debug((QMessageLogger *)&v201);
            v112 = v201;
            if ( *(int *)(v201 + 40) > 1 )
              *(_DWORD *)(v201 + 72) |= 1u;
          }
          else
          {
            if ( v72 <= 5 )
            {
              if ( v72 > 2 )
              {
                if ( v72 != 4 )
                  goto LABEL_107;
              }
              else if ( !v72 )
              {
                goto LABEL_107;
              }
            }
            else if ( v72 != 99 )
            {
              if ( v72 <= 0x63 )
              {
                if ( v72 != 7 )
                  goto LABEL_107;
              }
              else if ( v72 - 101 > 3 )
              {
LABEL_107:
                v204 = 2;
                v205 = 0;
                i = nullptr;
                v207 = "default";
                QMessageLogger::critical((QMessageLogger *)&v201);
                v73 = v201;
                if ( *(int *)(v201 + 40) > 1 )
                  *(_DWORD *)(v201 + 72) |= 1u;
                *(_BYTE *)(v73 + 32) = 0;
                QString::QString((QString *)v203, "  Vx%1 ");
                QString::arg(v202, v203, this, 16, 16, 48);
                v74 = QDebug::operator<<(&v201, v202);
                QDebug::operator<<(
                  v74,
                  "Unable to refresh config from remote gate. Followup refreshing has no meaning.");
                QString::~QString(v202);
                QString::~QString(v203);
                QDebug::~QDebug((QDebug *)&v201);
                vpnSession::stop(
                  this,
                  (int)"Unable to refresh config from remote gate. Followup refreshing has no meaning.");
                goto LABEL_43;
              }
            }
            v204 = 2;
            v205 = 0;
            i = nullptr;
            v207 = "default";
            QMessageLogger::critical((QMessageLogger *)&v201);
            v112 = v201;
            if ( *(int *)(v201 + 40) > 1 )
              *(_DWORD *)(v201 + 72) |= 1u;
          }
          *(_BYTE *)(v112 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v113 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v113, "Unable to refresh config from remote gate.");
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          vpnSession::scheduleRefresh(this);
          goto LABEL_43;
        case 4:
          v204 = 2;
          v205 = 0;
          i = nullptr;
          v207 = "default";
          QMessageLogger::critical((QMessageLogger *)&v201);
          v81 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v81 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v82 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v82, "Unable to change password on remote gate. VPN session closed.");
LABEL_113:
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          _InterlockedExchange((volatile __int32 *)this + 6, 0);
          vpnSession::stateUpdated(this);
          vpnSession::stopped(this);
          goto LABEL_43;
        default:
          v204 = 2;
          v205 = 0;
          i = nullptr;
          v207 = "default";
          QMessageLogger::debug((QMessageLogger *)v172);
          v114 = v199;
          if ( *((int *)v199 + 10) > 1 )
            *((_DWORD *)v199 + 18) |= 1u;
          *((_BYTE *)v114 + 32) = 0;
          QString::QString((QString *)&v201, "  Vx%1 ");
          QString::arg(&v200, &v201, this, 16, 16, 48);
          v115 = QDebug::operator<<(v172, &v200);
          v116 = QDebug::operator<<(v115, "VPN session ");
          QObject::property((QObject *)v203, (const char *)v169);
          QVariant::toString((QVariant *)v202);
          v117 = QDebug::operator<<(v116, v202);
          QDebug::operator<<(v117, " finished because of invalid transaction type. VPN session closed unusually.");
          QString::~QString(v202);
          QVariant::~QVariant((QVariant *)v203);
          QString::~QString(&v200);
          QString::~QString(&v201);
          QDebug::~QDebug((QDebug *)v172);
          vpnSession::stop(this, (int)" finished because of invalid transaction type. VPN session closed unusually.");
          goto LABEL_43;
      }
    }
    goto LABEL_192;
  }
  if ( (unsigned int)v28 > 0x64 )
  {
    v204 = 2;
    v207 = "default";
    v205 = 0;
    i = nullptr;
    switch ( (int)v28 )
    {
      case 'f':
        QMessageLogger::critical((QMessageLogger *)&v201);
        v87 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v87 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v88 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v88, "Connection with proxy closed prematurely.");
        QString::~QString(v202);
        QString::~QString(v203);
        QDebug::~QDebug((QDebug *)&v201);
        LODWORD(v204) = 16;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
        break;
      case 'g':
        QMessageLogger::critical((QMessageLogger *)&v201);
        v70 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v70 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v71 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v71, "Proxy hostname can't be resolved.");
        QString::~QString(v202);
        QString::~QString(v203);
        QDebug::~QDebug((QDebug *)&v201);
        LODWORD(v204) = 17;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
        break;
      case 'h':
        QMessageLogger::critical((QMessageLogger *)&v201);
        v85 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v85 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v86 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v86, "Connection to proxy timed out.");
        QString::~QString(v202);
        QString::~QString(v203);
        QDebug::~QDebug((QDebug *)&v201);
        LODWORD(v204) = 18;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
        break;
      case 'i':
        QMessageLogger::critical((QMessageLogger *)&v201);
        v83 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v83 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v84 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v84, "Proxy requested additional authentication.");
        QString::~QString(v202);
        QString::~QString(v203);
        QDebug::~QDebug((QDebug *)&v201);
        LODWORD(v204) = 19;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
        break;
      default:
        v204 = 2;
        v205 = 0;
        i = nullptr;
        v207 = "default";
        QMessageLogger::critical((QMessageLogger *)&v201);
        v123 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v123 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v124 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v124, "Connection with proxy refused.");
        QString::~QString(v202);
        QString::~QString(v203);
        QDebug::~QDebug((QDebug *)&v201);
        LODWORD(v204) = 15;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
        break;
    }
    goto LABEL_101;
  }
  if ( (unsigned int)(v28 - 1) > 5 )
  {
LABEL_192:
    QNetworkReply::attribute((QVariant *)&v204);
    v184 = QVariant::toUInt((QVariant *)&v204, nullptr);
    QVariant::~QVariant((QVariant *)&v204);
    if ( v184 != 400 )
    {
      v204 = 2;
      v205 = 0;
      i = nullptr;
      v207 = "default";
      QMessageLogger::critical((QMessageLogger *)&v201);
      v121 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v121 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v122 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(v122, "Operation with gateway failed with error.");
      QString::~QString(v202);
      QString::~QString(v203);
      QDebug::~QDebug((QDebug *)&v201);
      LODWORD(v204) = 21;
      QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
      goto LABEL_101;
    }
    QObject::property((QObject *)&v204, (const char *)v169);
    v186 = QVariant::toInt((QVariant *)&v204, nullptr);
    QVariant::~QVariant((QVariant *)&v204);
    if ( v186 )
    {
      v204 = 2;
      v205 = 0;
      i = nullptr;
      v207 = "default";
      QMessageLogger::critical((QMessageLogger *)&v201);
      v158 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v158 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v159 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(v159, "Operation with gateway failed with certificate request in phase other than login.");
      QString::~QString(v202);
      QString::~QString(v203);
      QDebug::~QDebug((QDebug *)&v201);
      LODWORD(v204) = 20;
      QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
      goto LABEL_101;
    }
    v39 = *((_QWORD *)this + 23) == 0;
    v204 = 2;
    v205 = 0;
    i = nullptr;
    v207 = "default";
    if ( v39 )
    {
      QMessageLogger::debug((QMessageLogger *)&v201);
      v156 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v156 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v157 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(v157, "Gateway requested certificate authentication.");
    }
    else
    {
      QMessageLogger::critical((QMessageLogger *)&v201);
      v134 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v134 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v135 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(v135, "Gateway refused to authenticate on provided user certificate.");
    }
    QString::~QString(v202);
    QString::~QString(v203);
    QDebug::~QDebug((QDebug *)&v201);
    _InterlockedExchange((volatile __int32 *)this + 6, 4);
    vpnSession::stateUpdated(this);
    vpnSession::certificateRequested(this);
    return;
  }
  switch ( v28 )
  {
    case 1LL:
      v204 = 2;
      v205 = 0;
      i = nullptr;
      v207 = "default";
      QMessageLogger::critical((QMessageLogger *)&v201);
      v89 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v89 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v90 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(v90, "Connection with gateway refused.");
      QString::~QString(v202);
      QString::~QString(v203);
      QDebug::~QDebug((QDebug *)&v201);
      LODWORD(v204) = 5;
      QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
      goto LABEL_101;
    case 2LL:
      v204 = 2;
      v205 = 0;
      i = nullptr;
      v207 = "default";
      QMessageLogger::critical((QMessageLogger *)&v201);
      v91 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v91 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v92 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(v92, "Connection with gateway closed prematurely.");
      QString::~QString(v202);
      QString::~QString(v203);
      QDebug::~QDebug((QDebug *)&v201);
      LODWORD(v204) = 6;
      QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
      goto LABEL_101;
    case 3LL:
      v204 = 2;
      v205 = 0;
      i = nullptr;
      v207 = "default";
      QMessageLogger::critical((QMessageLogger *)&v201);
      v100 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v100 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v101 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(v101, "Gateway hostname can't be resolved.");
      QString::~QString(v202);
      QString::~QString(v203);
      QDebug::~QDebug((QDebug *)&v201);
      LODWORD(v204) = 7;
      QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
      goto LABEL_101;
    case 4LL:
      v204 = 2;
      v205 = 0;
      i = nullptr;
      v207 = "default";
      QMessageLogger::critical((QMessageLogger *)&v201);
      v93 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v93 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v94 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(v94, "Connection to gateway timed out.");
      goto LABEL_141;
    case 5LL:
      QObject::dynamicPropertyNames((QObject *)v203);
      QByteArray::QByteArray((QByteArray *)&v204, "WatchdogTimeout", -1);
      v182 = QList<QByteArray>::contains_impl(v203, &v204);
      QByteArray::~QByteArray(&v204);
      QList<QByteArray>::~QList(v203);
      v204 = 2;
      v205 = 0;
      i = nullptr;
      v207 = "default";
      if ( v182 )
      {
        QMessageLogger::critical((QMessageLogger *)&v201);
        v95 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v95 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v96 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v96, "Gateway operation canceled by timeout.");
LABEL_141:
        QString::~QString(v202);
        QString::~QString(v203);
        QDebug::~QDebug((QDebug *)&v201);
        LODWORD(v204) = 8;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
      }
      else
      {
        QMessageLogger::critical((QMessageLogger *)&v201);
        v128 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v128 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v129 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v129, "Gateway operation canceled.");
        QString::~QString(v202);
        QString::~QString(v203);
        QDebug::~QDebug((QDebug *)&v201);
      }
      goto LABEL_101;
    case 6LL:
      QObject::property((QObject *)&v204, (const char *)v169);
      v183 = v205 & 0x3FFFFFFF;
      QVariant::~QVariant((QVariant *)&v204);
      if ( !v183 )
      {
        QObject::property((QObject *)&v204, (const char *)v169);
        v185 = v205 & 0x3FFFFFFF;
        QVariant::~QVariant((QVariant *)&v204);
        v204 = 2;
        v205 = 0;
        i = nullptr;
        v207 = "default";
        if ( v185 )
        {
          QMessageLogger::critical((QMessageLogger *)&v201);
          v130 = v201;
          if ( *(int *)(v201 + 40) > 1 )
            *(_DWORD *)(v201 + 72) |= 1u;
          *(_BYTE *)(v130 + 32) = 0;
          QString::QString((QString *)v203, "  Vx%1 ");
          QString::arg(v202, v203, this, 16, 16, 48);
          v131 = QDebug::operator<<(&v201, v202);
          QDebug::operator<<(v131, "SSL handshake with gateway failed as peer untrusted.");
          QString::~QString(v202);
          QString::~QString(v203);
          QDebug::~QDebug((QDebug *)&v201);
          LODWORD(v204) = 10;
          QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
          goto LABEL_101;
        }
        QMessageLogger::critical((QMessageLogger *)&v201);
        v132 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v132 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v133 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v133, "SSL handshake with gateway failed.");
        goto LABEL_151;
      }
      v97 = *((_DWORD *)this + 6);
      v207 = "default";
      v204 = 2;
      v205 = 0;
      i = nullptr;
      if ( v97 != 2 )
      {
        QMessageLogger::critical((QMessageLogger *)&v201);
        v98 = v201;
        if ( *(int *)(v201 + 40) > 1 )
          *(_DWORD *)(v201 + 72) |= 1u;
        *(_BYTE *)(v98 + 32) = 0;
        QString::QString((QString *)v203, "  Vx%1 ");
        QString::arg(v202, v203, this, 16, 16, 48);
        v99 = QDebug::operator<<(&v201, v202);
        QDebug::operator<<(v99, "SSL handshake with gateway failed as result of CRL error on stage other than Login.");
LABEL_151:
        QString::~QString(v202);
        QString::~QString(v203);
        QDebug::~QDebug((QDebug *)&v201);
        LODWORD(v204) = 9;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v204);
        goto LABEL_101;
      }
      QMessageLogger::critical((QMessageLogger *)&v201);
      v154 = v201;
      if ( *(int *)(v201 + 40) > 1 )
        *(_DWORD *)(v201 + 72) |= 1u;
      *(_BYTE *)(v154 + 32) = 0;
      QString::QString((QString *)v203, "  Vx%1 ");
      QString::arg(v202, v203, this, 16, 16, 48);
      v155 = QDebug::operator<<(&v201, v202);
      QDebug::operator<<(
        v155,
        "SSL handshake with gateway failed as result of CRL error during Login stage. Decision needed.");
      QString::~QString(v202);
      QString::~QString(v203);
      QDebug::~QDebug((QDebug *)&v201);
      _InterlockedExchange((volatile __int32 *)this + 6, 5);
      vpnSession::stateUpdated(this);
      vpnSession::crlDecisionRequested(this);
      break;
    default:
      goto LABEL_192;
  }
}
