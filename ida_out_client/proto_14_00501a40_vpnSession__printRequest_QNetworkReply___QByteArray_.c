// EA 0x501a40 vpnSession::printRequest(QNetworkReply *,QByteArray)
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
  bool v44; // cc
  __int64 *v45; // rbx
  char *v46; // rbp
  void *v47; // r15
  int *v48; // rax
  __int64 v49; // rdx
  __int64 v50; // rcx
  char *v51; // rdi
  __int64 v52; // rsi
  __int64 v53; // rcx
  __int64 v54; // rcx
  char *v55; // rsi
  char *v56; // rdi
  char v57; // bp
  QByteArray *v58; // r14
  __int64 v59; // rdx
  volatile signed __int32 *v60; // rax
  __int64 v61; // rax
  __int64 v62; // rax
  QtPrivate::RefCount *v63; // rax
  volatile signed __int32 **v64; // rbx
  signed __int32 v65; // et0
  __int64 v66; // rdi
  char v67; // al
  volatile signed __int32 *v68; // rdi
  char v69; // bp
  signed __int32 v70; // et0
  volatile signed __int32 *v71; // rdx
  volatile signed __int32 *v72; // rdx
  volatile signed __int32 *v73; // rdx
  volatile signed __int32 *v74; // rdx
  __int64 v75; // rdi
  signed __int32 v76; // et0
  volatile signed __int32 *v77; // rdx
  __int64 v78; // rdi
  signed __int32 v79; // et0
  volatile signed __int32 *v80; // rdi
  signed __int32 v81; // et0
  volatile signed __int32 *v82; // rdi
  signed __int32 v83; // et0
  volatile signed __int32 *v84; // rdi
  signed __int32 v85; // et0
  QtPrivate::RefCount *v86; // r8
  const void *v87; // rsi
  __int64 v88; // rax
  char *v89; // rdi
  signed __int64 v90; // rdx
  _DWORD *v91; // r14
  __int64 v92; // rax
  char *v93; // rdi
  signed __int64 v94; // rdx
  QByteArray *i; // [rsp+10h] [rbp-138h]
  volatile signed __int32 **v96; // [rsp+10h] [rbp-138h]
  unsigned __int8 v98; // [rsp+18h] [rbp-130h]
  char v99; // [rsp+2Ch] [rbp-11Ch]
  char *srca; // [rsp+58h] [rbp-F0h]
  QtPrivate::RefCount *srcb; // [rsp+58h] [rbp-F0h]
  QtPrivate::RefCount *src; // [rsp+58h] [rbp-F0h]
  __int64 v104; // [rsp+70h] [rbp-D8h]
  __int64 v105; // [rsp+80h] [rbp-C8h] BYREF
  _BYTE v106[8]; // [rsp+88h] [rbp-C0h] BYREF
  _DWORD *v107; // [rsp+90h] [rbp-B8h] BYREF
  int v108[2]; // [rsp+98h] [rbp-B0h] BYREF
  void *ptr; // [rsp+A0h] [rbp-A8h] BYREF
  _DWORD *v110; // [rsp+A8h] [rbp-A0h] BYREF
  _DWORD *v111; // [rsp+B0h] [rbp-98h] BYREF
  __int64 v112; // [rsp+B8h] [rbp-90h] BYREF
  QtPrivate::RefCount *v113; // [rsp+C0h] [rbp-88h] BYREF
  volatile signed __int32 *v114; // [rsp+C8h] [rbp-80h] BYREF
  volatile signed __int32 *v115; // [rsp+D0h] [rbp-78h] BYREF
  volatile signed __int32 *v116; // [rsp+D8h] [rbp-70h] BYREF
  __int64 v117; // [rsp+E0h] [rbp-68h] BYREF
  __int64 v118; // [rsp+E8h] [rbp-60h] BYREF
  __int64 v119; // [rsp+F0h] [rbp-58h] BYREF
  char *v120; // [rsp+F8h] [rbp-50h] BYREF
  _BYTE v121[8]; // [rsp+100h] [rbp-48h] BYREF
  _BYTE v122[8]; // [rsp+108h] [rbp-40h] BYREF
  _BYTE v123[56]; // [rsp+110h] [rbp-38h] BYREF

  v107 = QArrayData::shared_null;
  QNetworkReply::request((QNetworkReply *)v106);
  if ( QNetworkReply::manager(a2) )
  {
    QNetworkAccessManager::proxy((QNetworkAccessManager *)&v117);
    v3 = QNetworkProxy::type((QNetworkProxy *)&v117);
    QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v117);
    if ( !v3 )
    {
      QNetworkProxy::applicationProxy((QNetworkProxy *)&v117);
      QNetworkProxy::hostName((QNetworkProxy *)&v115);
      v4 = &v115;
      v5 = *((_DWORD *)v115 + 1);
      goto LABEL_5;
    }
    if ( v3 != 2 )
    {
      QNetworkAccessManager::proxy((QNetworkAccessManager *)&v117);
      QNetworkProxy::hostName((QNetworkProxy *)&v116);
      v4 = &v116;
      v5 = *((_DWORD *)v116 + 1);
LABEL_5:
      QString::~QString(v4);
      QNetworkProxy::~QNetworkProxy((QNetworkProxy *)&v117);
      v6 = v5 != 0;
      goto LABEL_7;
    }
  }
  v6 = 0;
LABEL_7:
  switch ( QNetworkReply::operation(a2) )
  {
    case 1LL:
      QString::operator=(&v107, "HEAD");
      break;
    case 2LL:
      QString::operator=(&v107, "GET");
      break;
    case 3LL:
      QString::operator=(&v107, "PUT");
      break;
    case 4LL:
      QString::operator=(&v107, "POST");
      break;
    case 5LL:
      QString::operator=(&v107, "DELETE");
      break;
    case 6LL:
      QString::operator=(&v107, "custom method");
      break;
    default:
      QString::operator=(&v107, "default");
      break;
  }
  QNetworkRequest::rawHeaderList((QNetworkRequest *)&v105);
  v117 = 2;
  v120 = "default";
  v118 = 0;
  v119 = 0;
  QMessageLogger::debug((QMessageLogger *)&v111);
  v7 = v111;
  if ( (int)v111[10] > 1 )
    v111[18] |= 1u;
  *((_BYTE *)v7 + 32) = 0;
  QString::QString((QString *)&v113, "  Vx%1 ");
  QString::arg(&v112, &v113, a1, 16, 16, 48);
  v8 = QDebug::operator<<(&v111, &v112);
  v9 = QDebug::operator<<(v8, "Created ");
  if ( v6 )
    QString::QString((QString *)&v114, "proxied ");
  else
    v114 = QArrayData::shared_null;
  v10 = QDebug::operator<<(v9, &v114);
  v11 = QDebug::operator<<(v10, "http request '");
  v12 = QDebug::operator<<(v11, &v107);
  v13 = QDebug::operator<<(v12, " ");
  QNetworkRequest::url((QNetworkRequest *)&v116);
  QUrl::toString((QString *)&v115);
  v14 = QDebug::operator<<(v13, &v115);
  v15 = "' with headers:";
  if ( *(_DWORD *)(v105 + 8) == *(_DWORD *)(v105 + 12) )
    v15 = "' without any headers";
  QDebug::operator<<(v14, v15);
  QString::~QString(&v115);
  QUrl::~QUrl((QUrl *)&v116);
  QString::~QString(&v114);
  QString::~QString(&v112);
  QString::~QString(&v113);
  QDebug::~QDebug((QDebug *)&v111);
  v16 = (const QByteArray *)(v105 + 16 + 8LL * *(int *)(v105 + 8));
  v17 = v105 + 16 + 8LL * *(int *)(v105 + 12);
  while ( (const QByteArray *)v17 != v16 )
  {
    QNetworkRequest::rawHeader((QNetworkRequest *)v108, (const QByteArray *)v106);
    v19 = qstrcmp(v16, "Cookie");
    if ( !v19 )
    {
      v117 = QString::fromAscii_helper((QString *)"nginxauth=([^;]*)", (const char *)0x11, v18);
      QRegularExpression::QRegularExpression(&v110, &v117, 0);
      QString::~QString(&v117);
      v20 = *(_DWORD *)(*(_QWORD *)v108 + 4LL);
      if ( v20 )
      {
        v21 = (_BYTE *)(*(_QWORD *)(*(_QWORD *)v108 + 16LL) + *(_QWORD *)v108);
        while ( *v21 )
        {
          ++v19;
          ++v21;
          if ( v20 == v19 )
          {
            v19 = *(_DWORD *)(*(_QWORD *)v108 + 4LL);
            break;
          }
        }
      }
      v117 = QString::fromAscii_helper(
               (QString *)(*(_QWORD *)(*(_QWORD *)v108 + 16LL) + *(_QWORD *)v108),
               (const char *)v19,
               v20);
      QRegularExpression::match(&ptr, &v110, &v117, 0, 0, 0);
      QString::~QString(&v117);
      if ( (unsigned __int8)QRegularExpressionMatch::hasMatch((QRegularExpressionMatch *)&ptr) )
      {
        v22 = QRegularExpressionMatch::capturedLength((QRegularExpressionMatch *)&ptr, 1);
        QByteArray::QByteArray((QByteArray *)&v112, v22, 42);
        QRegularExpressionMatch::captured((QRegularExpressionMatch *)&v116, (int)&ptr);
        QString::toLatin1_helper_inplace((QString *)&v115, (QString *)&v116);
        vpnSession::computeSessionId((QByteArray *)&v114, (const QByteArray *)&v115);
        QByteArray::QByteArray((QByteArray *)&v117, " hidden cookie from session with id: ", -1);
        v113 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)&v117, (const QByteArray *)&v114);
        QtPrivate::RefCount::ref(v113);
        QByteArray::~QByteArray(&v117);
        v117 = (__int64)v113;
        if ( (unsigned int)(*(_DWORD *)v113 + 1) > 1 )
          _InterlockedAdd((volatile signed __int32 *)v113, 1u);
        v23 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v117, " ");
        v111 = v23;
        if ( (unsigned int)(*v23 + 1) > 1 )
          _InterlockedAdd(v23, 1u);
        v24 = v117;
        if ( !*(_DWORD *)v117
          || *(_DWORD *)v117 != -1 && (v25 = _InterlockedSub((volatile signed __int32 *)v117, 1u), v24 = v117, !v25) )
        {
          QArrayData::deallocate(v24, 1, 8);
        }
        QByteArray::~QByteArray(&v113);
        QByteArray::~QByteArray(&v114);
        QByteArray::~QByteArray(&v115);
        QString::~QString(&v116);
        QByteArray::replace((QByteArray *)&v112, 3, v111[1], (const QByteArray *)&v111);
        v26 = QRegularExpressionMatch::capturedStart((QRegularExpressionMatch *)&ptr, 1);
        QByteArray::replace((QByteArray *)v108, v26, v22, (const QByteArray *)&v112);
        QByteArray::~QByteArray(&v111);
        QByteArray::~QByteArray(&v112);
      }
      QRegularExpressionMatch::~QRegularExpressionMatch((QRegularExpressionMatch *)&ptr);
      QRegularExpression::~QRegularExpression(&v110);
    }
    v117 = 2;
    v118 = 0;
    v119 = 0;
    v120 = "default";
    QMessageLogger::debug((QMessageLogger *)&v114);
    v28 = v114;
    if ( *((int *)v114 + 10) > 1 )
      *((_DWORD *)v114 + 18) |= 1u;
    *((_BYTE *)v28 + 32) = 0;
    v116 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v27);
    QString::arg(&v115, &v116, a1, 16, 16, 48);
    QDebug::putString(
      (QDebug *)&v114,
      (const QChar *)((char *)v115 + *((_QWORD *)v115 + 2)),
      *((unsigned int *)v115 + 1));
    if ( *((_BYTE *)v114 + 32) )
      QTextStream::operator<<(v114, 32);
    v29 = (_QWORD *)QDebug::operator<<(&v114, "    ");
    QDebug::putByteArray(v29, *(_QWORD *)(*(_QWORD *)v16 + 16LL) + *(_QWORD *)v16, *(int *)(*(_QWORD *)v16 + 4LL), 0);
    if ( *(_BYTE *)(*v29 + 32LL) )
      QTextStream::operator<<(*v29, 32);
    v30 = (_QWORD *)QDebug::operator<<(v29, ": ");
    QDebug::putByteArray(v30, *(_QWORD *)(*(_QWORD *)v108 + 16LL) + *(_QWORD *)v108, *(int *)(*(_QWORD *)v108 + 4LL), 0);
    if ( *(_BYTE *)(*v30 + 32LL) )
      QTextStream::operator<<(*v30, 32);
    v16 = (const QByteArray *)((char *)v16 + 8);
    QString::~QString(&v115);
    QString::~QString(&v116);
    QDebug::~QDebug((QDebug *)&v114);
    QByteArray::~QByteArray(v108);
  }
  if ( *(_DWORD *)(*(_QWORD *)a3 + 4LL) )
  {
    QByteArray::QByteArray((QByteArray *)&v117, "password", -1);
    QByteArray::QByteArray((QByteArray *)&v118, "oldpassword", -1);
    QByteArray::QByteArray((QByteArray *)&v119, "newpassword", -1);
    QByteArray::QByteArray((QByteArray *)&v120, "newpasswordconfirmation", -1);
    QByteArray::QByteArray((QByteArray *)v121, "otppin", -1);
    QByteArray::QByteArray((QByteArray *)v122, "otp", -1);
    v113 = (QtPrivate::RefCount *)QListData::shared_null;
    QList<QByteArray>::reserve(&v113, 6);
    v31 = &v117;
    do
    {
      QList<QByteArray>::append(&v113);
      ++v31;
    }
    while ( v31 != (__int64 *)v123 );
    v32 = (__int64 *)v123;
    do
      QByteArray::~QByteArray(--v32);
    while ( v32 != &v117 );
    QByteArray::split((QByteArray *)&v112, a3);
    QList<QByteArray>::detach(&v112);
    v33 = (QByteArray *)(v112 + 8LL * *(int *)(v112 + 8) + 16);
    QList<QByteArray>::detach(&v112);
    for ( i = (QByteArray *)(v112 + 8LL * *(int *)(v112 + 12) + 16); i != v33; v33 = (QByteArray *)((char *)v33 + 8) )
    {
      if ( *(_DWORD *)v113 > 1u )
        QList<QByteArray>::detach_helper(&v113, *((unsigned int *)v113 + 1));
      v34 = v113;
      v35 = (volatile signed __int32 **)((char *)v113 + 8 * *((int *)v113 + 2) + 16);
      if ( *(_DWORD *)v113 > 1u )
      {
        QList<QByteArray>::detach_helper(&v113, *((unsigned int *)v113 + 1));
        v34 = v113;
      }
      v36 = (__int64)v34 + 8 * *((int *)v34 + 3) + 16;
      while ( (volatile signed __int32 **)v36 != v35 )
      {
        while ( 1 )
        {
          v41 = *v35;
          v117 = (__int64)v41;
          if ( (unsigned int)(*v41 + 1) > 1 )
            _InterlockedAdd(v41, 1u);
          v42 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v117, "=");
          v116 = v42;
          if ( (unsigned int)(*v42 + 1) > 1 )
            _InterlockedAdd(v42, 1u);
          v38 = v117;
          if ( !*(_DWORD *)v117
            || *(_DWORD *)v117 != -1 && (v37 = _InterlockedSub((volatile signed __int32 *)v117, 1u), v38 = v117, !v37) )
          {
            QArrayData::deallocate(v38, 1, 8);
          }
          QByteArray::startsWith(v33, (const QByteArray *)&v116);
          v39 = v116;
          if ( !*v116 )
            break;
          if ( *v116 != -1 )
          {
            v40 = _InterlockedSub(v116, 1u);
            v39 = v116;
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
    qmemcpy(&v117, "XYZ", 3);
    v111 = QArrayData::shared_null;
    v43 = QListData::shared_null;
    v44 = QListData::shared_null[1] <= 2;
    v110 = QListData::shared_null;
    ptr = QListData::shared_null;
    if ( v44 )
    {
      if ( QListData::shared_null[0] <= 1u )
      {
        QListData::realloc((QListData *)&ptr, 3);
      }
      else
      {
        v91 = (_DWORD *)QListData::detach((QListData *)&ptr, 3);
        v92 = 8LL * *((int *)ptr + 2);
        v93 = (char *)ptr + v92 + 16;
        if ( &QListData::shared_null[2 * unk_B19668 + 4] != (_DWORD *)v93 )
        {
          v94 = 8LL * *((int *)ptr + 3) - v92;
          if ( v94 > 0 )
            memcpy(v93, &QListData::shared_null[2 * unk_B19668 + 4], v94);
        }
        if ( !*v91 || *v91 != -1 && !_InterlockedSub(v91, 1u) )
          QListData::dispose(v91);
      }
      v43 = ptr;
    }
    v45 = &v117;
    while ( 1 )
    {
      if ( *v43 > 1u )
      {
        v108[0] = 0x7FFFFFFF;
        v46 = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
        v47 = (void *)QListData::detach_grow((QListData *)&ptr, v108, 1);
        v48 = (int *)ptr;
        v49 = v108[0];
        v50 = *((int *)ptr + 2);
        v51 = (char *)ptr + 16;
        v52 = 8 * v50;
        v53 = v108[0] + v50;
        if ( v46 != (char *)ptr + v52 + 16 && 8 * v53 - v52 > 0 )
        {
          memcpy((char *)ptr + v52 + 16, v46, 8 * v53 - v52);
          v48 = (int *)ptr;
          v49 = v108[0];
          v51 = (char *)ptr + 16;
          v53 = v108[0] + (__int64)*((int *)ptr + 2);
        }
        v54 = 8 * v53 + 8;
        v55 = &v46[8 * v49];
        v56 = &v51[v54];
        if ( v55 != v56 && 8LL * v48[3] - v54 > 0 )
          memcpy(v56, v55, 8LL * v48[3] - v54);
        if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v47) )
          QListData::dispose(v47);
        *((_BYTE *)ptr + 8 * v108[0] + 8 * (__int64)*((int *)ptr + 2) + 16) = *(_BYTE *)v45;
      }
      else
      {
        v57 = *(_BYTE *)v45;
        *(_BYTE *)QListData::append((QListData *)&ptr) = v57;
      }
      v45 = (__int64 *)((char *)v45 + 1);
      if ( v45 == (__int64 *)((char *)&v117 + 3) )
        break;
      v43 = ptr;
    }
    QList<QByteArray>::detach(&v112);
    v58 = (QByteArray *)(v112 + 8LL * *(int *)(v112 + 8) + 16);
    QList<QByteArray>::detach(&v112);
    v98 = 0;
    v104 = v112 + 8LL * *(int *)(v112 + 12) + 16;
    if ( v58 != (QByteArray *)v104 )
    {
      while ( 1 )
      {
        if ( *(_DWORD *)v113 > 1u )
          QList<QByteArray>::detach_helper(&v113, *((unsigned int *)v113 + 1));
        v63 = v113;
        v64 = (volatile signed __int32 **)((char *)v113 + 8 * *((int *)v113 + 2) + 16);
        if ( *(_DWORD *)v113 > 1u )
        {
          QList<QByteArray>::detach_helper(&v113, *((unsigned int *)v113 + 1));
          v63 = v113;
        }
        v96 = (volatile signed __int32 **)((char *)v63 + 8 * *((int *)v63 + 3) + 16);
        if ( v64 != v96 )
          break;
LABEL_153:
        QList<QByteArray>::append(&v110);
LABEL_89:
        v58 = (QByteArray *)((char *)v58 + 8);
        if ( (QByteArray *)v104 == v58 )
          goto LABEL_90;
      }
      v99 = 0;
      while ( 1 )
      {
        v71 = *v64;
        v117 = (__int64)v71;
        if ( (unsigned int)(*v71 + 1) > 1 )
          _InterlockedAdd(v71, 1u);
        v72 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v117, "=");
        v116 = v72;
        if ( (unsigned int)(*v72 + 1) > 1 )
          _InterlockedAdd(v72, 1u);
        v66 = v117;
        if ( !*(_DWORD *)v117
          || *(_DWORD *)v117 != -1 && (v65 = _InterlockedSub((volatile signed __int32 *)v117, 1u), v66 = v117, !v65) )
        {
          QArrayData::deallocate(v66, 1, 8);
        }
        v67 = QByteArray::startsWith(v58, (const QByteArray *)&v116);
        v68 = v116;
        v69 = v67;
        if ( *v116 && (*v116 == -1 || (v70 = _InterlockedSub(v116, 1u), v68 = v116, v70)) )
        {
          if ( v67 )
            goto LABEL_118;
        }
        else
        {
          QArrayData::deallocate(v68, 1, 8);
          if ( v69 )
          {
LABEL_118:
            if ( *(_DWORD *)ptr > 1u )
            {
              srca = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
              v86 = (QtPrivate::RefCount *)QListData::detach((QListData *)&ptr, *((_DWORD *)ptr + 1));
              v87 = srca;
              v88 = 8LL * *((int *)ptr + 2);
              v89 = (char *)ptr + v88 + 16;
              if ( srca != v89 )
              {
                v90 = 8LL * *((int *)ptr + 3) - v88;
                if ( v90 > 0 )
                {
                  srcb = v86;
                  memcpy(v89, v87, v90);
                  v86 = srcb;
                }
              }
              src = v86;
              if ( !(unsigned __int8)QtPrivate::RefCount::deref(v86) )
                QListData::dispose(src);
            }
            QByteArray::QByteArray(
              (QByteArray *)&v115,
              6,
              *((_BYTE *)ptr + 8 * v98 + 8 * (__int64)*((int *)ptr + 2) + 16));
            v73 = *v64;
            v117 = (__int64)v73;
            if ( (unsigned int)(*v73 + 1) > 1 )
              _InterlockedAdd(v73, 1u);
            v74 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v117, 61);
            v116 = v74;
            if ( (unsigned int)(*v74 + 1) > 1 )
              _InterlockedAdd(v74, 1u);
            v75 = v117;
            if ( !*(_DWORD *)v117
              || *(_DWORD *)v117 != -1 && (v76 = _InterlockedSub((volatile signed __int32 *)v117, 1u), v75 = v117, !v76) )
            {
              QArrayData::deallocate(v75, 1, 8);
            }
            v117 = (__int64)v116;
            if ( (unsigned int)(*v116 + 1) > 1 )
              _InterlockedAdd(v116, 1u);
            v77 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)&v117, (const QByteArray *)&v115);
            v114 = v77;
            if ( (unsigned int)(*v77 + 1) > 1 )
              _InterlockedAdd(v77, 1u);
            v78 = v117;
            if ( !*(_DWORD *)v117
              || *(_DWORD *)v117 != -1 && (v79 = _InterlockedSub((volatile signed __int32 *)v117, 1u), v78 = v117, !v79) )
            {
              QArrayData::deallocate(v78, 1, 8);
            }
            QList<QByteArray>::append(&v110);
            v80 = v114;
            if ( !*v114 || *v114 != -1 && (v81 = _InterlockedSub(v114, 1u), v80 = v114, !v81) )
              QArrayData::deallocate(v80, 1, 8);
            v82 = v116;
            if ( !*v116 || *v116 != -1 && (v83 = _InterlockedSub(v116, 1u), v82 = v116, !v83) )
              QArrayData::deallocate(v82, 1, 8);
            v84 = v115;
            if ( !*v115 || *v115 != -1 && (v85 = _InterlockedSub(v115, 1u), v84 = v115, !v85) )
              QArrayData::deallocate(v84, 1, 8);
            v99 = v69;
            v98 = (v98 + 1) % (*((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2));
          }
        }
        if ( v96 == ++v64 )
        {
          if ( v99 )
            goto LABEL_89;
          goto LABEL_153;
        }
      }
    }
LABEL_90:
    LOBYTE(v114) = 38;
    QtPrivate::QByteArrayList_join((QByteArray *)&v117);
    v59 = v117;
    v117 = (__int64)v111;
    v111 = (_DWORD *)v59;
    QByteArray::~QByteArray(&v117);
    v117 = 2;
    v118 = 0;
    v119 = 0;
    v120 = "default";
    QMessageLogger::debug((QMessageLogger *)&v114);
    v60 = v114;
    if ( *((int *)v114 + 10) > 1 )
      *((_DWORD *)v114 + 18) |= 1u;
    *((_BYTE *)v60 + 32) = 0;
    QString::QString((QString *)&v116, "  Vx%1 ");
    QString::arg(&v115, &v116, a1, 16, 16, 48);
    v61 = QDebug::operator<<(&v114, &v115);
    v62 = QDebug::operator<<(v61, ", with additional request data:\n");
    QDebug::operator<<(v62, &v111);
    QString::~QString(&v115);
    QString::~QString(&v116);
    QDebug::~QDebug((QDebug *)&v114);
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)ptr) )
      QListData::dispose(ptr);
    QList<QByteArray>::~QList(&v110);
    QByteArray::~QByteArray(&v111);
    QList<QByteArray>::~QList(&v112);
    QList<QByteArray>::~QList(&v113);
  }
  QList<QByteArray>::~QList(&v105);
  QNetworkRequest::~QNetworkRequest((QNetworkRequest *)v106);
  QString::~QString(&v107);
}
