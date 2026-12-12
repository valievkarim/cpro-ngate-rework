// EA 0x514560 _ZN13dynamicTunnel18printWsPeerRequestE15QNetworkRequestb
void __fastcall dynamicTunnel::printWsPeerRequest(__int64 a1, const QByteArray *a2, int a3)
{
  char v3; // bl
  int v4; // edx
  volatile signed __int32 *v5; // rax
  __int64 v6; // rax
  __int64 v7; // r12
  __int64 v8; // rax
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // r13
  __int64 v12; // rdi
  const char *v13; // rsi
  volatile signed __int32 **v14; // rbx
  signed __int32 v15; // et0
  volatile signed __int32 *v16; // rdi
  volatile signed __int32 *v17; // rdi
  volatile signed __int32 v18; // eax
  signed __int32 v19; // et0
  volatile signed __int32 *v20; // rdi
  signed __int32 v21; // et0
  volatile signed __int32 *v22; // rdi
  volatile signed __int32 v23; // eax
  signed __int32 v24; // et0
  volatile signed __int32 *v25; // rdx
  int v26; // edx
  int v27; // edx
  __int64 v28; // rax
  __int64 v29; // r13
  volatile signed __int32 *v30; // rdi
  signed __int32 v31; // et0
  __int64 v32; // rdi
  __int64 v33; // r13
  volatile signed __int32 *v34; // rdi
  signed __int32 v35; // et0
  __int64 v36; // rdi
  __int64 v39; // [rsp+20h] [rbp-B8h]
  __int64 v40; // [rsp+40h] [rbp-98h] BYREF
  __int64 v41; // [rsp+48h] [rbp-90h] BYREF
  volatile signed __int32 *v42; // [rsp+50h] [rbp-88h] BYREF
  volatile signed __int32 *v43; // [rsp+58h] [rbp-80h] BYREF
  __int64 v44; // [rsp+60h] [rbp-78h] BYREF
  volatile signed __int32 *v45; // [rsp+68h] [rbp-70h] BYREF
  volatile signed __int32 *v46; // [rsp+70h] [rbp-68h] BYREF
  volatile signed __int32 *v47; // [rsp+78h] [rbp-60h] BYREF
  __int64 v48; // [rsp+80h] [rbp-58h]
  __int64 v49; // [rsp+88h] [rbp-50h]
  __int64 v50; // [rsp+90h] [rbp-48h]
  char *v51; // [rsp+98h] [rbp-40h]

  v3 = a3;
  v41 = QString::fromAscii_helper((QString *)"GET", (const char *)3, a3);
  QNetworkRequest::rawHeaderList((QNetworkRequest *)&v40);
  v48 = 2;
  v51 = "default";
  v49 = 0;
  v50 = 0;
  QMessageLogger::debug((QMessageLogger *)&v42);
  v5 = v42;
  if ( *((int *)v42 + 10) > 1 )
    *((_DWORD *)v42 + 18) |= 1u;
  *((_BYTE *)v5 + 32) = 0;
  v44 = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v4);
  QString::arg(&v43, &v44, a1, 16, 16, 48);
  v6 = QDebug::operator<<(&v42, &v43);
  v7 = QDebug::operator<<(v6, "Created ");
  if ( v3 )
    QString::QString((QString *)&v45, "proxied ");
  else
    v45 = QArrayData::shared_null;
  v8 = QDebug::operator<<(v7, &v45);
  v9 = QDebug::operator<<(v8, "http request (approximation) '");
  v10 = QDebug::operator<<(v9, &v41);
  v11 = QDebug::operator<<(v10, " ");
  QNetworkRequest::url((QNetworkRequest *)&v47);
  QUrl::toString((QString *)&v46);
  v12 = QDebug::operator<<(v11, &v46);
  v13 = "' with headers:";
  if ( *(_DWORD *)(v40 + 12) == *(_DWORD *)(v40 + 8) )
    v13 = "' without any headers";
  QDebug::operator<<(v12, v13);
  QString::~QString(&v46);
  QUrl::~QUrl((QUrl *)&v47);
  QString::~QString(&v45);
  QString::~QString(&v43);
  QString::~QString(&v44);
  QDebug::~QDebug((QDebug *)&v42);
  v14 = (volatile signed __int32 **)(v40 + 16 + 8LL * *(int *)(v40 + 8));
  v39 = v40 + 16 + 8LL * *(int *)(v40 + 12);
  if ( (volatile signed __int32 **)v39 != v14 )
  {
    while ( 1 )
    {
      v25 = *v14;
      v42 = v25;
      if ( (unsigned int)(*v25 + 1) > 1 )
        _InterlockedAdd(v25, 1u);
      QNetworkRequest::rawHeader((QNetworkRequest *)&v43, a2);
      if ( !(unsigned int)qstrcmp((const QByteArray *)&v42, "Cookie") )
        vpnSession::obfuscateSessionIdHeader((vpnSession *)&v43, (QByteArray *)"Cookie", v26);
      v48 = 2;
      v49 = 0;
      v50 = 0;
      v51 = "default";
      QMessageLogger::debug((QMessageLogger *)&v44);
      v28 = v44;
      if ( *(int *)(v44 + 40) > 1 )
        *(_DWORD *)(v44 + 72) |= 1u;
      *(_BYTE *)(v28 + 32) = 0;
      v46 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v27);
      QString::arg(&v45, &v46, a1, 16, 16, 48);
      QDebug::putString((QDebug *)&v44, (const QChar *)((char *)v45 + *((_QWORD *)v45 + 2)), *((unsigned int *)v45 + 1));
      v29 = v44;
      if ( *(_BYTE *)(v44 + 32) )
      {
        QTextStream::operator<<(v44, 32);
        v29 = v44;
      }
      QString::fromUtf8_helper((QString *)&v47, "    ", 4);
      QTextStream::operator<<(v29, &v47);
      v30 = v47;
      if ( *v47 && (*v47 == -1 || (v31 = _InterlockedSub(v47, 1u), v30 = v47, v31)) )
      {
        v32 = v44;
        if ( !*(_BYTE *)(v44 + 32) )
          goto LABEL_33;
      }
      else
      {
        QArrayData::deallocate(v30, 2, 8);
        v32 = v44;
        if ( !*(_BYTE *)(v44 + 32) )
          goto LABEL_33;
      }
      QTextStream::operator<<(v32, 32);
LABEL_33:
      QDebug::putByteArray(&v44, (char *)v42 + *((_QWORD *)v42 + 2), *((int *)v42 + 1), 0);
      v33 = v44;
      if ( *(_BYTE *)(v44 + 32) )
      {
        QTextStream::operator<<(v44, 32);
        v33 = v44;
      }
      QString::fromUtf8_helper((QString *)&v47, ": ", 2);
      QTextStream::operator<<(v33, &v47);
      v34 = v47;
      if ( *v47 && (*v47 == -1 || (v35 = _InterlockedSub(v47, 1u), v34 = v47, v35)) )
      {
        v36 = v44;
        if ( !*(_BYTE *)(v44 + 32) )
          goto LABEL_39;
      }
      else
      {
        QArrayData::deallocate(v34, 2, 8);
        v36 = v44;
        if ( !*(_BYTE *)(v44 + 32) )
          goto LABEL_39;
      }
      QTextStream::operator<<(v36, 32);
LABEL_39:
      QDebug::putByteArray(&v44, (char *)v43 + *((_QWORD *)v43 + 2), *((int *)v43 + 1), 0);
      if ( *(_BYTE *)(v44 + 32) )
        QTextStream::operator<<(v44, 32);
      v16 = v45;
      if ( *v45 && (*v45 == -1 || (v15 = _InterlockedSub(v45, 1u), v16 = v45, v15)) )
      {
        v17 = v46;
        v18 = *v46;
        if ( *v46 )
          goto LABEL_12;
      }
      else
      {
        QArrayData::deallocate(v16, 2, 8);
        v17 = v46;
        v18 = *v46;
        if ( *v46 )
        {
LABEL_12:
          if ( v18 == -1 )
            goto LABEL_14;
          v19 = _InterlockedSub(v17, 1u);
          v17 = v46;
          if ( v19 )
            goto LABEL_14;
        }
      }
      QArrayData::deallocate(v17, 2, 8);
LABEL_14:
      QDebug::~QDebug((QDebug *)&v44);
      v20 = v43;
      if ( *v43 && (*v43 == -1 || (v21 = _InterlockedSub(v43, 1u), v20 = v43, v21)) )
      {
        v22 = v42;
        v23 = *v42;
        if ( !*v42 )
          goto LABEL_47;
LABEL_18:
        if ( v23 != -1 )
        {
          v24 = _InterlockedSub(v22, 1u);
          v22 = v42;
          if ( !v24 )
            goto LABEL_47;
        }
        if ( (volatile signed __int32 **)v39 == ++v14 )
          break;
      }
      else
      {
        QArrayData::deallocate(v20, 1, 8);
        v22 = v42;
        v23 = *v42;
        if ( *v42 )
          goto LABEL_18;
LABEL_47:
        ++v14;
        QArrayData::deallocate(v22, 1, 8);
        if ( (volatile signed __int32 **)v39 == v14 )
          break;
      }
    }
  }
  QList<QByteArray>::~QList(&v40);
  QString::~QString(&v41);
}
