// EA 0x5037c0 _ZN10vpnSession26onHttpTransactionSslErrorsEP13QNetworkReply5QListI9QSslErrorE
__int64 __fastcall vpnSession::onHttpTransactionSslErrors(vpnSession *a1, QObject *a2, __int64 a3)
{
  QSslError *v3; // r12
  __int64 v4; // rax
  __int64 v5; // rax
  char v6; // bl
  char v7; // bl
  int v8; // edx
  __int64 v9; // rax
  __int64 v10; // r14
  void *v11; // rdi
  signed __int32 v12; // et0
  __int64 v13; // rdi
  volatile signed __int32 *v14; // rdi
  signed __int32 v15; // et0
  __int64 v16; // rdi
  volatile signed __int32 *v17; // rdi
  signed __int32 v18; // et0
  volatile signed __int32 *v19; // rdi
  signed __int32 v20; // et0
  volatile signed __int32 *v21; // rdi
  signed __int32 v22; // et0
  volatile signed __int32 *v23; // rdi
  signed __int32 v24; // et0
  char v25; // bl
  certificateStoragesThread *v26; // rdi
  int v27; // eax
  char isNull; // r13
  char v29; // bl
  int v30; // edx
  volatile signed __int32 *v31; // rax
  QDebug *v32; // r15
  int v33; // edx
  int v34; // ecx
  int v35; // r8d
  int v36; // r9d
  int v37; // edx
  __int64 v38; // rax
  __int64 v39; // rbp
  void *v40; // rdi
  signed __int32 v41; // et0
  __int64 v42; // rdi
  __int64 v43; // rbp
  volatile signed __int32 *v44; // rdi
  signed __int32 v45; // et0
  __int64 v46; // rdi
  volatile signed __int32 *v47; // rdi
  signed __int32 v48; // et0
  volatile signed __int32 *v49; // rdi
  signed __int32 v50; // et0
  volatile signed __int32 *v51; // rdi
  signed __int32 v52; // et0
  volatile signed __int32 *v53; // rdi
  signed __int32 v54; // et0
  int v55; // edx
  int v56; // ecx
  int v57; // r8d
  int v58; // r9d
  int v59; // edx
  volatile signed __int32 *v60; // rax
  __int64 v61; // rax
  __int64 v62; // r15
  __int64 v63; // rax
  char v64; // bl
  void *v66; // [rsp+0h] [rbp-F8h]
  QObject *v67; // [rsp+8h] [rbp-F0h]
  vpnSession *v68; // [rsp+10h] [rbp-E8h]
  int v69[2]; // [rsp+18h] [rbp-E0h]
  int *v70; // [rsp+20h] [rbp-D8h]
  int *v71; // [rsp+28h] [rbp-D0h]
  QListData *v72; // [rsp+30h] [rbp-C8h]
  __int64 *v73; // [rsp+38h] [rbp-C0h]
  _DWORD *v74; // [rsp+40h] [rbp-B8h] BYREF
  int v75[2]; // [rsp+48h] [rbp-B0h] BYREF
  volatile signed __int32 *v76; // [rsp+50h] [rbp-A8h] BYREF
  int v77[2]; // [rsp+58h] [rbp-A0h] BYREF
  int v78[2]; // [rsp+60h] [rbp-98h] BYREF
  volatile signed __int32 *v79; // [rsp+68h] [rbp-90h] BYREF
  int v80[2]; // [rsp+70h] [rbp-88h] BYREF
  __int64 v81; // [rsp+80h] [rbp-78h] BYREF
  QSslError *v82; // [rsp+88h] [rbp-70h]
  __int64 v83; // [rsp+90h] [rbp-68h]
  int v84; // [rsp+98h] [rbp-60h]
  __int64 v85; // [rsp+A0h] [rbp-58h] BYREF
  __int64 v86; // [rsp+A8h] [rbp-50h]
  __int64 v87; // [rsp+B0h] [rbp-48h]
  char *v88; // [rsp+B8h] [rbp-40h]

  v68 = a1;
  v74 = QListData::shared_null;
  v67 = a2;
  v73 = &v81;
  QList<QSslError>::QList(&v81, a3);
  v3 = (QSslError *)(v81 + 16 + 8LL * *(int *)(v81 + 8));
  v82 = v3;
  v4 = *(int *)(v81 + 12);
  v72 = (QListData *)&v74;
  v84 = 1;
  v5 = v81 + 16 + 8 * v4;
  v83 = v5;
  while ( (QSslError *)v5 != v3 )
  {
    v26 = v3;
    v27 = QSslError::error(v3);
    if ( v27 == 12 )
    {
      if ( `anonymous namespace'::Q_QGS_theStoragesInstance::guard >= -1
        && !(_BYTE)`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder )
      {
        v26 = (certificateStoragesThread *)&`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder;
        if ( _cxa_guard_acquire(&`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder) )
        {
          certificateStoragesThread::certificateStoragesThread(
            (certificateStoragesThread *)&`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder,
            nullptr);
          `anonymous namespace'::Q_QGS_theStoragesInstance::guard = -1;
          _cxa_guard_release(&`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder);
          v26 = (certificateStoragesThread *)`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::Holder::~Holder;
          __cxa_atexit(
            `anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::Holder::~Holder,
            &`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder,
            &_dso_handle);
        }
      }
      if ( (unsigned __int8)certificateStoragesThread::isCSPBasedStorage(v26) )
      {
        QSslError::certificate((QSslError *)&v85);
        isNull = QSslCertificate::isNull((QSslCertificate *)&v85);
        QSslCertificate::~QSslCertificate((QSslCertificate *)&v85);
        if ( !isNull )
        {
          if ( !*((_QWORD *)v68 + 42)
            || (QNetworkReply::sslConfiguration((QNetworkReply *)&v85),
                QSslConfiguration::peerCertificate((QSslConfiguration *)v80),
                *(_QWORD *)v69 = *((_QWORD *)v68 + 42),
                v29 = QSslCertificate::operator==(*(_QWORD *)v69 + 16LL, v80),
                QSslCertificate::~QSslCertificate((QSslCertificate *)v80),
                QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v85),
                !v29) )
          {
            QNetworkReply::sslConfiguration((QNetworkReply *)&v85);
            QSslConfiguration::peerCertificateChain((QSslConfiguration *)v80);
            vpnSession::setPeerCertChain(
              (int)v68,
              (int)v80,
              v55,
              v56,
              v57,
              v58,
              v66,
              v67,
              v68,
              v69[0],
              (int)v70,
              (int)v71,
              (int)v72,
              (int)v73,
              (int)v74,
              v75[0],
              (int)v76,
              v77[0],
              v78[0],
              (int)v79,
              *(void **)v80);
            QList<QSslCertificate>::~QList(v80, v80);
            QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v85);
          }
          v85 = 2;
          v88 = "default";
          v86 = 0;
          v87 = 0;
          QMessageLogger::warning((QMessageLogger *)&v76);
          v31 = v76;
          if ( *((int *)v76 + 10) > 1 )
            *((_DWORD *)v76 + 18) |= 1u;
          *((_BYTE *)v31 + 32) = 0;
          *(_QWORD *)v78 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v30);
          v70 = v77;
          v71 = v78;
          QString::arg(v77, v78, v68, 16, 16, 48);
          QDebug::putString(
            (QDebug *)&v76,
            (const QChar *)(*(_QWORD *)(*(_QWORD *)v77 + 16LL) + *(_QWORD *)v77),
            *(unsigned int *)(*(_QWORD *)v77 + 4LL));
          if ( *((_BYTE *)v76 + 32) )
            QTextStream::operator<<(v76, 32);
          v32 = (QDebug *)QDebug::operator<<(&v76, "VPN session ");
          QObject::property((QObject *)v80, (const char *)v67);
          QVariant::toString((QVariant *)&v79);
          QDebug::putString(v32, (const QChar *)((char *)v79 + *((_QWORD *)v79 + 2)), *((unsigned int *)v79 + 1));
          if ( *(_BYTE *)(*(_QWORD *)v32 + 32LL) )
            QTextStream::operator<<(*(_QWORD *)v32, 32);
          QDebug::operator<<(v32, " unable to check revocation status for peer certificate");
          QString::~QString(&v79);
          QVariant::~QVariant((QVariant *)v80);
          QString::~QString(v77);
          QString::~QString(v78);
          QDebug::~QDebug((QDebug *)&v76);
          if ( *((_BYTE *)v68 + 200)
            || (QSslError::certificate((QSslError *)&v85),
                QSslCertificate::digest((QCryptographicHash *)v80),
                v64 = QList<QByteArray>::contains_impl((char *)v68 + 208, v80),
                QByteArray::~QByteArray(v80),
                QSslCertificate::~QSslCertificate((QSslCertificate *)&v85),
                v64) )
          {
            QList<QSslError>::append(v72);
            *((_BYTE *)v68 + 56) = 1;
            vpnSession::stateUpdated(v68);
            goto LABEL_34;
          }
          QVariant::QVariant((QVariant *)&v85, 1);
          QObject::setProperty(v67, "PeerCertificateCrlError", (const QVariant *)&v85);
          goto LABEL_96;
        }
        v85 = 2;
        v88 = "default";
        v86 = 0;
        v87 = 0;
        QMessageLogger::warning((QMessageLogger *)&v76);
        v60 = v76;
        if ( *((int *)v76 + 10) > 1 )
          *((_DWORD *)v76 + 18) |= 1u;
        *((_BYTE *)v60 + 32) = 0;
        *(_QWORD *)v78 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v59);
        v71 = v78;
        QString::arg(v77, v78, v68, 16, 16, 48);
        v70 = v77;
        v61 = QDebug::operator<<(&v76, v77);
        v62 = QDebug::operator<<(v61, "VPN session ");
        QObject::property((QObject *)v80, (const char *)v67);
        QVariant::toString((QVariant *)&v79);
        v63 = QDebug::operator<<(v62, &v79);
        QDebug::operator<<(v63, " unable to check revocation status");
        QString::~QString(&v79);
        QVariant::~QVariant((QVariant *)v80);
        QString::~QString(v77);
        QString::~QString(v78);
        QDebug::~QDebug((QDebug *)&v76);
      }
    }
    else if ( v27 <= 12 )
    {
      if ( (unsigned int)(v27 - 1) > 0xA )
        goto LABEL_34;
    }
    else if ( v27 > 22 && v27 != 24 )
    {
      goto LABEL_34;
    }
    QSslError::certificate((QSslError *)&v85);
    v6 = QSslCertificate::isNull((QSslCertificate *)&v85);
    QSslCertificate::~QSslCertificate((QSslCertificate *)&v85);
    if ( v6 )
    {
      v85 = 2;
      v88 = "default";
      v86 = 0;
      v87 = 0;
      QMessageLogger::critical((QMessageLogger *)v75);
      v38 = *(_QWORD *)v75;
      if ( *(int *)(*(_QWORD *)v75 + 40LL) > 1 )
        *(_DWORD *)(*(_QWORD *)v75 + 72LL) |= 1u;
      *(_BYTE *)(v38 + 32) = 0;
      *(_QWORD *)v77 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v37);
      v70 = v77;
      QString::arg(&v76, v77, v68, 16, 16, 48);
      QDebug::putString((QDebug *)v75, (const QChar *)((char *)v76 + *((_QWORD *)v76 + 2)), *((unsigned int *)v76 + 1));
      v39 = *(_QWORD *)v75;
      if ( *(_BYTE *)(*(_QWORD *)v75 + 32LL) )
      {
        QTextStream::operator<<(*(_QWORD *)v75, 32);
        v39 = *(_QWORD *)v75;
      }
      QString::fromUtf8_helper((QString *)v80, "VPN session ", 12);
      QTextStream::operator<<(v39, v80);
      v40 = *(void **)v80;
      if ( **(_DWORD **)v80
        && (**(_DWORD **)v80 == -1
         || (v41 = _InterlockedSub(*(volatile signed __int32 **)v80, 1u), v40 = *(void **)v80, v41)) )
      {
        v42 = *(_QWORD *)v75;
        if ( !*(_BYTE *)(*(_QWORD *)v75 + 32LL) )
          goto LABEL_66;
LABEL_106:
        QTextStream::operator<<(v42, 32);
      }
      else
      {
        QArrayData::deallocate(v40, 2, 8);
        v42 = *(_QWORD *)v75;
        if ( *(_BYTE *)(*(_QWORD *)v75 + 32LL) )
          goto LABEL_106;
      }
LABEL_66:
      QObject::property((QObject *)v80, (const char *)v67);
      v71 = v78;
      QVariant::toString((QVariant *)v78);
      QDebug::putString(
        (QDebug *)v75,
        (const QChar *)(*(_QWORD *)(*(_QWORD *)v78 + 16LL) + *(_QWORD *)v78),
        *(unsigned int *)(*(_QWORD *)v78 + 4LL));
      v43 = *(_QWORD *)v75;
      if ( *(_BYTE *)(*(_QWORD *)v75 + 32LL) )
      {
        QTextStream::operator<<(*(_QWORD *)v75, 32);
        v43 = *(_QWORD *)v75;
      }
      QString::fromUtf8_helper((QString *)&v79, " SSL handshake error: ", 22);
      QTextStream::operator<<(v43, &v79);
      v44 = v79;
      if ( *v79 && (*v79 == -1 || (v45 = _InterlockedSub(v79, 1u), v44 = v79, v45)) )
      {
        v46 = *(_QWORD *)v75;
        if ( !*(_BYTE *)(*(_QWORD *)v75 + 32LL) )
        {
LABEL_72:
          QSslError::errorString((QSslError *)&v79);
          QDebug::putString(
            (QDebug *)v75,
            (const QChar *)((char *)v79 + *((_QWORD *)v79 + 2)),
            *((unsigned int *)v79 + 1));
          if ( *(_BYTE *)(*(_QWORD *)v75 + 32LL) )
            QTextStream::operator<<(*(_QWORD *)v75, 32);
          v47 = v79;
          if ( !*v79 || *v79 != -1 && (v48 = _InterlockedSub(v79, 1u), v47 = v79, !v48) )
            QArrayData::deallocate(v47, 2, 8);
          v49 = *(volatile signed __int32 **)v78;
          if ( !**(_DWORD **)v78
            || **(_DWORD **)v78 != -1
            && (v50 = _InterlockedSub(*(volatile signed __int32 **)v78, 1u), v49 = *(volatile signed __int32 **)v78,
                                                                             !v50) )
          {
            QArrayData::deallocate(v49, 2, 8);
          }
          QVariant::~QVariant((QVariant *)v80);
          v51 = v76;
          if ( !*v76 || *v76 != -1 && (v52 = _InterlockedSub(v76, 1u), v51 = v76, !v52) )
            QArrayData::deallocate(v51, 2, 8);
          v53 = *(volatile signed __int32 **)v77;
          if ( !**(_DWORD **)v77
            || **(_DWORD **)v77 != -1
            && (v54 = _InterlockedSub(*(volatile signed __int32 **)v77, 1u), v53 = *(volatile signed __int32 **)v77,
                                                                             !v54) )
          {
            QArrayData::deallocate(v53, 2, 8);
          }
          QDebug::~QDebug((QDebug *)v75);
          goto LABEL_34;
        }
      }
      else
      {
        QArrayData::deallocate(v44, 2, 8);
        v46 = *(_QWORD *)v75;
        if ( !*(_BYTE *)(*(_QWORD *)v75 + 32LL) )
          goto LABEL_72;
      }
      QTextStream::operator<<(v46, 32);
      goto LABEL_72;
    }
    if ( !*((_QWORD *)v68 + 42)
      || (QNetworkReply::sslConfiguration((QNetworkReply *)&v85),
          QSslConfiguration::peerCertificate((QSslConfiguration *)v80),
          *(_QWORD *)v69 = *((_QWORD *)v68 + 42),
          v7 = QSslCertificate::operator==(*(_QWORD *)v69 + 16LL, v80),
          QSslCertificate::~QSslCertificate((QSslCertificate *)v80),
          QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v85),
          !v7) )
    {
      QNetworkReply::sslConfiguration((QNetworkReply *)&v85);
      QSslConfiguration::peerCertificateChain((QSslConfiguration *)v80);
      vpnSession::setPeerCertChain(
        (int)v68,
        (int)v80,
        v33,
        v34,
        v35,
        v36,
        v66,
        v67,
        v68,
        v69[0],
        (int)v70,
        (int)v71,
        (int)v72,
        (int)v73,
        (int)v74,
        v75[0],
        (int)v76,
        v77[0],
        v78[0],
        (int)v79,
        *(void **)v80);
      QList<QSslCertificate>::~QList(v80, v80);
      QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v85);
    }
    v85 = 2;
    v88 = "default";
    v86 = 0;
    v87 = 0;
    QMessageLogger::critical((QMessageLogger *)v75);
    v9 = *(_QWORD *)v75;
    if ( *(int *)(*(_QWORD *)v75 + 40LL) > 1 )
      *(_DWORD *)(*(_QWORD *)v75 + 72LL) |= 1u;
    *(_BYTE *)(v9 + 32) = 0;
    *(_QWORD *)v77 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v8);
    v70 = v77;
    QString::arg(&v76, v77, v68, 16, 16, 48);
    QDebug::putString((QDebug *)v75, (const QChar *)((char *)v76 + *((_QWORD *)v76 + 2)), *((unsigned int *)v76 + 1));
    v10 = *(_QWORD *)v75;
    if ( *(_BYTE *)(*(_QWORD *)v75 + 32LL) )
    {
      QTextStream::operator<<(*(_QWORD *)v75, 32);
      v10 = *(_QWORD *)v75;
    }
    QString::fromUtf8_helper((QString *)v80, "VPN session ", 12);
    QTextStream::operator<<(v10, v80);
    v11 = *(void **)v80;
    if ( **(_DWORD **)v80
      && (**(_DWORD **)v80 == -1
       || (v12 = _InterlockedSub(*(volatile signed __int32 **)v80, 1u), v11 = *(void **)v80, v12)) )
    {
      v13 = *(_QWORD *)v75;
      if ( !*(_BYTE *)(*(_QWORD *)v75 + 32LL) )
        goto LABEL_13;
    }
    else
    {
      QArrayData::deallocate(v11, 2, 8);
      v13 = *(_QWORD *)v75;
      if ( !*(_BYTE *)(*(_QWORD *)v75 + 32LL) )
        goto LABEL_13;
    }
    QTextStream::operator<<(v13, 32);
LABEL_13:
    QObject::property((QObject *)v80, (const char *)v67);
    v71 = v78;
    QVariant::toString((QVariant *)v78);
    QDebug::putString(
      (QDebug *)v75,
      (const QChar *)(*(_QWORD *)(*(_QWORD *)v78 + 16LL) + *(_QWORD *)v78),
      *(unsigned int *)(*(_QWORD *)v78 + 4LL));
    *(_QWORD *)v69 = *(_QWORD *)v75;
    if ( *(_BYTE *)(*(_QWORD *)v75 + 32LL) )
    {
      QTextStream::operator<<(*(_QWORD *)v75, 32);
      *(_QWORD *)v69 = *(_QWORD *)v75;
    }
    QString::fromUtf8_helper((QString *)&v79, " SSL handshake error: ", 22);
    QTextStream::operator<<(*(_QWORD *)v69, &v79);
    v14 = v79;
    if ( *v79 && (*v79 == -1 || (v15 = _InterlockedSub(v79, 1u), v14 = v79, v15)) )
    {
      v16 = *(_QWORD *)v75;
      if ( !*(_BYTE *)(*(_QWORD *)v75 + 32LL) )
        goto LABEL_19;
    }
    else
    {
      QArrayData::deallocate(v14, 2, 8);
      v16 = *(_QWORD *)v75;
      if ( !*(_BYTE *)(*(_QWORD *)v75 + 32LL) )
        goto LABEL_19;
    }
    QTextStream::operator<<(v16, 32);
LABEL_19:
    QSslError::errorString((QSslError *)&v79);
    QDebug::putString((QDebug *)v75, (const QChar *)((char *)v79 + *((_QWORD *)v79 + 2)), *((unsigned int *)v79 + 1));
    if ( *(_BYTE *)(*(_QWORD *)v75 + 32LL) )
      QTextStream::operator<<(*(_QWORD *)v75, 32);
    v17 = v79;
    if ( !*v79 || *v79 != -1 && (v18 = _InterlockedSub(v79, 1u), v17 = v79, !v18) )
      QArrayData::deallocate(v17, 2, 8);
    v19 = *(volatile signed __int32 **)v78;
    if ( !**(_DWORD **)v78
      || **(_DWORD **)v78 != -1
      && (v20 = _InterlockedSub(*(volatile signed __int32 **)v78, 1u), v19 = *(volatile signed __int32 **)v78, !v20) )
    {
      QArrayData::deallocate(v19, 2, 8);
    }
    QVariant::~QVariant((QVariant *)v80);
    v21 = v76;
    if ( !*v76 || *v76 != -1 && (v22 = _InterlockedSub(v76, 1u), v21 = v76, !v22) )
      QArrayData::deallocate(v21, 2, 8);
    v23 = *(volatile signed __int32 **)v77;
    if ( !**(_DWORD **)v77
      || **(_DWORD **)v77 != -1
      && (v24 = _InterlockedSub(*(volatile signed __int32 **)v77, 1u), v23 = *(volatile signed __int32 **)v77, !v24) )
    {
      QArrayData::deallocate(v23, 2, 8);
    }
    QDebug::~QDebug((QDebug *)v75);
    QNetworkReply::sslConfiguration((QNetworkReply *)v80);
    QSslConfiguration::peerCertificate((QSslConfiguration *)&v79);
    QSslError::certificate((QSslError *)&v85);
    v25 = QSslCertificate::operator==(&v85, &v79);
    QSslCertificate::~QSslCertificate((QSslCertificate *)&v85);
    QSslCertificate::~QSslCertificate((QSslCertificate *)&v79);
    QSslConfiguration::~QSslConfiguration((QSslConfiguration *)v80);
    if ( v25 )
    {
      QVariant::QVariant((QVariant *)&v85, 1);
      QObject::setProperty(v67, "PeerCertificateCantBeVerified", (const QVariant *)&v85);
LABEL_96:
      QVariant::~QVariant((QVariant *)&v85);
    }
LABEL_34:
    v5 = v83;
    v84 = 1;
    v3 = (QSslError *)((char *)v82 + 8);
    v82 = (QSslError *)((char *)v82 + 8);
  }
  QList<QSslError>::~QList(v73);
  if ( v74[3] != v74[2] )
    QNetworkReply::ignoreSslErrors(v67, v72);
  return QList<QSslError>::~QList(v72);
}
