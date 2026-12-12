// EA 0x5047c0 vpnSession::onHttpTransactionFinished(QNetworkReply *)
void __fastcall vpnSession::onHttpTransactionFinished(vpnSession *this, QNetworkReply *a2)
{
  int *v3; // rax
  int *v4; // rdx
  __int64 v5; // rax
  __int64 v6; // rsi
  QTimer **v7; // rax
  QTimer **v8; // rdx
  int v9; // r15d
  int v10; // eax
  int v11; // r15d
  __int64 v12; // rdx
  __int64 v13; // rcx
  int v14; // r15d
  int v15; // r15d
  int v16; // r15d
  __int64 v17; // rax
  __int64 v18; // rax
  __int64 v19; // r15
  __int64 v20; // rax
  __int64 v21; // r15
  int v22; // esi
  __int64 v23; // rax
  __int64 v24; // rax
  __int64 v25; // r15
  int v26; // ecx
  __int64 v27; // rax
  __int64 v28; // rax
  __int64 v29; // rax
  __int64 v30; // rax
  QObject *v31; // rax
  const QNetworkCookie *v32; // rsi
  __int64 v33; // rax
  const QNetworkCookie *v34; // rax
  bool v35; // zf
  int v36; // r15d
  const QNetworkCookie *v37; // rsi
  __int64 v38; // rax
  const QNetworkCookie *v39; // rax
  int v40; // r15d
  int v41; // ebx
  void *v42; // rdi
  __int64 v43; // rax
  QtPrivate::RefCount *v44; // rax
  __int64 v45; // rax
  __int64 v46; // r12
  __int64 v47; // rax
  __int64 v48; // rdx
  __int64 v49; // rcx
  char v50; // r15
  int v51; // ebx
  __int64 v52; // rax
  __int64 v53; // rax
  __int64 v54; // rax
  __int64 v55; // rax
  __int64 v56; // rax
  __int64 v57; // rax
  int v58; // ebx
  __int64 v59; // rax
  __int64 v60; // rax
  int v61; // ebx
  QReadWriteLock *v62; // rax
  __int64 v63; // rax
  __int64 v64; // rax
  __int64 v65; // rax
  __int64 v66; // rax
  __int64 v67; // rax
  unsigned int v68; // eax
  __int64 v69; // rax
  __int64 v70; // rax
  __int64 v71; // rax
  __int64 v72; // rax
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
  int v93; // eax
  __int64 v94; // rax
  __int64 v95; // rax
  __int64 v96; // rax
  __int64 v97; // rax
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
  QtPrivate::RefCount *v110; // rax
  __int64 v111; // rax
  __int64 v112; // r12
  __int64 v113; // rax
  __int64 v114; // rdx
  __int64 v115; // rcx
  char v116; // r15
  __int64 v117; // rax
  __int64 v118; // rax
  __int64 v119; // rax
  __int64 v120; // rax
  __int64 v121; // rdx
  __int64 v122; // rcx
  char v123; // r15
  __int64 v124; // rax
  __int64 v125; // rax
  __int64 v126; // rax
  __int64 v127; // rax
  __int64 v128; // rax
  __int64 v129; // rax
  __int64 v130; // rax
  __int64 v131; // rax
  __int64 v132; // rax
  __int64 v133; // rax
  __int64 v134; // rax
  __int64 v135; // rax
  QReadWriteLock *v136; // rax
  int v137; // edx
  const char *v138; // r15
  int v139; // ecx
  _BYTE *v140; // rax
  int v141; // edx
  QtPrivate::RefCount *v142; // rax
  QtPrivate::RefCount *v143; // rdx
  __int64 v144; // rax
  __int64 v145; // rax
  __int64 v146; // rax
  __int64 v147; // rax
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
  int v163; // [rsp+10h] [rbp-E8h]
  char v164; // [rsp+10h] [rbp-E8h]
  int v165; // [rsp+18h] [rbp-E0h]
  char *v166; // [rsp+18h] [rbp-E0h]
  char Tunnels; // [rsp+18h] [rbp-E0h]
  int v168; // [rsp+20h] [rbp-D8h]
  char refreshed; // [rsp+20h] [rbp-D8h]
  int v170; // [rsp+20h] [rbp-D8h]
  char v171; // [rsp+20h] [rbp-D8h]
  int v172; // [rsp+20h] [rbp-D8h]
  int v173; // [rsp+20h] [rbp-D8h]
  int v174; // [rsp+20h] [rbp-D8h]
  int v175; // [rsp+20h] [rbp-D8h]
  char hasRawHeader; // [rsp+20h] [rbp-D8h]
  int v177; // [rsp+20h] [rbp-D8h]
  __int64 v178; // [rsp+38h] [rbp-C0h]
  int v179; // [rsp+4Ch] [rbp-ACh] BYREF
  __int64 v180; // [rsp+50h] [rbp-A8h] BYREF
  int v181; // [rsp+58h] [rbp-A0h] BYREF
  int v182; // [rsp+60h] [rbp-98h] BYREF
  QtPrivate::RefCount *v183; // [rsp+68h] [rbp-90h] BYREF
  QtPrivate::RefCount *v184; // [rsp+70h] [rbp-88h] BYREF
  __int64 v185; // [rsp+78h] [rbp-80h] BYREF
  QReadWriteLock *v186[2]; // [rsp+80h] [rbp-78h] BYREF
  int v187[2]; // [rsp+90h] [rbp-68h] BYREF
  __int64 v188; // [rsp+A0h] [rbp-58h] BYREF
  __int64 v189; // [rsp+A8h] [rbp-50h]
  QTimer **i; // [rsp+B0h] [rbp-48h]
  char *v191; // [rsp+B8h] [rbp-40h]

  *(_QWORD *)v187 = QArrayData::shared_null;
  v186[0] = (QReadWriteLock *)QListData::shared_null;
  qt_qFindChildren_helper(a2, v187, &QTimer::staticMetaObject, v186, 1);
  v3 = (int *)v186[0];
  v186[0] = (QReadWriteLock *)QListData::shared_null;
  v188 = (__int64)v3;
  v4 = v3 + 4;
  v189 = (__int64)&v3[2 * v3[2] + 4];
  v5 = v3[3];
  LODWORD(v191) = 1;
  i = (QTimer **)&v4[2 * v5];
  QList<QTimer *>::~QList(v186, v187);
  QString::~QString(v187);
  v6 = (unsigned int)v191;
  if ( (_DWORD)v191 )
  {
    v7 = (QTimer **)v189;
    v8 = i;
    while ( v7 != v8 )
    {
      QTimer::stop(*v7);
      v8 = i;
      LODWORD(v191) = 1;
      v7 = (QTimer **)(v189 + 8);
      v189 += 8;
    }
  }
  QList<QTimer *>::~QList(&v188, v6);
  QNetworkReply::attribute((QVariant *)&v188);
  v9 = QVariant::toUInt((QVariant *)&v188, nullptr);
  QVariant::~QVariant((QVariant *)&v188);
  if ( v9 )
    vpnSession::printReply(this, a2);
  QNetworkReply::sslConfiguration((QNetworkReply *)&v188);
  QSslConfiguration::peerCertificateChain((QSslConfiguration *)v187);
  vpnSession::setPeerCertChain(this, (__int64 *)v187);
  QList<QSslCertificate>::~QList(v187, v187);
  QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v188);
  if ( *((_BYTE *)this + 239) )
  {
    v10 = *(_DWORD *)(*((_QWORD *)this + 42) + 80LL);
    if ( v10 != 811 && (unsigned int)(v10 - 979) > 1 )
    {
      v188 = 2;
      v191 = "default";
      v189 = 0;
      i = nullptr;
      QMessageLogger::critical((QMessageLogger *)&v185);
      v29 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v29 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v30 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(v30, "GOST based communication required but peer gateway using non GOST certificate.");
      QString::~QString(v186);
      QString::~QString(v187);
      QDebug::~QDebug((QDebug *)&v185);
      LODWORD(v188) = 33;
      QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
      vpnSession::stop(this, (int)&v188);
LABEL_43:
      v31 = a2;
      if ( *((QNetworkReply **)this + 31) != a2 )
        return;
LABEL_73:
      QObject::deleteLater(v31);
      *((_QWORD *)this + 31) = 0;
      return;
    }
  }
  QObject::property((QObject *)&v188, (const char *)a2);
  v11 = QVariant::toInt((QVariant *)&v188, nullptr);
  QVariant::~QVariant((QVariant *)&v188);
  if ( !v11 )
  {
    QByteArray::QByteArray((QByteArray *)&v188, "X-NG-Password-Change", -1);
    QNetworkReply::rawHeader((QNetworkReply *)v187, a2);
    QString::QString((QString *)&v181, (const QByteArray *)v187);
    QByteArray::~QByteArray(v187);
    QByteArray::~QByteArray(&v188);
    QString::QString((QString *)&v182, "prohibited");
    v14 = (unsigned __int8)operator==(&v181, &v182, v12, v13);
    QString::~QString(&v182);
    if ( !(_BYTE)v14 )
    {
      QString::QString((QString *)&v183, "allowed");
      v50 = operator==(&v181, &v183, v48, v49);
      QString::~QString(&v183);
      if ( v50 )
      {
        *((_DWORD *)this + 39) = 1;
        goto LABEL_13;
      }
      QString::QString((QString *)&v184, "suggested");
      v116 = operator==(&v181, &v184, v114, v115);
      QString::~QString(&v184);
      if ( v116 )
      {
        *((_DWORD *)this + 39) = 2;
        goto LABEL_13;
      }
      QString::QString((QString *)&v188, "required");
      v123 = operator==(&v181, &v188, v121, v122);
      QString::~QString(&v188);
      if ( v123 )
      {
        *((_DWORD *)this + 39) = 3;
        goto LABEL_13;
      }
    }
    *((_DWORD *)this + 39) = 0;
LABEL_13:
    *((_DWORD *)this + 38) = 0;
    QByteArray::QByteArray((QByteArray *)&v188, "X-NG-Request-Password", -1);
    QNetworkReply::rawHeader((QNetworkReply *)&v185, a2);
    v163 = qstrcmp((const QByteArray *)&v185, "0");
    QByteArray::~QByteArray(&v185);
    QByteArray::~QByteArray(&v188);
    if ( v163 )
      *((_DWORD *)this + 38) |= 1u;
    QByteArray::QByteArray((QByteArray *)&v188, "X-NG-Request-OTP-PIN", -1);
    QNetworkReply::rawHeader((QNetworkReply *)v186, a2);
    v15 = qstrcmp((const QByteArray *)v186, "1");
    QByteArray::~QByteArray(v186);
    QByteArray::~QByteArray(&v188);
    if ( !v15 )
      *((_DWORD *)this + 38) |= 2u;
    QByteArray::QByteArray((QByteArray *)&v188, "X-NG-Request-OTP", -1);
    QNetworkReply::rawHeader((QNetworkReply *)v187, a2);
    v16 = qstrcmp((const QByteArray *)v187, "1");
    QByteArray::~QByteArray(v187);
    QByteArray::~QByteArray(&v188);
    if ( !v16 )
      *((_DWORD *)this + 38) |= 4u;
    QString::~QString(&v181);
  }
  if ( !(unsigned int)QNetworkReply::error(a2) )
  {
    QObject::property((QObject *)&v188, (const char *)a2);
    v25 = (unsigned int)QVariant::toInt((QVariant *)&v188, nullptr);
    QVariant::~QVariant((QVariant *)&v188);
    switch ( v25 )
    {
      case 0LL:
        if ( *((_DWORD *)this + 39) != 3 )
          goto LABEL_46;
        v188 = 2;
        v191 = "default";
        v189 = 0;
        i = nullptr;
        QMessageLogger::critical((QMessageLogger *)&v185);
        v104 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v104 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v105 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v105, "Gateway demanded user password change.");
        goto LABEL_39;
      case 1LL:
LABEL_46:
        QIODevice::readAll((QIODevice *)&v183);
        QNetworkReply::header((QVariant *)&v188);
        QtPrivate::QVariantValueHelper<QList<QNetworkCookie>>::metaType(&v182, &v188);
        QVariant::~QVariant((QVariant *)&v188);
        v166 = (char *)this + 256;
        QNetworkCookie::QNetworkCookie((QNetworkCookie *)&v181, (vpnSession *)((char *)this + 256));
        QList<QNetworkCookie>::QList(&v188, &v182);
        v32 = (const QNetworkCookie *)(v188 + 16 + 8LL * *(int *)(v188 + 8));
        v189 = (__int64)v32;
        v33 = *(int *)(v188 + 12);
        LODWORD(v191) = 1;
        v34 = (const QNetworkCookie *)(v188 + 16 + 8 * v33);
        for ( i = (QTimer **)v34; v34 != v32; v34 = (const QNetworkCookie *)i )
        {
          QNetworkCookie::QNetworkCookie((QNetworkCookie *)v187, v32);
          if ( (_DWORD)v191 )
          {
            QNetworkCookie::name((QNetworkCookie *)&v184);
            v36 = qstrcmp((const QByteArray *)&v184, "nginxauth");
            QByteArray::~QByteArray(&v184);
            if ( !v36 )
              QNetworkCookie::operator=(v166, v187);
            LODWORD(v191) = 0;
          }
          QNetworkCookie::~QNetworkCookie((QNetworkCookie *)v187);
          v35 = (unsigned int)v191 == 1;
          LODWORD(v191) = (unsigned int)v191 ^ 1;
          v32 = (const QNetworkCookie *)(v189 + 8);
          v189 += 8;
          if ( v35 )
            break;
        }
        QList<QNetworkCookie>::~QList(&v188);
        QNetworkCookie::value((QNetworkCookie *)v187);
        v51 = *(_DWORD *)(*(_QWORD *)v187 + 4LL);
        QByteArray::~QByteArray(v187);
        if ( !v51 )
        {
          v188 = 2;
          v191 = "default";
          v189 = 0;
          i = nullptr;
          QMessageLogger::critical((QMessageLogger *)&v185);
          v52 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v52 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v53 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v53, "No auth cookie found on LoginTransaction stage. VPN session closed.");
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          vpnSession::stop(this, (int)"No auth cookie found on LoginTransaction stage. VPN session closed.");
LABEL_80:
          QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&v181);
          QList<QNetworkCookie>::~QList(&v182);
          QByteArray::~QByteArray(&v183);
LABEL_70:
          v188 = 2;
          v189 = 0;
          i = nullptr;
          v191 = "default";
          QMessageLogger::debug((QMessageLogger *)&v183);
          v44 = v183;
          if ( *((int *)v183 + 10) > 1 )
            *((_DWORD *)v183 + 18) |= 1u;
          *((_BYTE *)v44 + 32) = 0;
          QString::QString((QString *)&v185, "  Vx%1 ");
          QString::arg(&v184, &v185, this, 16, 16, 48);
          v45 = QDebug::operator<<(&v183, &v184);
          v46 = QDebug::operator<<(v45, "VPN session ");
          QObject::property((QObject *)v187, (const char *)a2);
          QVariant::toString((QVariant *)v186);
          v47 = QDebug::operator<<(v46, v186);
          QDebug::operator<<(v47, " finished");
          QString::~QString(v186);
          QVariant::~QVariant((QVariant *)v187);
          QString::~QString(&v184);
          QString::~QString(&v185);
          QDebug::~QDebug((QDebug *)&v183);
          v31 = a2;
          if ( *((QNetworkReply **)this + 31) == a2 )
            goto LABEL_73;
          return;
        }
        if ( !(unsigned __int8)QNetworkCookie::operator==(v166, &v181) )
        {
          QNetworkCookie::value((QNetworkCookie *)&v188);
          vpnSession::computeSessionId((QByteArray *)v187, (const QByteArray *)&v188);
          QString::fromLatin1((QString *)&v185, (const QByteArray *)v187);
          v54 = *((_QWORD *)this + 33);
          *((_QWORD *)this + 33) = v185;
          v185 = v54;
          QString::~QString(&v185);
          QByteArray::~QByteArray(v187);
          QByteArray::~QByteArray(&v188);
          v188 = 2;
          v189 = 0;
          i = nullptr;
          v191 = "default";
          QMessageLogger::debug((QMessageLogger *)&v185);
          v55 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v55 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v56 = QDebug::operator<<(&v185, v186);
          v57 = QDebug::operator<<(v56, "Current SessionId is ");
          QDebug::operator<<(v57, (char *)this + 264);
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
        }
        QNetworkReply::attribute((QVariant *)&v188);
        v58 = QVariant::toUInt((QVariant *)&v188, nullptr);
        QVariant::~QVariant((QVariant *)&v188);
        if ( v58 == 200 )
        {
          if ( *((_DWORD *)this + 39) == 2 )
            vpnSession::credentialsChangeSuggested(this);
          _InterlockedExchange((volatile __int32 *)this + 6, 8);
          vpnSession::stateUpdated(this);
          v188 = (__int64)v183;
          QtPrivate::RefCount::ref(v183);
          Tunnels = vpnSession::createTunnels((__int64)this, (QByteArray *)&v188);
          QByteArray::~QByteArray(&v188);
          if ( Tunnels )
            goto LABEL_80;
        }
        else
        {
          if ( v58 == 302 )
          {
            QByteArray::QByteArray((QByteArray *)v187, "X-NG-Extra-auth-type", -1);
            if ( (unsigned __int8)QNetworkReply::hasRawHeader(a2, (const QByteArray *)v187) )
            {
              QByteArray::QByteArray((QByteArray *)&v188, "Location", -1);
              if ( (unsigned __int8)QNetworkReply::hasRawHeader(a2, (const QByteArray *)&v188) )
              {
                QByteArray::~QByteArray(&v188);
                QByteArray::~QByteArray(v187);
                QByteArray::QByteArray((QByteArray *)&v188, "X-NG-Extra-auth-type", -1);
                QNetworkReply::rawHeader((QNetworkReply *)v187, a2);
                QString::fromLatin1((QString *)&v184, (const QByteArray *)v187);
                QByteArray::~QByteArray(v187);
                QByteArray::~QByteArray(&v188);
                QByteArray::QByteArray((QByteArray *)&v188, "X-NG-Extra-auth-message", -1);
                QNetworkReply::rawHeader((QNetworkReply *)v187, a2);
                QUrl::fromPercentEncoding((QUrl *)v186, (const QByteArray *)v187);
                v136 = *((QReadWriteLock **)this + 20);
                *((QReadWriteLock **)this + 20) = v186[0];
                v186[0] = v136;
                QString::~QString(v186);
                QByteArray::~QByteArray(v187);
                QByteArray::~QByteArray(&v188);
                QByteArray::QByteArray((QByteArray *)v187, "Location", -1);
                QNetworkReply::rawHeader((QNetworkReply *)v186, a2);
                if ( (unsigned __int8)QByteArray::isNull((QByteArray *)v186) )
                {
                  v142 = (QtPrivate::RefCount *)QArrayData::shared_null;
                }
                else
                {
                  v137 = *((_DWORD *)v186[0] + 1);
                  v138 = (char *)v186[0] + *((_QWORD *)v186[0] + 2);
                  if ( v137 )
                  {
                    v139 = 0;
                    v140 = (char *)v186[0] + *((_QWORD *)v186[0] + 2);
                    do
                    {
                      if ( !*v140 )
                        break;
                      ++v139;
                      ++v140;
                    }
                    while ( v137 != v139 );
                    v141 = v139;
                    if ( v139 == -1 )
                      v141 = strlen((const char *)v186[0] + *((_QWORD *)v186[0] + 2));
                  }
                  else
                  {
                    v141 = 0;
                  }
                  QString::fromUtf8_helper((QString *)&v188, v138, v141);
                  v142 = (QtPrivate::RefCount *)v188;
                }
                v143 = *((QtPrivate::RefCount **)this + 21);
                *((_QWORD *)this + 21) = v142;
                v188 = (__int64)v143;
                QString::~QString(&v188);
                QByteArray::~QByteArray(v186);
                QByteArray::~QByteArray(v187);
                if ( (unsigned __int8)QString::operator==(v184, "OTP") )
                {
                  v35 = *((_QWORD *)this + 22) == (_QWORD)QArrayData::shared_null;
                  v188 = 2;
                  v189 = 0;
                  i = nullptr;
                  v191 = "default";
                  if ( v35 )
                  {
                    QMessageLogger::debug((QMessageLogger *)&v185);
                    v148 = v185;
                    if ( *(int *)(v185 + 40) > 1 )
                      *(_DWORD *)(v185 + 72) |= 1u;
                    *(_BYTE *)(v148 + 32) = 0;
                    QString::QString((QString *)v187, "  Vx%1 ");
                    QString::arg(v186, v187, this, 16, 16, 48);
                    v149 = QDebug::operator<<(&v185, v186);
                    QDebug::operator<<(v149, "Gateway requested OTP extra authentication.");
                  }
                  else
                  {
                    QMessageLogger::critical((QMessageLogger *)&v185);
                    v144 = v185;
                    if ( *(int *)(v185 + 40) > 1 )
                      *(_DWORD *)(v185 + 72) |= 1u;
                    *(_BYTE *)(v144 + 32) = 0;
                    QString::QString((QString *)v187, "  Vx%1 ");
                    QString::arg(v186, v187, this, 16, 16, 48);
                    v145 = QDebug::operator<<(&v185, v186);
                    QDebug::operator<<(v145, "Gateway refused to authenticate on provided OTP.");
                  }
                  QString::~QString(v186);
                  QString::~QString(v187);
                  QDebug::~QDebug((QDebug *)&v185);
                  v188 = *((_QWORD *)this + 20);
                  QtPrivate::RefCount::ref((QtPrivate::RefCount *)v188);
                  vpnSession::otpRequested(this, &v188);
                  QString::~QString(&v188);
                  _InterlockedExchange((volatile __int32 *)this + 6, 6);
                  vpnSession::stateUpdated(this);
                  QString::~QString(&v184);
                  QNetworkCookie::~QNetworkCookie((QNetworkCookie *)&v181);
                  QList<QNetworkCookie>::~QList(&v182);
                  QByteArray::~QByteArray(&v183);
                  return;
                }
                v188 = 2;
                v191 = "default";
                v189 = 0;
                i = nullptr;
                QMessageLogger::critical((QMessageLogger *)&v185);
                v146 = v185;
                if ( *(int *)(v185 + 40) > 1 )
                  *(_DWORD *)(v185 + 72) |= 1u;
                *(_BYTE *)(v146 + 32) = 0;
                QString::QString((QString *)v187, "  Vx%1 ");
                QString::arg(v186, v187, this, 16, 16, 48);
                v147 = QDebug::operator<<(&v185, v186);
                QDebug::operator<<(v147, "Requested extra authentication of unknown type.");
                QString::~QString(v186);
                QString::~QString(v187);
                QDebug::~QDebug((QDebug *)&v185);
                LODWORD(v188) = 21;
                QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
                QString::~QString(&v184);
                goto LABEL_167;
              }
              QByteArray::~QByteArray(&v188);
              QByteArray::~QByteArray(v187);
            }
            else
            {
              QByteArray::~QByteArray(v187);
            }
            v188 = 2;
            v191 = "default";
            v189 = 0;
            i = nullptr;
            QMessageLogger::critical((QMessageLogger *)&v185);
            v59 = v185;
            if ( *(int *)(v185 + 40) > 1 )
              *(_DWORD *)(v185 + 72) |= 1u;
            *(_BYTE *)(v59 + 32) = 0;
            QString::QString((QString *)v187, "  Vx%1 ");
            QString::arg(v186, v187, this, 16, 16, 48);
            v60 = QDebug::operator<<(&v185, v186);
            QDebug::operator<<(
              v60,
              "Operation with gateway failed with error as redirect reply does not contain headers for extra auth.");
          }
          else
          {
            v188 = 2;
            v191 = "default";
            v189 = 0;
            i = nullptr;
            QMessageLogger::critical((QMessageLogger *)&v185);
            v102 = v185;
            if ( *(int *)(v185 + 40) > 1 )
              *(_DWORD *)(v185 + 72) |= 1u;
            *(_BYTE *)(v102 + 32) = 0;
            QString::QString((QString *)v187, "  Vx%1 ");
            QString::arg(v186, v187, this, 16, 16, 48);
            v103 = QDebug::operator<<(&v185, v186);
            QDebug::operator<<(
              v103,
              "Operation with gateway failed with unused HTTP reply received in Login or ExtraAuth phase.");
          }
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          LODWORD(v188) = 21;
          QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
        }
LABEL_167:
        vpnSession::stop(this, (int)&v188);
        goto LABEL_80;
      case 2LL:
        v186[0] = (vpnSession *)((char *)this + 16);
        QWriteLocker::relock((QWriteLocker *)v186);
        v42 = *((void **)this + 43);
        *((_OWORD *)this + 21) = 0;
        if ( v42 )
          QSharedPointer<certificateRevocationList>::deref(v42);
        v43 = *((_QWORD *)this + 44);
        *((_QWORD *)this + 44) = QListData::shared_null;
        v188 = (__int64)QListData::shared_null;
        *(_QWORD *)v187 = v43;
        QList<QSslCertificate>::~QList(v187, 0);
        QList<QSslCertificate>::~QList(&v188, 0);
        if ( v186[0] && ((__int64)v186[0] & 1) != 0 )
        {
          v186[0] = (QReadWriteLock *)((unsigned __int64)v186[0] & ~1uLL);
          QReadWriteLock::unlock(v186[0]);
        }
        _InterlockedExchange((volatile __int32 *)this + 6, 0);
        vpnSession::stateUpdated(this);
        vpnSession::stopped(this);
        goto LABEL_70;
      case 3LL:
        QIODevice::readAll((QIODevice *)&v184);
        QNetworkReply::header((QVariant *)&v188);
        QtPrivate::QVariantValueHelper<QList<QNetworkCookie>>::metaType(&v183, &v188);
        QVariant::~QVariant((QVariant *)&v188);
        QList<QNetworkCookie>::QList(&v188, &v183);
        v37 = (const QNetworkCookie *)(v188 + 16 + 8LL * *(int *)(v188 + 8));
        v189 = (__int64)v37;
        v38 = *(int *)(v188 + 12);
        LODWORD(v191) = 1;
        v39 = (const QNetworkCookie *)(v188 + 16 + 8 * v38);
        for ( i = (QTimer **)v39; v39 != v37; v39 = (const QNetworkCookie *)i )
        {
          QNetworkCookie::QNetworkCookie((QNetworkCookie *)v186, v37);
          if ( (_DWORD)v191 )
          {
            QNetworkCookie::name((QNetworkCookie *)v187);
            v40 = qstrcmp((const QByteArray *)v187, "nginxauth");
            QByteArray::~QByteArray(v187);
            if ( !v40 )
              QNetworkCookie::operator=((char *)this + 256, v186);
            LODWORD(v191) = 0;
          }
          QNetworkCookie::~QNetworkCookie((QNetworkCookie *)v186);
          v35 = (unsigned int)v191 == 1;
          LODWORD(v191) = (unsigned int)v191 ^ 1;
          v37 = (const QNetworkCookie *)(v189 + 8);
          v189 += 8;
          if ( v35 )
            break;
        }
        QList<QNetworkCookie>::~QList(&v188);
        QNetworkCookie::value((QNetworkCookie *)&v188);
        v61 = *(_DWORD *)(v188 + 4);
        QByteArray::~QByteArray(&v188);
        if ( v61 )
        {
          QNetworkCookie::value((QNetworkCookie *)&v188);
          vpnSession::computeSessionId((QByteArray *)v187, (const QByteArray *)&v188);
          QString::fromLatin1((QString *)v186, (const QByteArray *)v187);
          v62 = *((QReadWriteLock **)this + 33);
          *((QReadWriteLock **)this + 33) = v186[0];
          v186[0] = v62;
          QString::~QString(v186);
          QByteArray::~QByteArray(v187);
          QByteArray::~QByteArray(&v188);
          v188 = 2;
          v189 = 0;
          i = nullptr;
          v191 = "default";
          QMessageLogger::debug((QMessageLogger *)&v185);
          v63 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v63 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v64 = QDebug::operator<<(&v185, v186);
          v65 = QDebug::operator<<(v64, "Current SessionId changed to ");
          QDebug::operator<<(v65, (char *)this + 264);
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          _InterlockedExchange((volatile __int32 *)this + 6, 14);
          vpnSession::stateUpdated(this);
          v188 = (__int64)v184;
          QtPrivate::RefCount::ref(v184);
          refreshed = vpnSession::refreshTunnels((__int64)this, (QByteArray *)&v188);
          QByteArray::~QByteArray(&v188);
          if ( !refreshed )
            vpnSession::stop(this, (int)&v188);
        }
        else
        {
          v188 = 2;
          v191 = "default";
          v189 = 0;
          i = nullptr;
          QMessageLogger::critical((QMessageLogger *)&v185);
          v98 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v98 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v99 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v99, "No auth cookie found on RefreshTransaction stage. VPN session closed.");
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          vpnSession::stop(this, (int)"No auth cookie found on RefreshTransaction stage. VPN session closed.");
        }
        QList<QNetworkCookie>::~QList(&v183);
        QByteArray::~QByteArray(&v184);
        goto LABEL_70;
      case 4LL:
        QNetworkReply::attribute((QVariant *)&v188);
        v41 = QVariant::toUInt((QVariant *)&v188, nullptr);
        QVariant::~QVariant((QVariant *)&v188);
        if ( v41 == 200 )
        {
          if ( *((_DWORD **)this + 16) != QArrayData::shared_null )
          {
            v188 = *((_QWORD *)this + 16);
            *((_QWORD *)this + 16) = QArrayData::shared_null;
            QString::~QString(&v188);
          }
          vpnSession::login(this);
        }
        else
        {
          v188 = 2;
          v191 = "default";
          v189 = 0;
          i = nullptr;
          QMessageLogger::critical((QMessageLogger *)&v185);
          v100 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v100 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v101 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v101, "Unexpected status code change password on remote gate return. VPN session closed.");
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          LODWORD(v188) = 28;
          QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
          _InterlockedExchange((volatile __int32 *)this + 6, 0);
          vpnSession::stateUpdated(this);
          vpnSession::stopped(this);
        }
        goto LABEL_70;
      default:
        goto LABEL_70;
    }
  }
  v188 = 2;
  v189 = 0;
  i = nullptr;
  v191 = "default";
  QMessageLogger::debug((QMessageLogger *)&v180);
  v17 = v180;
  if ( *(int *)(v180 + 40) > 1 )
    *(_DWORD *)(v180 + 72) |= 1u;
  *(_BYTE *)(v17 + 32) = 0;
  QString::QString((QString *)&v182, "  Vx%1 ");
  QString::arg(&v181, &v182, this, 16, 16, 48);
  v18 = QDebug::operator<<(&v180, &v181);
  v19 = QDebug::operator<<(v18, "VPN session ");
  QObject::property((QObject *)v186, (const char *)a2);
  QVariant::toString((QVariant *)&v183);
  v20 = QDebug::operator<<(v19, &v183);
  v21 = QDebug::operator<<(v20, " finished with error: ");
  v179 = QNetworkReply::error(a2);
  v22 = QMetaTypeId<QNetworkReply::NetworkError>::qt_metatype_id(void)::metatype_id;
  if ( !QMetaTypeId<QNetworkReply::NetworkError>::qt_metatype_id(void)::metatype_id )
  {
    QMetaObject::normalizedType((QMetaObject *)v187, "QNetworkReply::NetworkError");
    v165 = QMetaType::registerNormalizedType(
             v187,
             QtMetaTypePrivate::QMetaTypeFunctionHelper<QNetworkReply::NetworkError,true>::Destruct,
             QtMetaTypePrivate::QMetaTypeFunctionHelper<QNetworkReply::NetworkError,true>::Construct,
             4,
             276,
             &QNetworkReply::staticMetaObject);
    QByteArray::~QByteArray(v187);
    v22 = v165;
    QMetaTypeId<QNetworkReply::NetworkError>::qt_metatype_id(void)::metatype_id = v165;
  }
  QVariant::QVariant((QVariant *)v187, v22, &v179, 0);
  QVariant::toString((QVariant *)&v184);
  v23 = QDebug::operator<<(v21, &v184);
  v178 = QDebug::operator<<(v23, ", ");
  QIODevice::errorString((QIODevice *)&v185);
  QDebug::operator<<(v178, &v185);
  QString::~QString(&v185);
  QString::~QString(&v184);
  QVariant::~QVariant((QVariant *)v187);
  QString::~QString(&v183);
  QVariant::~QVariant((QVariant *)v186);
  QString::~QString(&v181);
  QString::~QString(&v182);
  QDebug::~QDebug((QDebug *)&v180);
  v24 = QNetworkReply::error(a2);
  if ( (unsigned int)v24 > 0x69 )
  {
    if ( (_DWORD)v24 == 204 )
    {
      QObject::property((QObject *)&v188, (const char *)a2);
      v168 = QVariant::toInt((QVariant *)&v188, nullptr);
      QVariant::~QVariant((QVariant *)&v188);
      switch ( v168 )
      {
        case 1:
          v188 = 2;
          v189 = 0;
          i = nullptr;
          v191 = "default";
          QMessageLogger::critical((QMessageLogger *)&v185);
          v106 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v106 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v107 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v107, "Gateway refused provided OTP.");
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          LODWORD(v188) = 13;
          QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
          break;
        case 4:
          QByteArray::QByteArray((QByteArray *)&v188, "X-NG-Auth-Error-Code", -1);
          hasRawHeader = QNetworkReply::hasRawHeader(a2, (const QByteArray *)&v188);
          QByteArray::~QByteArray(&v188);
          if ( !hasRawHeader )
            goto LABEL_225;
          QByteArray::QByteArray((QByteArray *)&v188, "X-NG-Auth-Error-Code", -1);
          QNetworkReply::rawHeader((QNetworkReply *)v187, a2);
          v177 = QByteArray::toInt((QByteArray *)v187, nullptr, 10);
          QByteArray::~QByteArray(v187);
          QByteArray::~QByteArray(&v188);
          switch ( v177 )
          {
            case 3:
              v188 = 2;
              v189 = 0;
              i = nullptr;
              v191 = "default";
              QMessageLogger::debug((QMessageLogger *)&v185);
              v160 = v185;
              if ( *(int *)(v185 + 40) > 1 )
                *(_DWORD *)(v185 + 72) |= 1u;
              *(_BYTE *)(v160 + 32) = 0;
              QString::QString((QString *)v187, "  Vx%1 ");
              QString::arg(v186, v187, this, 16, 16, 48);
              v161 = QDebug::operator<<(&v185, v186);
              QDebug::operator<<(
                v161,
                "Gateway refused password change proposal. LDAP error. Contact your administrator.");
              QString::~QString(v186);
              QString::~QString(v187);
              QDebug::~QDebug((QDebug *)&v185);
              LODWORD(v188) = 31;
              QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
              goto LABEL_101;
            case 9:
              v188 = 2;
              v189 = 0;
              i = nullptr;
              v191 = "default";
              QMessageLogger::debug((QMessageLogger *)&v185);
              v156 = v185;
              if ( *(int *)(v185 + 40) > 1 )
                *(_DWORD *)(v185 + 72) |= 1u;
              *(_BYTE *)(v156 + 32) = 0;
              QString::QString((QString *)v187, "  Vx%1 ");
              QString::arg(v186, v187, this, 16, 16, 48);
              v157 = QDebug::operator<<(&v185, v186);
              QDebug::operator<<(v157, "Gateway refused password change proposal. Unacceptable new password.");
              QString::~QString(v186);
              QString::~QString(v187);
              QDebug::~QDebug((QDebug *)&v185);
              LODWORD(v188) = 30;
              QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
              goto LABEL_101;
            case 2:
              v188 = 2;
              v189 = 0;
              i = nullptr;
              v191 = "default";
              QMessageLogger::debug((QMessageLogger *)&v185);
              v158 = v185;
              if ( *(int *)(v185 + 40) > 1 )
                *(_DWORD *)(v185 + 72) |= 1u;
              *(_BYTE *)(v158 + 32) = 0;
              QString::QString((QString *)v187, "  Vx%1 ");
              QString::arg(v186, v187, this, 16, 16, 48);
              v159 = QDebug::operator<<(&v185, v186);
              QDebug::operator<<(v159, "Gateway refused password change proposal. Wrong current password.");
              QString::~QString(v186);
              QString::~QString(v187);
              QDebug::~QDebug((QDebug *)&v185);
              LODWORD(v188) = 29;
              QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
              break;
            default:
LABEL_225:
              v188 = 2;
              v189 = 0;
              i = nullptr;
              v191 = "default";
              QMessageLogger::debug((QMessageLogger *)&v185);
              v132 = v185;
              if ( *(int *)(v185 + 40) > 1 )
                *(_DWORD *)(v185 + 72) |= 1u;
              *(_BYTE *)(v132 + 32) = 0;
              QString::QString((QString *)v187, "  Vx%1 ");
              QString::arg(v186, v187, this, 16, 16, 48);
              v133 = QDebug::operator<<(&v185, v186);
              QDebug::operator<<(v133, "Gateway refused password change proposal. Unknown error.");
              QString::~QString(v186);
              QString::~QString(v187);
              QDebug::~QDebug((QDebug *)&v185);
              LODWORD(v188) = 28;
              QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
              break;
          }
          break;
        case 0:
          v26 = *(_DWORD *)(*((_QWORD *)this + 15) + 4LL);
          v191 = "default";
          v188 = 2;
          v189 = 0;
          i = nullptr;
          if ( v26 )
          {
            QMessageLogger::critical((QMessageLogger *)&v185);
            v134 = v185;
            if ( *(int *)(v185 + 40) > 1 )
              *(_DWORD *)(v185 + 72) |= 1u;
            *(_BYTE *)(v134 + 32) = 0;
            QString::QString((QString *)v187, "  Vx%1 ");
            QString::arg(v186, v187, this, 16, 16, 48);
            v135 = QDebug::operator<<(&v185, v186);
            QDebug::operator<<(v135, "Gateway refused provided user credentials.");
          }
          else
          {
            QMessageLogger::debug((QMessageLogger *)&v185);
            v27 = v185;
            if ( *(int *)(v185 + 40) > 1 )
              *(_DWORD *)(v185 + 72) |= 1u;
            *(_BYTE *)(v27 + 32) = 0;
            QString::QString((QString *)v187, "  Vx%1 ");
            QString::arg(v186, v187, this, 16, 16, 48);
            v28 = QDebug::operator<<(&v185, v186);
            QDebug::operator<<(v28, "Gateway requested authentication.");
          }
LABEL_39:
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          _InterlockedExchange((volatile __int32 *)this + 6, 3);
          vpnSession::stateUpdated(this);
          vpnSession::credentialsRequested(this);
          return;
      }
LABEL_101:
      QObject::property((QObject *)&v188, (const char *)a2);
      v170 = QVariant::toInt((QVariant *)&v188, nullptr);
      QVariant::~QVariant((QVariant *)&v188);
      switch ( v170 )
      {
        case 0:
          v188 = 2;
          v189 = 0;
          i = nullptr;
          v191 = "default";
          QMessageLogger::critical((QMessageLogger *)&v185);
          v75 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v75 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v76 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v76, "Unable to login to remote gate. VPN session closed.");
          goto LABEL_113;
        case 1:
          v188 = 2;
          v189 = 0;
          i = nullptr;
          v191 = "default";
          QMessageLogger::critical((QMessageLogger *)&v185);
          v73 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v73 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v74 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v74, "Unable to perform extra authentication on remote gate. VPN session closed.");
          goto LABEL_113;
        case 2:
          v188 = 2;
          v189 = 0;
          i = nullptr;
          v191 = "default";
          QMessageLogger::critical((QMessageLogger *)&v185);
          v71 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v71 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v72 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v72, "Unable to correctly logout from remote gate. VPN session closed.");
          goto LABEL_113;
        case 3:
          v68 = QNetworkReply::error(a2);
          if ( v68 == 5 )
          {
            QObject::dynamicPropertyNames((QObject *)v187);
            QByteArray::QByteArray((QByteArray *)&v188, "WatchdogTimeout", -1);
            v164 = QList<QByteArray>::contains_impl(v187, &v188);
            QByteArray::~QByteArray(&v188);
            QList<QByteArray>::~QList(v187);
            if ( !v164 )
              goto LABEL_107;
            v188 = 2;
            v189 = 0;
            i = nullptr;
            v191 = "default";
            QMessageLogger::debug((QMessageLogger *)&v185);
            v108 = v185;
            if ( *(int *)(v185 + 40) > 1 )
              *(_DWORD *)(v185 + 72) |= 1u;
          }
          else
          {
            if ( v68 <= 5 )
            {
              if ( v68 > 2 )
              {
                if ( v68 != 4 )
                  goto LABEL_107;
              }
              else if ( !v68 )
              {
                goto LABEL_107;
              }
            }
            else if ( v68 != 99 )
            {
              if ( v68 <= 0x63 )
              {
                if ( v68 != 7 )
                  goto LABEL_107;
              }
              else if ( v68 - 101 > 3 )
              {
LABEL_107:
                v188 = 2;
                v189 = 0;
                i = nullptr;
                v191 = "default";
                QMessageLogger::critical((QMessageLogger *)&v185);
                v69 = v185;
                if ( *(int *)(v185 + 40) > 1 )
                  *(_DWORD *)(v185 + 72) |= 1u;
                *(_BYTE *)(v69 + 32) = 0;
                QString::QString((QString *)v187, "  Vx%1 ");
                QString::arg(v186, v187, this, 16, 16, 48);
                v70 = QDebug::operator<<(&v185, v186);
                QDebug::operator<<(
                  v70,
                  "Unable to refresh config from remote gate. Followup refreshing has no meaning.");
                QString::~QString(v186);
                QString::~QString(v187);
                QDebug::~QDebug((QDebug *)&v185);
                vpnSession::stop(
                  this,
                  (int)"Unable to refresh config from remote gate. Followup refreshing has no meaning.");
                goto LABEL_43;
              }
            }
            v188 = 2;
            v189 = 0;
            i = nullptr;
            v191 = "default";
            QMessageLogger::critical((QMessageLogger *)&v185);
            v108 = v185;
            if ( *(int *)(v185 + 40) > 1 )
              *(_DWORD *)(v185 + 72) |= 1u;
          }
          *(_BYTE *)(v108 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v109 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v109, "Unable to refresh config from remote gate.");
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          vpnSession::scheduleRefresh(this);
          goto LABEL_43;
        case 4:
          v188 = 2;
          v189 = 0;
          i = nullptr;
          v191 = "default";
          QMessageLogger::critical((QMessageLogger *)&v185);
          v77 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v77 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v78 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v78, "Unable to change password on remote gate. VPN session closed.");
LABEL_113:
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          _InterlockedExchange((volatile __int32 *)this + 6, 0);
          vpnSession::stateUpdated(this);
          vpnSession::stopped(this);
          goto LABEL_43;
        default:
          v188 = 2;
          v189 = 0;
          i = nullptr;
          v191 = "default";
          QMessageLogger::debug((QMessageLogger *)&v183);
          v110 = v183;
          if ( *((int *)v183 + 10) > 1 )
            *((_DWORD *)v183 + 18) |= 1u;
          *((_BYTE *)v110 + 32) = 0;
          QString::QString((QString *)&v185, "  Vx%1 ");
          QString::arg(&v184, &v185, this, 16, 16, 48);
          v111 = QDebug::operator<<(&v183, &v184);
          v112 = QDebug::operator<<(v111, "VPN session ");
          QObject::property((QObject *)v187, (const char *)a2);
          QVariant::toString((QVariant *)v186);
          v113 = QDebug::operator<<(v112, v186);
          QDebug::operator<<(v113, " finished because of invalid transaction type. VPN session closed unusually.");
          QString::~QString(v186);
          QVariant::~QVariant((QVariant *)v187);
          QString::~QString(&v184);
          QString::~QString(&v185);
          QDebug::~QDebug((QDebug *)&v183);
          vpnSession::stop(this, (int)" finished because of invalid transaction type. VPN session closed unusually.");
          goto LABEL_43;
      }
    }
    goto LABEL_192;
  }
  if ( (unsigned int)v24 > 0x64 )
  {
    v188 = 2;
    v191 = "default";
    v189 = 0;
    i = nullptr;
    switch ( (int)v24 )
    {
      case 'f':
        QMessageLogger::critical((QMessageLogger *)&v185);
        v83 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v83 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v84 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v84, "Connection with proxy closed prematurely.");
        QString::~QString(v186);
        QString::~QString(v187);
        QDebug::~QDebug((QDebug *)&v185);
        LODWORD(v188) = 16;
        QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
        break;
      case 'g':
        QMessageLogger::critical((QMessageLogger *)&v185);
        v66 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v66 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v67 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v67, "Proxy hostname can't be resolved.");
        QString::~QString(v186);
        QString::~QString(v187);
        QDebug::~QDebug((QDebug *)&v185);
        LODWORD(v188) = 17;
        QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
        break;
      case 'h':
        QMessageLogger::critical((QMessageLogger *)&v185);
        v81 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v81 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v82 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v82, "Connection to proxy timed out.");
        QString::~QString(v186);
        QString::~QString(v187);
        QDebug::~QDebug((QDebug *)&v185);
        LODWORD(v188) = 18;
        QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
        break;
      case 'i':
        QMessageLogger::critical((QMessageLogger *)&v185);
        v79 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v79 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v80 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v80, "Proxy requested additional authentication.");
        QString::~QString(v186);
        QString::~QString(v187);
        QDebug::~QDebug((QDebug *)&v185);
        LODWORD(v188) = 19;
        QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
        break;
      default:
        v188 = 2;
        v189 = 0;
        i = nullptr;
        v191 = "default";
        QMessageLogger::critical((QMessageLogger *)&v185);
        v119 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v119 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v120 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v120, "Connection with proxy refused.");
        QString::~QString(v186);
        QString::~QString(v187);
        QDebug::~QDebug((QDebug *)&v185);
        LODWORD(v188) = 15;
        QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
        break;
    }
    goto LABEL_101;
  }
  if ( (unsigned int)(v24 - 1) > 5 )
  {
LABEL_192:
    QNetworkReply::attribute((QVariant *)&v188);
    v173 = QVariant::toUInt((QVariant *)&v188, nullptr);
    QVariant::~QVariant((QVariant *)&v188);
    if ( v173 != 400 )
    {
      v188 = 2;
      v189 = 0;
      i = nullptr;
      v191 = "default";
      QMessageLogger::critical((QMessageLogger *)&v185);
      v117 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v117 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v118 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(v118, "Operation with gateway failed with error.");
      QString::~QString(v186);
      QString::~QString(v187);
      QDebug::~QDebug((QDebug *)&v185);
      LODWORD(v188) = 21;
      QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
      goto LABEL_101;
    }
    QObject::property((QObject *)&v188, (const char *)a2);
    v175 = QVariant::toInt((QVariant *)&v188, nullptr);
    QVariant::~QVariant((QVariant *)&v188);
    if ( v175 )
    {
      v188 = 2;
      v189 = 0;
      i = nullptr;
      v191 = "default";
      QMessageLogger::critical((QMessageLogger *)&v185);
      v154 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v154 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v155 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(v155, "Operation with gateway failed with certificate request in phase other than login.");
      QString::~QString(v186);
      QString::~QString(v187);
      QDebug::~QDebug((QDebug *)&v185);
      LODWORD(v188) = 20;
      QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
      goto LABEL_101;
    }
    v35 = *((_QWORD *)this + 23) == 0;
    v188 = 2;
    v189 = 0;
    i = nullptr;
    v191 = "default";
    if ( v35 )
    {
      QMessageLogger::debug((QMessageLogger *)&v185);
      v152 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v152 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v153 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(v153, "Gateway requested certificate authentication.");
    }
    else
    {
      QMessageLogger::critical((QMessageLogger *)&v185);
      v130 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v130 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v131 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(v131, "Gateway refused to authenticate on provided user certificate.");
    }
    QString::~QString(v186);
    QString::~QString(v187);
    QDebug::~QDebug((QDebug *)&v185);
    _InterlockedExchange((volatile __int32 *)this + 6, 4);
    vpnSession::stateUpdated(this);
    vpnSession::certificateRequested(this);
    return;
  }
  switch ( v24 )
  {
    case 1LL:
      v188 = 2;
      v189 = 0;
      i = nullptr;
      v191 = "default";
      QMessageLogger::critical((QMessageLogger *)&v185);
      v85 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v85 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v86 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(v86, "Connection with gateway refused.");
      QString::~QString(v186);
      QString::~QString(v187);
      QDebug::~QDebug((QDebug *)&v185);
      LODWORD(v188) = 5;
      QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
      goto LABEL_101;
    case 2LL:
      v188 = 2;
      v189 = 0;
      i = nullptr;
      v191 = "default";
      QMessageLogger::critical((QMessageLogger *)&v185);
      v87 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v87 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v88 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(v88, "Connection with gateway closed prematurely.");
      QString::~QString(v186);
      QString::~QString(v187);
      QDebug::~QDebug((QDebug *)&v185);
      LODWORD(v188) = 6;
      QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
      goto LABEL_101;
    case 3LL:
      v188 = 2;
      v189 = 0;
      i = nullptr;
      v191 = "default";
      QMessageLogger::critical((QMessageLogger *)&v185);
      v96 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v96 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v97 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(v97, "Gateway hostname can't be resolved.");
      QString::~QString(v186);
      QString::~QString(v187);
      QDebug::~QDebug((QDebug *)&v185);
      LODWORD(v188) = 7;
      QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
      goto LABEL_101;
    case 4LL:
      v188 = 2;
      v189 = 0;
      i = nullptr;
      v191 = "default";
      QMessageLogger::critical((QMessageLogger *)&v185);
      v89 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v89 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v90 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(v90, "Connection to gateway timed out.");
      goto LABEL_141;
    case 5LL:
      QObject::dynamicPropertyNames((QObject *)v187);
      QByteArray::QByteArray((QByteArray *)&v188, "WatchdogTimeout", -1);
      v171 = QList<QByteArray>::contains_impl(v187, &v188);
      QByteArray::~QByteArray(&v188);
      QList<QByteArray>::~QList(v187);
      v188 = 2;
      v189 = 0;
      i = nullptr;
      v191 = "default";
      if ( v171 )
      {
        QMessageLogger::critical((QMessageLogger *)&v185);
        v91 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v91 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v92 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v92, "Gateway operation canceled by timeout.");
LABEL_141:
        QString::~QString(v186);
        QString::~QString(v187);
        QDebug::~QDebug((QDebug *)&v185);
        LODWORD(v188) = 8;
        QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
      }
      else
      {
        QMessageLogger::critical((QMessageLogger *)&v185);
        v124 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v124 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v125 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v125, "Gateway operation canceled.");
        QString::~QString(v186);
        QString::~QString(v187);
        QDebug::~QDebug((QDebug *)&v185);
      }
      goto LABEL_101;
    case 6LL:
      QObject::property((QObject *)&v188, (const char *)a2);
      v172 = v189 & 0x3FFFFFFF;
      QVariant::~QVariant((QVariant *)&v188);
      if ( !v172 )
      {
        QObject::property((QObject *)&v188, (const char *)a2);
        v174 = v189 & 0x3FFFFFFF;
        QVariant::~QVariant((QVariant *)&v188);
        v188 = 2;
        v189 = 0;
        i = nullptr;
        v191 = "default";
        if ( v174 )
        {
          QMessageLogger::critical((QMessageLogger *)&v185);
          v126 = v185;
          if ( *(int *)(v185 + 40) > 1 )
            *(_DWORD *)(v185 + 72) |= 1u;
          *(_BYTE *)(v126 + 32) = 0;
          QString::QString((QString *)v187, "  Vx%1 ");
          QString::arg(v186, v187, this, 16, 16, 48);
          v127 = QDebug::operator<<(&v185, v186);
          QDebug::operator<<(v127, "SSL handshake with gateway failed as peer untrusted.");
          QString::~QString(v186);
          QString::~QString(v187);
          QDebug::~QDebug((QDebug *)&v185);
          LODWORD(v188) = 10;
          QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
          goto LABEL_101;
        }
        QMessageLogger::critical((QMessageLogger *)&v185);
        v128 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v128 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v129 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v129, "SSL handshake with gateway failed.");
        goto LABEL_151;
      }
      v93 = *((_DWORD *)this + 6);
      v191 = "default";
      v188 = 2;
      v189 = 0;
      i = nullptr;
      if ( v93 != 2 )
      {
        QMessageLogger::critical((QMessageLogger *)&v185);
        v94 = v185;
        if ( *(int *)(v185 + 40) > 1 )
          *(_DWORD *)(v185 + 72) |= 1u;
        *(_BYTE *)(v94 + 32) = 0;
        QString::QString((QString *)v187, "  Vx%1 ");
        QString::arg(v186, v187, this, 16, 16, 48);
        v95 = QDebug::operator<<(&v185, v186);
        QDebug::operator<<(v95, "SSL handshake with gateway failed as result of CRL error on stage other than Login.");
LABEL_151:
        QString::~QString(v186);
        QString::~QString(v187);
        QDebug::~QDebug((QDebug *)&v185);
        LODWORD(v188) = 9;
        QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v188);
        goto LABEL_101;
      }
      QMessageLogger::critical((QMessageLogger *)&v185);
      v150 = v185;
      if ( *(int *)(v185 + 40) > 1 )
        *(_DWORD *)(v185 + 72) |= 1u;
      *(_BYTE *)(v150 + 32) = 0;
      QString::QString((QString *)v187, "  Vx%1 ");
      QString::arg(v186, v187, this, 16, 16, 48);
      v151 = QDebug::operator<<(&v185, v186);
      QDebug::operator<<(
        v151,
        "SSL handshake with gateway failed as result of CRL error during Login stage. Decision needed.");
      QString::~QString(v186);
      QString::~QString(v187);
      QDebug::~QDebug((QDebug *)&v185);
      _InterlockedExchange((volatile __int32 *)this + 6, 5);
      vpnSession::stateUpdated(this);
      vpnSession::crlDecisionRequested(this);
      break;
    default:
      goto LABEL_192;
  }
}
