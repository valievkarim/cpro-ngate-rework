// EA 0x50c1a0 _ZN10vpnSession10printReplyEP13QNetworkReply
void __fastcall vpnSession::printReply(vpnSession *this, QNetworkReply *a2)
{
  int v2; // edx
  __int64 v3; // rax
  __int64 v4; // rax
  _QWORD *v5; // r12
  unsigned int v6; // eax
  __int64 v7; // r13
  __int64 v8; // rdi
  const char *v9; // rsi
  const QByteArray *v10; // rbx
  signed __int32 v11; // et0
  volatile signed __int32 *v12; // rdi
  volatile signed __int32 *v13; // rdi
  int v14; // eax
  signed __int32 v15; // et0
  volatile signed __int32 *v16; // rdi
  signed __int32 v17; // et0
  int v18; // edx
  int v19; // edx
  __int64 v20; // rax
  __int64 v21; // r13
  volatile signed __int32 *v22; // rdi
  signed __int32 v23; // et0
  __int64 v24; // rdi
  __int64 v25; // r13
  volatile signed __int32 *v26; // rdi
  signed __int32 v27; // et0
  __int64 v28; // rdi
  int v29; // r13d
  int v30; // eax
  __int64 v31; // rax
  __int64 v32; // rax
  __int64 v33; // rdx
  volatile signed __int32 *v34; // rax
  __int64 v35; // rax
  __int64 v36; // rax
  volatile signed __int32 *v37; // rax
  __int64 v38; // rax
  __int64 v39; // rax
  int v40; // r13d
  int v41; // eax
  __int64 v44; // [rsp+28h] [rbp-C0h]
  __int64 v45; // [rsp+48h] [rbp-A0h] BYREF
  __int64 v46; // [rsp+50h] [rbp-98h] BYREF
  volatile signed __int32 *v47; // [rsp+58h] [rbp-90h] BYREF
  __int64 v48; // [rsp+60h] [rbp-88h] BYREF
  volatile signed __int32 *v49; // [rsp+68h] [rbp-80h] BYREF
  _QWORD v50[2]; // [rsp+70h] [rbp-78h] BYREF
  volatile signed __int32 *v51[2]; // [rsp+80h] [rbp-68h] BYREF
  __int64 v52; // [rsp+90h] [rbp-58h] BYREF
  __int64 v53; // [rsp+98h] [rbp-50h]
  __int64 v54; // [rsp+A0h] [rbp-48h]
  char *v55; // [rsp+A8h] [rbp-40h]

  QNetworkReply::rawHeaderList((QNetworkReply *)&v45);
  v52 = 2;
  v55 = "default";
  v53 = 0;
  v54 = 0;
  QMessageLogger::debug((QMessageLogger *)&v46);
  v3 = v46;
  if ( *(int *)(v46 + 40) > 1 )
    *(_DWORD *)(v46 + 72) |= 1u;
  *(_BYTE *)(v3 + 32) = 0;
  v48 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v2);
  QString::arg(&v47, &v48, this, 16, 16, 48);
  v4 = QDebug::operator<<(&v46, &v47);
  v5 = (_QWORD *)QDebug::operator<<(v4, "Received http reply '");
  QNetworkReply::attribute((QVariant *)v50);
  v6 = QVariant::toUInt((QVariant *)v50, nullptr);
  QTextStream::operator<<(*v5, v6);
  if ( *(_BYTE *)(*v5 + 32LL) )
    QTextStream::operator<<(*v5, 32);
  v7 = QDebug::operator<<(v5, " ");
  QNetworkReply::attribute((QVariant *)v51);
  QVariant::toString((QVariant *)&v49);
  v8 = QDebug::operator<<(v7, &v49);
  v9 = "' with headers:";
  if ( *(_DWORD *)(v45 + 12) == *(_DWORD *)(v45 + 8) )
    v9 = "' without any headers";
  QDebug::operator<<(v8, v9);
  QString::~QString(&v49);
  QVariant::~QVariant((QVariant *)v51);
  QVariant::~QVariant((QVariant *)v50);
  QString::~QString(&v47);
  QString::~QString(&v48);
  QDebug::~QDebug((QDebug *)&v46);
  v10 = (const QByteArray *)(v45 + 16 + 8LL * *(int *)(v45 + 8));
  v44 = v45 + 16 + 8LL * *(int *)(v45 + 12);
  if ( (const QByteArray *)v44 != v10 )
  {
    while ( 1 )
    {
      QNetworkReply::rawHeader((QNetworkReply *)&v47, a2);
      if ( !(unsigned int)qstrcmp(v10, "Set-Cookie") )
        vpnSession::obfuscateSessionIdHeader((vpnSession *)&v47, (QByteArray *)"Set-Cookie", v18);
      v52 = 2;
      v53 = 0;
      v54 = 0;
      v55 = "default";
      QMessageLogger::debug((QMessageLogger *)&v48);
      v20 = v48;
      if ( *(int *)(v48 + 40) > 1 )
        *(_DWORD *)(v48 + 72) |= 1u;
      *(_BYTE *)(v20 + 32) = 0;
      v50[0] = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v19);
      QString::arg(&v49, v50, this, 16, 16, 48);
      QDebug::putString((QDebug *)&v48, (const QChar *)((char *)v49 + *((_QWORD *)v49 + 2)), *((unsigned int *)v49 + 1));
      v21 = v48;
      if ( *(_BYTE *)(v48 + 32) )
      {
        QTextStream::operator<<(v48, 32);
        v21 = v48;
      }
      QString::fromUtf8_helper((QString *)v51, "    ", 4);
      QTextStream::operator<<(v21, v51);
      v22 = v51[0];
      if ( *v51[0] && (*v51[0] == -1 || (v23 = _InterlockedSub(v51[0], 1u), v22 = v51[0], v23)) )
      {
        v24 = v48;
        if ( !*(_BYTE *)(v48 + 32) )
          goto LABEL_28;
      }
      else
      {
        QArrayData::deallocate(v22, 2, 8);
        v24 = v48;
        if ( !*(_BYTE *)(v48 + 32) )
          goto LABEL_28;
      }
      QTextStream::operator<<(v24, 32);
LABEL_28:
      QDebug::putByteArray(&v48, *(_QWORD *)(*(_QWORD *)v10 + 16LL) + *(_QWORD *)v10, *(int *)(*(_QWORD *)v10 + 4LL), 0);
      v25 = v48;
      if ( *(_BYTE *)(v48 + 32) )
      {
        QTextStream::operator<<(v48, 32);
        v25 = v48;
      }
      QString::fromUtf8_helper((QString *)v51, ": ", 2);
      QTextStream::operator<<(v25, v51);
      v26 = v51[0];
      if ( *v51[0] && (*v51[0] == -1 || (v27 = _InterlockedSub(v51[0], 1u), v26 = v51[0], v27)) )
      {
        v28 = v48;
        if ( !*(_BYTE *)(v48 + 32) )
          goto LABEL_34;
      }
      else
      {
        QArrayData::deallocate(v26, 2, 8);
        v28 = v48;
        if ( !*(_BYTE *)(v48 + 32) )
          goto LABEL_34;
      }
      QTextStream::operator<<(v28, 32);
LABEL_34:
      QDebug::putByteArray(&v48, (char *)v47 + *((_QWORD *)v47 + 2), *((int *)v47 + 1), 0);
      if ( *(_BYTE *)(v48 + 32) )
        QTextStream::operator<<(v48, 32);
      v12 = v49;
      if ( *v49 && (*v49 == -1 || (v11 = _InterlockedSub(v49, 1u), v12 = v49, v11)) )
      {
        v13 = (volatile signed __int32 *)v50[0];
        v14 = *(_DWORD *)v50[0];
        if ( *(_DWORD *)v50[0] )
          goto LABEL_12;
      }
      else
      {
        QArrayData::deallocate(v12, 2, 8);
        v13 = (volatile signed __int32 *)v50[0];
        v14 = *(_DWORD *)v50[0];
        if ( *(_DWORD *)v50[0] )
        {
LABEL_12:
          if ( v14 == -1 )
            goto LABEL_14;
          v15 = _InterlockedSub(v13, 1u);
          v13 = (volatile signed __int32 *)v50[0];
          if ( v15 )
            goto LABEL_14;
        }
      }
      QArrayData::deallocate(v13, 2, 8);
LABEL_14:
      QDebug::~QDebug((QDebug *)&v48);
      v16 = v47;
      if ( *v47 && (*v47 == -1 || (v17 = _InterlockedSub(v47, 1u), v16 = v47, v17)) )
      {
        v10 = (const QByteArray *)((char *)v10 + 8);
        if ( (const QByteArray *)v44 == v10 )
          break;
      }
      else
      {
        v10 = (const QByteArray *)((char *)v10 + 8);
        QArrayData::deallocate(v16, 1, 8);
        if ( (const QByteArray *)v44 == v10 )
          break;
      }
    }
  }
  if ( (*(__int64 (__fastcall **)(QNetworkReply *))(*(_QWORD *)a2 + 160LL))(a2) )
  {
    QIODevice::peek((QIODevice *)&v52, (__int64)a2);
    QString::fromLatin1((QString *)&v48, (const QByteArray *)&v52);
    QByteArray::~QByteArray(&v52);
    QString::QString((QString *)&v52, "<style>(.*?)</style>");
    QRegularExpression::QRegularExpression(&v47, &v52, 0);
    QString::~QString(&v52);
    QRegularExpression::setPatternOptions(&v47, 6);
    QRegularExpression::match(&v46, &v47, &v48, 0, 0, 0);
    if ( (unsigned __int8)QRegularExpressionMatch::hasMatch((QRegularExpressionMatch *)&v46) )
    {
      QString::QString((QString *)&v52, "<style>...skipped...</style>");
      v29 = QRegularExpressionMatch::capturedLength((QRegularExpressionMatch *)&v46, 0);
      v30 = QRegularExpressionMatch::capturedStart((QRegularExpressionMatch *)&v46, 0);
      QString::replace((QString *)&v48, v30, v29, (const QString *)&v52);
      QString::~QString(&v52);
    }
    QString::QString((QString *)&v52, "<img class=\"error_icon\"(.*?)>");
    QRegularExpression::setPattern((QRegularExpression *)&v47, (const QString *)&v52);
    QString::~QString(&v52);
    QRegularExpression::match(&v52, &v47, &v48, 0, 0, 0);
    v31 = v46;
    v46 = v52;
    v52 = v31;
    QRegularExpressionMatch::~QRegularExpressionMatch((QRegularExpressionMatch *)&v52);
    if ( (unsigned __int8)QRegularExpressionMatch::hasMatch((QRegularExpressionMatch *)&v46) )
    {
      QString::QString((QString *)&v52, "<img class=\"error_icon\"...skipped...>");
      v40 = QRegularExpressionMatch::capturedLength((QRegularExpressionMatch *)&v46, 0);
      v41 = QRegularExpressionMatch::capturedStart((QRegularExpressionMatch *)&v46, 0);
      QString::replace((QString *)&v48, v41, v40, (const QString *)&v52);
      QString::~QString(&v52);
    }
    v32 = (*(__int64 (__fastcall **)(QNetworkReply *))(*(_QWORD *)a2 + 160LL))(a2);
    v33 = *(int *)(v48 + 4);
    v52 = 2;
    v53 = 0;
    v54 = 0;
    v55 = "default";
    if ( v33 == v32 )
    {
      QMessageLogger::debug((QMessageLogger *)&v49);
      v37 = v49;
      if ( *((int *)v49 + 10) > 1 )
        *((_DWORD *)v49 + 18) |= 1u;
      *((_BYTE *)v37 + 32) = 0;
      QString::QString((QString *)v51, "  Vx%1 ");
      QString::arg(v50, v51, this, 16, 16, 48);
      v38 = QDebug::operator<<(&v49, v50);
      v39 = QDebug::operator<<(v38, ", with additional reply data:\n");
      QDebug::operator<<(v39, &v48);
    }
    else
    {
      QMessageLogger::debug((QMessageLogger *)&v49);
      v34 = v49;
      if ( *((int *)v49 + 10) > 1 )
        *((_DWORD *)v49 + 18) |= 1u;
      *((_BYTE *)v34 + 32) = 0;
      QString::QString((QString *)v51, "  Vx%1 ");
      QString::arg(v50, v51, this, 16, 16, 48);
      v35 = QDebug::operator<<(&v49, v50);
      v36 = QDebug::operator<<(v35, ", with additional reply data (part of it):\n");
      QDebug::operator<<(v36, &v48);
    }
    QString::~QString(v50);
    QString::~QString(v51);
    QDebug::~QDebug((QDebug *)&v49);
    QRegularExpressionMatch::~QRegularExpressionMatch((QRegularExpressionMatch *)&v46);
    QRegularExpression::~QRegularExpression(&v47);
    QString::~QString(&v48);
  }
  QList<QByteArray>::~QList(&v45);
}
