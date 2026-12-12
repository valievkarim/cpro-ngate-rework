// EA 0x501a40 _ZN10vpnSession12printRequestEP13QNetworkReply10QByteArray
void __fastcall vpnSession::printRequest(__int64 a1, QNetworkReply *a2, __int64 a3)
{
  int v3; // ebx
  volatile signed __int32 **v4; // rdi
  int v5; // ebx
  bool v6; // bl
  _DWORD *v7; // rax
  __int64 v8; // rax
  __int64 v9; // rbp
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  __int64 v13; // rbp
  __int64 v14; // rdi
  const char *v15; // rsi
  const QByteArray *v16; // rbx
  __int64 v17; // r15
  int v18; // edx
  unsigned int v19; // ebp
  int v20; // edx
  _BYTE *v21; // rax
  int v22; // ebp
  volatile signed __int32 *v23; // rdx
  __int64 v24; // rdi
  signed __int32 v25; // et0
  int v26; // eax
  int v27; // edx
  volatile signed __int32 *v28; // rax
  _QWORD *v29; // rbp
  _QWORD *v30; // rbp
  __int64 *v31; // rbx
  __int64 *v32; // rbx
  QByteArray *v33; // rbp
  QtPrivate::RefCount *v34; // rax
  volatile signed __int32 **v35; // rbx
  __int64 v36; // r14
  signed __int32 v37; // et0
  __int64 v38; // rdi
  volatile signed __int32 *v39; // rdi
  signed __int32 v40; // et0
  volatile signed __int32 *v41; // rdx
  volatile signed __int32 *v42; // rdx
  _DWORD *v43; // rax
  __int64 *v44; // rbx
  char *v45; // rbp
  void *v46; // r15
  int *v47; // rax
  __int64 v48; // rdx
  __int64 v49; // rcx
  char *v50; // rdi
  __int64 v51; // rsi
  __int64 v52; // rcx
  __int64 v53; // rcx
  char *v54; // rsi
  char *v55; // rdi
  char v56; // bp
  QByteArray *v57; // r14
  __int64 v58; // rdx
  volatile signed __int32 *v59; // rax
  __int64 v60; // rax
  __int64 v61; // rax
  QtPrivate::RefCount *v62; // rax
  volatile signed __int32 **v63; // rbx
  signed __int32 v64; // et0
  __int64 v65; // rdi
  char v66; // al
  volatile signed __int32 *v67; // rdi
  char v68; // bp
  signed __int32 v69; // et0
  volatile signed __int32 *v70; // rdx
  volatile signed __int32 *v71; // rdx
  volatile signed __int32 *v72; // rdx
  volatile signed __int32 *v73; // rdx
  __int64 v74; // rdi
  signed __int32 v75; // et0
  volatile signed __int32 *v76; // rdx
  __int64 v77; // rdi
  signed __int32 v78; // et0
  volatile signed __int32 *v79; // rdi
  signed __int32 v80; // et0
  volatile signed __int32 *v81; // rdi
  signed __int32 v82; // et0
  volatile signed __int32 *v83; // rdi
  signed __int32 v84; // et0
  QtPrivate::RefCount *v85; // r8
  const void *v86; // rsi
  __int64 v87; // rax
  char *v88; // rdi
  signed __int64 v89; // rdx
  _DWORD *v90; // r14
  __int64 v91; // rax
  char *v92; // rdi
  signed __int64 v93; // rdx
  QByteArray *i; // [rsp+10h] [rbp-138h]
  volatile signed __int32 **v95; // [rsp+10h] [rbp-138h]
  unsigned __int8 v97; // [rsp+18h] [rbp-130h]
  char v98; // [rsp+2Ch] [rbp-11Ch]
  char *srca; // [rsp+58h] [rbp-F0h]
  QtPrivate::RefCount *srcb; // [rsp+58h] [rbp-F0h]
  QtPrivate::RefCount *src; // [rsp+58h] [rbp-F0h]
  __int64 v103; // [rsp+70h] [rbp-D8h]
  __int64 v104; // [rsp+80h] [rbp-C8h] BYREF
  _BYTE v105[8]; // [rsp+88h] [rbp-C0h] BYREF
  void *v106; // [rsp+90h] [rbp-B8h] BYREF
  int v107[2]; // [rsp+98h] [rbp-B0h] BYREF
  void *ptr; // [rsp+A0h] [rbp-A8h] BYREF
  _DWORD *v109; // [rsp+A8h] [rbp-A0h] BYREF
  _DWORD *v110; // [rsp+B0h] [rbp-98h] BYREF
  __int64 v111; // [rsp+B8h] [rbp-90h] BYREF
  QtPrivate::RefCount *v112; // [rsp+C0h] [rbp-88h] BYREF
  volatile signed __int32 *v113; // [rsp+C8h] [rbp-80h] BYREF
  volatile signed __int32 *v114; // [rsp+D0h] [rbp-78h] BYREF
  volatile signed __int32 *v115; // [rsp+D8h] [rbp-70h] BYREF
  __int64 v116; // [rsp+E0h] [rbp-68h] BYREF
  __int64 v117; // [rsp+E8h] [rbp-60h] BYREF
  __int64 v118; // [rsp+F0h] [rbp-58h] BYREF
  char *v119; // [rsp+F8h] [rbp-50h] BYREF
  _BYTE v120[8]; // [rsp+100h] [rbp-48h] BYREF
  _BYTE v121[8]; // [rsp+108h] [rbp-40h] BYREF
  _BYTE v122[56]; // [rsp+110h] [rbp-38h] BYREF

  v106 = &QArrayData::shared_null;
  QNetworkReply::request((QNetworkReply *)v105);
  if ( QNetworkReply::manager(a2) )
  {
    QNetworkAccessManager::proxy((QNetworkAccessManager *)&v116);
    v3 = QNetworkProxy::type((QNetworkProxy *)&v116);
    QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v116);
    if ( !v3 )
    {
      QNetworkProxy::applicationProxy((QNetworkProxy *)&v116);
      QNetworkProxy::hostName((QNetworkProxy *)&v114);
      v4 = &v114;
      v5 = *((_DWORD *)v114 + 1);
      goto LABEL_5;
    }
    if ( v3 != 2 )
    {
      QNetworkAccessManager::proxy((QNetworkAccessManager *)&v116);
      QNetworkProxy::hostName((QNetworkProxy *)&v115);
      v4 = &v115;
      v5 = *((_DWORD *)v115 + 1);
LABEL_5:
      QString::~QString(v4);
      QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v116);
      v6 = v5 != 0;
      goto LABEL_7;
    }
  }
  v6 = 0;
LABEL_7:
  switch ( QNetworkReply::operation(a2) )
  {
    case 1LL:
      QString::operator=(&v106, "HEAD");
      break;
    case 2LL:
      QString::operator=(&v106, "GET");
      break;
    case 3LL:
      QString::operator=(&v106, "PUT");
      break;
    case 4LL:
      QString::operator=(&v106, "POST");
      break;
    case 5LL:
      QString::operator=(&v106, "DELETE");
      break;
    case 6LL:
      QString::operator=(&v106, "custom method");
      break;
    default:
      QString::operator=(&v106, "default");
      break;
  }
  QNetworkRequest::rawHeaderList((QNetworkRequest *)&v104);
  v116 = 2;
  v119 = "default";
  v117 = 0;
  v118 = 0;
  QMessageLogger::debug((QMessageLogger *)&v110);
  v7 = v110;
  if ( (int)v110[10] > 1 )
    v110[18] |= 1u;
  *((_BYTE *)v7 + 32) = 0;
  QString::QString((QString *)&v112, "  Vx%1 ");
  QString::arg(&v111, &v112, a1, 16, 16, 48);
  v8 = QDebug::operator<<(&v110, &v111);
  v9 = QDebug::operator<<(v8, "Created ");
  if ( v6 )
    QString::QString((QString *)&v113, "proxied ");
  else
    v113 = (volatile signed __int32 *)&QArrayData::shared_null;
  v10 = QDebug::operator<<(v9, &v113);
  v11 = QDebug::operator<<(v10, "http request '");
  v12 = QDebug::operator<<(v11, &v106);
  v13 = QDebug::operator<<(v12, " ");
  QNetworkRequest::url((QNetworkRequest *)&v115);
  QUrl::toString((QString *)&v114);
  v14 = QDebug::operator<<(v13, &v114);
  v15 = "' with headers:";
  if ( *(_DWORD *)(v104 + 8) == *(_DWORD *)(v104 + 12) )
    v15 = "' without any headers";
  QDebug::operator<<(v14, v15);
  QString::~QString(&v114);
  QUrl::~QUrl((QUrl *)&v115);
  QString::~QString(&v113);
  QString::~QString(&v111);
  QString::~QString(&v112);
  QDebug::~QDebug((QDebug *)&v110);
  v16 = (const QByteArray *)(v104 + 16 + 8LL * *(int *)(v104 + 8));
  v17 = v104 + 16 + 8LL * *(int *)(v104 + 12);
  while ( (const QByteArray *)v17 != v16 )
  {
    QNetworkRequest::rawHeader((QNetworkRequest *)v107, (const QByteArray *)v105);
    v19 = qstrcmp(v16, "Cookie");
    if ( !v19 )
    {
      v116 = QString::fromAscii_helper((QString *)"nginxauth=([^;]*)", (const char *)0x11, v18);
      QRegularExpression::QRegularExpression(&v109, &v116, 0);
      QString::~QString(&v116);
      v20 = *(_DWORD *)(*(_QWORD *)v107 + 4LL);
      if ( v20 )
      {
        v21 = (_BYTE *)(*(_QWORD *)(*(_QWORD *)v107 + 16LL) + *(_QWORD *)v107);
        while ( *v21 )
        {
          ++v19;
          ++v21;
          if ( v20 == v19 )
          {
            v19 = *(_DWORD *)(*(_QWORD *)v107 + 4LL);
            break;
          }
        }
      }
      v116 = QString::fromAscii_helper(
               (QString *)(*(_QWORD *)(*(_QWORD *)v107 + 16LL) + *(_QWORD *)v107),
               (const char *)v19,
               v20);
      QRegularExpression::match(&ptr, &v109, &v116, 0, 0, 0);
      QString::~QString(&v116);
      if ( (unsigned __int8)QRegularExpressionMatch::hasMatch((QRegularExpressionMatch *)&ptr) )
      {
        v22 = QRegularExpressionMatch::capturedLength((QRegularExpressionMatch *)&ptr, 1);
        QByteArray::QByteArray((QByteArray *)&v111, v22, 42);
        QRegularExpressionMatch::captured((QRegularExpressionMatch *)&v115, (int)&ptr);
        QString::toLatin1_helper_inplace((QString *)&v114, (QString *)&v115);
        vpnSession::computeSessionId(&v113, &v114);
        QByteArray::QByteArray((QByteArray *)&v116, " hidden cookie from session with id: ", -1);
        v112 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)&v116, (const QByteArray *)&v113);
        QtPrivate::RefCount::ref(v112);
        QByteArray::~QByteArray(&v116);
        v116 = (__int64)v112;
        if ( (unsigned int)(*(_DWORD *)v112 + 1) > 1 )
          _InterlockedAdd((volatile signed __int32 *)v112, 1u);
        v23 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v116, " ");
        v110 = v23;
        if ( (unsigned int)(*v23 + 1) > 1 )
          _InterlockedAdd(v23, 1u);
        v24 = v116;
        if ( !*(_DWORD *)v116
          || *(_DWORD *)v116 != -1 && (v25 = _InterlockedSub((volatile signed __int32 *)v116, 1u), v24 = v116, !v25) )
        {
          QArrayData::deallocate(v24, 1, 8);
        }
        QByteArray::~QByteArray(&v112);
        QByteArray::~QByteArray(&v113);
        QByteArray::~QByteArray(&v114);
        QString::~QString(&v115);
        QByteArray::replace((QByteArray *)&v111, 3, v110[1], (const QByteArray *)&v110);
        v26 = QRegularExpressionMatch::capturedStart((QRegularExpressionMatch *)&ptr, 1);
        QByteArray::replace((QByteArray *)v107, v26, v22, (const QByteArray *)&v111);
        QByteArray::~QByteArray(&v110);
        QByteArray::~QByteArray(&v111);
      }
      QRegularExpressionMatch::~QRegularExpressionMatch((QRegularExpressionMatch *)&ptr);
      QRegularExpression::~QRegularExpression(&v109);
    }
    v116 = 2;
    v117 = 0;
    v118 = 0;
    v119 = "default";
    QMessageLogger::debug((QMessageLogger *)&v113);
    v28 = v113;
    if ( *((int *)v113 + 10) > 1 )
      *((_DWORD *)v113 + 18) |= 1u;
    *((_BYTE *)v28 + 32) = 0;
    v115 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v27);
    QString::arg(&v114, &v115, a1, 16, 16, 48);
    QDebug::putString(
      (QDebug *)&v113,
      (const QChar *)((char *)v114 + *((_QWORD *)v114 + 2)),
      *((unsigned int *)v114 + 1));
    if ( *((_BYTE *)v113 + 32) )
      QTextStream::operator<<(v113, 32);
    v29 = (_QWORD *)QDebug::operator<<(&v113, "    ");
    QDebug::putByteArray(v29, *(_QWORD *)(*(_QWORD *)v16 + 16LL) + *(_QWORD *)v16, *(int *)(*(_QWORD *)v16 + 4LL), 0);
    if ( *(_BYTE *)(*v29 + 32LL) )
      QTextStream::operator<<(*v29, 32);
    v30 = (_QWORD *)QDebug::operator<<(v29, ": ");
    QDebug::putByteArray(v30, *(_QWORD *)(*(_QWORD *)v107 + 16LL) + *(_QWORD *)v107, *(int *)(*(_QWORD *)v107 + 4LL), 0);
    if ( *(_BYTE *)(*v30 + 32LL) )
      QTextStream::operator<<(*v30, 32);
    v16 = (const QByteArray *)((char *)v16 + 8);
    QString::~QString(&v114);
    QString::~QString(&v115);
    QDebug::~QDebug((QDebug *)&v113);
    QByteArray::~QByteArray(v107);
  }
  if ( *(_DWORD *)(*(_QWORD *)a3 + 4LL) )
  {
    QByteArray::QByteArray((QByteArray *)&v116, "password", -1);
    QByteArray::QByteArray((QByteArray *)&v117, "oldpassword", -1);
    QByteArray::QByteArray((QByteArray *)&v118, "newpassword", -1);
    QByteArray::QByteArray((QByteArray *)&v119, "newpasswordconfirmation", -1);
    QByteArray::QByteArray((QByteArray *)v120, "otppin", -1);
    QByteArray::QByteArray((QByteArray *)v121, "otp", -1);
    v112 = (QtPrivate::RefCount *)QListData::shared_null;
    QList<QByteArray>::reserve(&v112, 6);
    v31 = &v116;
    do
    {
      QList<QByteArray>::append(&v112);
      ++v31;
    }
    while ( v31 != (__int64 *)v122 );
    v32 = (__int64 *)v122;
    do
      QByteArray::~QByteArray(--v32);
    while ( v32 != &v116 );
    QByteArray::split((QByteArray *)&v111, a3);
    QList<QByteArray>::detach(&v111);
    v33 = (QByteArray *)(v111 + 8LL * *(int *)(v111 + 8) + 16);
    QList<QByteArray>::detach(&v111);
    for ( i = (QByteArray *)(v111 + 8LL * *(int *)(v111 + 12) + 16); i != v33; v33 = (QByteArray *)((char *)v33 + 8) )
    {
      if ( *(_DWORD *)v112 > 1u )
        QList<QByteArray>::detach_helper(&v112, *((unsigned int *)v112 + 1));
      v34 = v112;
      v35 = (volatile signed __int32 **)((char *)v112 + 8 * *((int *)v112 + 2) + 16);
      if ( *(_DWORD *)v112 > 1u )
      {
        QList<QByteArray>::detach_helper(&v112, *((unsigned int *)v112 + 1));
        v34 = v112;
      }
      v36 = (__int64)v34 + 8 * *((int *)v34 + 3) + 16;
      while ( (volatile signed __int32 **)v36 != v35 )
      {
        while ( 1 )
        {
          v41 = *v35;
          v116 = (__int64)v41;
          if ( (unsigned int)(*v41 + 1) > 1 )
            _InterlockedAdd(v41, 1u);
          v42 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v116, "=");
          v115 = v42;
          if ( (unsigned int)(*v42 + 1) > 1 )
            _InterlockedAdd(v42, 1u);
          v38 = v116;
          if ( !*(_DWORD *)v116
            || *(_DWORD *)v116 != -1 && (v37 = _InterlockedSub((volatile signed __int32 *)v116, 1u), v38 = v116, !v37) )
          {
            QArrayData::deallocate(v38, 1, 8);
          }
          QByteArray::startsWith(v33, (const QByteArray *)&v115);
          v39 = v115;
          if ( !*v115 )
            break;
          if ( *v115 != -1 )
          {
            v40 = _InterlockedSub(v115, 1u);
            v39 = v115;
            if ( !v40 )
              break;
          }
          if ( (volatile signed __int32 **)v36 == ++v35 )
            goto LABEL_71;
        }
        ++v35;
        QArrayData::deallocate(v39, 1, 8);
      }
LABEL_71:
      ;
    }
    qmemcpy(&v116, "XYZ", 3);
    v110 = &QArrayData::shared_null;
    v43 = QListData::shared_null;
    v109 = QListData::shared_null;
    ptr = QListData::shared_null;
    if ( QListData::shared_null[1] <= 2 )
    {
      if ( QListData::shared_null[0] <= 1u )
      {
        QListData::realloc((QListData *)&ptr, 3);
      }
      else
      {
        v90 = (_DWORD *)QListData::detach((QListData *)&ptr, 3);
        v91 = 8LL * *((int *)ptr + 2);
        v92 = (char *)ptr + v91 + 16;
        if ( &QListData::shared_null[2 * unk_B19668 + 4] != (_DWORD *)v92 )
        {
          v93 = 8LL * *((int *)ptr + 3) - v91;
          if ( v93 > 0 )
            memcpy(v92, &QListData::shared_null[2 * unk_B19668 + 4], v93);
        }
        if ( !*v90 || *v90 != -1 && !_InterlockedSub(v90, 1u) )
          QListData::dispose(v90);
      }
      v43 = ptr;
    }
    v44 = &v116;
    while ( 1 )
    {
      if ( *v43 > 1u )
      {
        v107[0] = 0x7FFFFFFF;
        v45 = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
        v46 = (void *)QListData::detach_grow((QListData *)&ptr, v107, 1);
        v47 = (int *)ptr;
        v48 = v107[0];
        v49 = *((int *)ptr + 2);
        v50 = (char *)ptr + 16;
        v51 = 8 * v49;
        v52 = v107[0] + v49;
        if ( v45 != (char *)ptr + v51 + 16 && 8 * v52 - v51 > 0 )
        {
          memcpy((char *)ptr + v51 + 16, v45, 8 * v52 - v51);
          v47 = (int *)ptr;
          v48 = v107[0];
          v50 = (char *)ptr + 16;
          v52 = v107[0] + (__int64)*((int *)ptr + 2);
        }
        v53 = 8 * v52 + 8;
        v54 = &v45[8 * v48];
        v55 = &v50[v53];
        if ( v54 != v55 && 8LL * v47[3] - v53 > 0 )
          memcpy(v55, v54, 8LL * v47[3] - v53);
        if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v46) )
          QListData::dispose(v46);
        *((_BYTE *)ptr + 8 * v107[0] + 8 * (__int64)*((int *)ptr + 2) + 16) = *(_BYTE *)v44;
      }
      else
      {
        v56 = *(_BYTE *)v44;
        *(_BYTE *)QListData::append((QListData *)&ptr) = v56;
      }
      v44 = (__int64 *)((char *)v44 + 1);
      if ( v44 == (__int64 *)((char *)&v116 + 3) )
        break;
      v43 = ptr;
    }
    QList<QByteArray>::detach(&v111);
    v57 = (QByteArray *)(v111 + 8LL * *(int *)(v111 + 8) + 16);
    QList<QByteArray>::detach(&v111);
    v97 = 0;
    v103 = v111 + 8LL * *(int *)(v111 + 12) + 16;
    if ( v57 != (QByteArray *)v103 )
    {
      while ( 1 )
      {
        if ( *(_DWORD *)v112 > 1u )
          QList<QByteArray>::detach_helper(&v112, *((unsigned int *)v112 + 1));
        v62 = v112;
        v63 = (volatile signed __int32 **)((char *)v112 + 8 * *((int *)v112 + 2) + 16);
        if ( *(_DWORD *)v112 > 1u )
        {
          QList<QByteArray>::detach_helper(&v112, *((unsigned int *)v112 + 1));
          v62 = v112;
        }
        v95 = (volatile signed __int32 **)((char *)v62 + 8 * *((int *)v62 + 3) + 16);
        if ( v63 != v95 )
          break;
LABEL_153:
        QList<QByteArray>::append(&v109);
LABEL_89:
        v57 = (QByteArray *)((char *)v57 + 8);
        if ( (QByteArray *)v103 == v57 )
          goto LABEL_90;
      }
      v98 = 0;
      while ( 1 )
      {
        v70 = *v63;
        v116 = (__int64)v70;
        if ( (unsigned int)(*v70 + 1) > 1 )
          _InterlockedAdd(v70, 1u);
        v71 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v116, "=");
        v115 = v71;
        if ( (unsigned int)(*v71 + 1) > 1 )
          _InterlockedAdd(v71, 1u);
        v65 = v116;
        if ( !*(_DWORD *)v116
          || *(_DWORD *)v116 != -1 && (v64 = _InterlockedSub((volatile signed __int32 *)v116, 1u), v65 = v116, !v64) )
        {
          QArrayData::deallocate(v65, 1, 8);
        }
        v66 = QByteArray::startsWith(v57, (const QByteArray *)&v115);
        v67 = v115;
        v68 = v66;
        if ( *v115 && (*v115 == -1 || (v69 = _InterlockedSub(v115, 1u), v67 = v115, v69)) )
        {
          if ( v66 )
            goto LABEL_118;
        }
        else
        {
          QArrayData::deallocate(v67, 1, 8);
          if ( v68 )
          {
LABEL_118:
            if ( *(_DWORD *)ptr > 1u )
            {
              srca = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
              v85 = (QtPrivate::RefCount *)QListData::detach((QListData *)&ptr, *((_DWORD *)ptr + 1));
              v86 = srca;
              v87 = 8LL * *((int *)ptr + 2);
              v88 = (char *)ptr + v87 + 16;
              if ( srca != v88 )
              {
                v89 = 8LL * *((int *)ptr + 3) - v87;
                if ( v89 > 0 )
                {
                  srcb = v85;
                  memcpy(v88, v86, v89);
                  v85 = srcb;
                }
              }
              src = v85;
              if ( !(unsigned __int8)QtPrivate::RefCount::deref(v85) )
                QListData::dispose(src);
            }
            QByteArray::QByteArray(
              (QByteArray *)&v114,
              6,
              *((_BYTE *)ptr + 8 * v97 + 8 * (__int64)*((int *)ptr + 2) + 16));
            v72 = *v63;
            v116 = (__int64)v72;
            if ( (unsigned int)(*v72 + 1) > 1 )
              _InterlockedAdd(v72, 1u);
            v73 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v116, 61);
            v115 = v73;
            if ( (unsigned int)(*v73 + 1) > 1 )
              _InterlockedAdd(v73, 1u);
            v74 = v116;
            if ( !*(_DWORD *)v116
              || *(_DWORD *)v116 != -1 && (v75 = _InterlockedSub((volatile signed __int32 *)v116, 1u), v74 = v116, !v75) )
            {
              QArrayData::deallocate(v74, 1, 8);
            }
            v116 = (__int64)v115;
            if ( (unsigned int)(*v115 + 1) > 1 )
              _InterlockedAdd(v115, 1u);
            v76 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v116, (const QByteArray *)&v114);
            v113 = v76;
            if ( (unsigned int)(*v76 + 1) > 1 )
              _InterlockedAdd(v76, 1u);
            v77 = v116;
            if ( !*(_DWORD *)v116
              || *(_DWORD *)v116 != -1 && (v78 = _InterlockedSub((volatile signed __int32 *)v116, 1u), v77 = v116, !v78) )
            {
              QArrayData::deallocate(v77, 1, 8);
            }
            QList<QByteArray>::append(&v109);
            v79 = v113;
            if ( !*v113 || *v113 != -1 && (v80 = _InterlockedSub(v113, 1u), v79 = v113, !v80) )
              QArrayData::deallocate(v79, 1, 8);
            v81 = v115;
            if ( !*v115 || *v115 != -1 && (v82 = _InterlockedSub(v115, 1u), v81 = v115, !v82) )
              QArrayData::deallocate(v81, 1, 8);
            v83 = v114;
            if ( !*v114 || *v114 != -1 && (v84 = _InterlockedSub(v114, 1u), v83 = v114, !v84) )
              QArrayData::deallocate(v83, 1, 8);
            v98 = v68;
            v97 = (v97 + 1) % (*((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2));
          }
        }
        if ( v95 == ++v63 )
        {
          if ( v98 )
            goto LABEL_89;
          goto LABEL_153;
        }
      }
    }
LABEL_90:
    LOBYTE(v113) = 38;
    QtPrivate::QByteArrayList_join((QByteArray *)&v116);
    v58 = v116;
    v116 = (__int64)v110;
    v110 = (_DWORD *)v58;
    QByteArray::~QByteArray(&v116);
    v116 = 2;
    v117 = 0;
    v118 = 0;
    v119 = "default";
    QMessageLogger::debug((QMessageLogger *)&v113);
    v59 = v113;
    if ( *((int *)v113 + 10) > 1 )
      *((_DWORD *)v113 + 18) |= 1u;
    *((_BYTE *)v59 + 32) = 0;
    QString::QString((QString *)&v115, "  Vx%1 ");
    QString::arg(&v114, &v115, a1, 16, 16, 48);
    v60 = QDebug::operator<<(&v113, &v114);
    v61 = QDebug::operator<<(v60, ", with additional request data:\n");
    QDebug::operator<<(v61, &v110);
    QString::~QString(&v114);
    QString::~QString(&v115);
    QDebug::~QDebug((QDebug *)&v113);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)ptr) )
      QListData::dispose(ptr);
    QList<QByteArray>::~QList(&v109);
    QByteArray::~QByteArray(&v110);
    QList<QByteArray>::~QList(&v111);
    QList<QByteArray>::~QList(&v112);
  }
  QList<QByteArray>::~QList(&v104);
  QNetworkRequest::~QNetworkRequest((QNetworkRequest *)v105);
  QString::~QString(&v106);
}
