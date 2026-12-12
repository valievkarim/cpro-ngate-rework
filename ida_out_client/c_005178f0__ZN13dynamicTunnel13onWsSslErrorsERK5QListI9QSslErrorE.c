// EA 0x5178f0 _ZN13dynamicTunnel13onWsSslErrorsERK5QListI9QSslErrorE
__int64 __fastcall dynamicTunnel::onWsSslErrors(__int64 a1, __int64 a2)
{
  QSslError *v3; // rbp
  __int64 v4; // rax
  __int64 v5; // rax
  QObject **v6; // rax
  QObject **v7; // rax
  int v8; // edx
  __int64 v9; // rax
  volatile signed __int32 *v10; // rdi
  signed __int32 v11; // et0
  __int64 v12; // rdi
  volatile signed __int32 *v13; // rdi
  signed __int32 v14; // et0
  volatile signed __int32 *v15; // rdi
  int v16; // eax
  signed __int32 v17; // et0
  volatile signed __int32 *v18; // rdi
  volatile signed __int32 v19; // eax
  signed __int32 v20; // et0
  int v21; // edx
  __int64 v22; // rax
  __int64 v23; // rbp
  volatile signed __int32 *v24; // rdi
  signed __int32 v25; // et0
  __int64 v26; // rdi
  volatile signed __int32 *v27; // rdi
  signed __int32 v28; // et0
  volatile signed __int32 *v29; // rdi
  signed __int32 v30; // et0
  __int64 result; // rax
  char v32; // [rsp+0h] [rbp-A8h]
  __int64 v33; // [rsp+0h] [rbp-A8h]
  __int64 v34; // [rsp+10h] [rbp-98h] BYREF
  volatile signed __int32 *v35; // [rsp+18h] [rbp-90h] BYREF
  volatile signed __int32 *v36; // [rsp+20h] [rbp-88h] BYREF
  volatile signed __int32 *v37; // [rsp+28h] [rbp-80h] BYREF
  __int64 v38; // [rsp+30h] [rbp-78h] BYREF
  QSslError *v39; // [rsp+38h] [rbp-70h]
  __int64 v40; // [rsp+40h] [rbp-68h]
  int v41; // [rsp+48h] [rbp-60h]
  __int64 v42; // [rsp+50h] [rbp-58h] BYREF
  __int64 v43; // [rsp+58h] [rbp-50h]
  __int64 v44; // [rsp+60h] [rbp-48h]
  char *v45; // [rsp+68h] [rbp-40h]

  QList<QSslError>::QList(&v38, a2);
  v32 = 0;
  v3 = (QSslError *)(v38 + 16 + 8LL * *(int *)(v38 + 8));
  v39 = v3;
  v4 = *(int *)(v38 + 12);
  v41 = 1;
  v5 = v38 + 16 + 8 * v4;
  v40 = v5;
  while ( v3 != (QSslError *)v5 )
  {
    if ( `anonymous namespace'::Q_QGS_theStoragesInstance::guard < -1
      || (_BYTE)`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder
      || !_cxa_guard_acquire(&`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder) )
    {
      if ( `anonymous namespace'::Q_QGS_theStoragesInstance::guard < -1 )
        goto LABEL_38;
    }
    else
    {
      certificateStoragesThread::certificateStoragesThread(
        (certificateStoragesThread *)&`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder,
        nullptr);
      `anonymous namespace'::Q_QGS_theStoragesInstance::guard = -1;
      _cxa_guard_release(&`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder);
      __cxa_atexit(
        `anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::Holder::~Holder,
        &`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder,
        &_dso_handle);
      if ( `anonymous namespace'::Q_QGS_theStoragesInstance::guard < -1 )
      {
LABEL_38:
        v6 = nullptr;
        goto LABEL_5;
      }
    }
    if ( !(_BYTE)`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder
      && _cxa_guard_acquire(&`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder) )
    {
      certificateStoragesThread::certificateStoragesThread(
        (certificateStoragesThread *)&`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder,
        nullptr);
      `anonymous namespace'::Q_QGS_theStoragesInstance::guard = -1;
      _cxa_guard_release(&`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder);
      __cxa_atexit(
        `anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::Holder::~Holder,
        &`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder,
        &_dso_handle);
    }
    v6 = (QObject **)&`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder;
LABEL_5:
    if ( !QMetaObject::cast((QMetaObject *)&cspCertificateStorage::staticMetaObject, v6[3]) )
      goto LABEL_12;
    if ( `anonymous namespace'::Q_QGS_theStoragesInstance::guard < -1 )
    {
      v7 = nullptr;
    }
    else
    {
      if ( !(_BYTE)`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder
        && _cxa_guard_acquire(&`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder) )
      {
        certificateStoragesThread::certificateStoragesThread(
          (certificateStoragesThread *)&`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder,
          nullptr);
        `anonymous namespace'::Q_QGS_theStoragesInstance::guard = -1;
        _cxa_guard_release(&`guard variable for'`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder);
        __cxa_atexit(
          `anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::Holder::~Holder,
          &`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder,
          &_dso_handle);
      }
      v7 = (QObject **)&`anonymous namespace'::Q_QGS_theStoragesInstance::innerFunction(void)::holder;
    }
    if ( !*(_BYTE *)(QMetaObject::cast((QMetaObject *)&cspCertificateStorage::staticMetaObject, v7[3]) + 18) )
      goto LABEL_12;
    QWebSocket::sslConfiguration((QWebSocket *)&v42);
    if ( !(unsigned __int8)QSslConfiguration::testSslOption(&v42, 0x80000000LL)
      || (unsigned int)QSslError::error(v3) != 12
      || !*(_BYTE *)(a1 + 240) )
    {
      QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v42);
LABEL_12:
      v42 = 2;
      v45 = "default";
      v43 = 0;
      v44 = 0;
      QMessageLogger::critical((QMessageLogger *)&v34);
      v9 = v34;
      if ( *(int *)(v34 + 40) > 1 )
        *(_DWORD *)(v34 + 72) |= 1u;
      *(_BYTE *)(v9 + 32) = 0;
      v36 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v8);
      QString::arg(&v35, &v36, a1, 16, 16, 48);
      QDebug::putString((QDebug *)&v34, (const QChar *)((char *)v35 + *((_QWORD *)v35 + 2)), *((unsigned int *)v35 + 1));
      v33 = v34;
      if ( *(_BYTE *)(v34 + 32) )
      {
        QTextStream::operator<<(v34, 32);
        v33 = v34;
      }
      QString::fromUtf8_helper((QString *)&v37, "Dynamic tunnel websocket SSL handshake error: ", 46);
      QTextStream::operator<<(v33, &v37);
      v10 = v37;
      if ( *v37 && (*v37 == -1 || (v11 = _InterlockedSub(v37, 1u), v10 = v37, v11)) )
      {
        v12 = v34;
        if ( !*(_BYTE *)(v34 + 32) )
          goto LABEL_20;
LABEL_45:
        QTextStream::operator<<(v12, 32);
      }
      else
      {
        QArrayData::deallocate(v10, 2, 8);
        v12 = v34;
        if ( *(_BYTE *)(v34 + 32) )
          goto LABEL_45;
      }
LABEL_20:
      QSslError::errorString((QSslError *)&v37);
      QDebug::putString((QDebug *)&v34, (const QChar *)((char *)v37 + *((_QWORD *)v37 + 2)), *((unsigned int *)v37 + 1));
      if ( *(_BYTE *)(v34 + 32) )
        QTextStream::operator<<(v34, 32);
      v13 = v37;
      if ( *v37 && (*v37 == -1 || (v14 = _InterlockedSub(v37, 1u), v13 = v37, v14)) )
      {
        v15 = v35;
        v16 = *v35;
        if ( *v35 )
        {
LABEL_26:
          if ( v16 == -1 || (v17 = _InterlockedSub(v15, 1u), v15 = v35, v17) )
          {
            v18 = v36;
            v19 = *v36;
            if ( *v36 )
            {
LABEL_29:
              if ( v19 == -1 )
                goto LABEL_31;
              v20 = _InterlockedSub(v18, 1u);
              v18 = v36;
              if ( v20 )
                goto LABEL_31;
            }
LABEL_43:
            QArrayData::deallocate(v18, 2, 8);
LABEL_31:
            QDebug::~QDebug((QDebug *)&v34);
            v32 = 1;
            goto LABEL_32;
          }
        }
      }
      else
      {
        QArrayData::deallocate(v13, 2, 8);
        v15 = v35;
        v16 = *v35;
        if ( *v35 )
          goto LABEL_26;
      }
      QArrayData::deallocate(v15, 2, 8);
      v18 = v36;
      v19 = *v36;
      if ( *v36 )
        goto LABEL_29;
      goto LABEL_43;
    }
    QSslConfiguration::~QSslConfiguration((QSslConfiguration *)&v42);
    v42 = 2;
    v43 = 0;
    v44 = 0;
    v45 = "default";
    QMessageLogger::warning((QMessageLogger *)&v34);
    v22 = v34;
    if ( *(int *)(v34 + 40) > 1 )
      *(_DWORD *)(v34 + 72) |= 1u;
    *(_BYTE *)(v22 + 32) = 0;
    v36 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v21);
    QString::arg(&v35, &v36, a1, 16, 16, 48);
    QDebug::putString((QDebug *)&v34, (const QChar *)((char *)v35 + *((_QWORD *)v35 + 2)), *((unsigned int *)v35 + 1));
    v23 = v34;
    if ( *(_BYTE *)(v34 + 32) )
    {
      QTextStream::operator<<(v34, 32);
      v23 = v34;
    }
    QString::fromUtf8_helper(
      (QString *)&v37,
      "Dynamic tunnel websocket unable to check revocation status for peer certificate (will be ignored)",
      97);
    QTextStream::operator<<(v23, &v37);
    v24 = v37;
    if ( *v37 && (*v37 == -1 || (v25 = _InterlockedSub(v37, 1u), v24 = v37, v25)) )
    {
      v26 = v34;
      if ( !*(_BYTE *)(v34 + 32) )
        goto LABEL_59;
    }
    else
    {
      QArrayData::deallocate(v24, 2, 8);
      v26 = v34;
      if ( !*(_BYTE *)(v34 + 32) )
        goto LABEL_59;
    }
    QTextStream::operator<<(v26, 32);
LABEL_59:
    v27 = v35;
    if ( !*v35 || *v35 != -1 && (v28 = _InterlockedSub(v35, 1u), v27 = v35, !v28) )
      QArrayData::deallocate(v27, 2, 8);
    v29 = v36;
    if ( !*v36 || *v36 != -1 && (v30 = _InterlockedSub(v36, 1u), v29 = v36, !v30) )
      QArrayData::deallocate(v29, 2, 8);
    QDebug::~QDebug((QDebug *)&v34);
LABEL_32:
    v41 = 1;
    v5 = v40;
    v3 = (QSslError *)((char *)v39 + 8);
    v39 = (QSslError *)((char *)v39 + 8);
  }
  result = QList<QSslError>::~QList(&v38);
  if ( !v32 )
    return QWebSocket::ignoreSslErrors(*(QWebSocket **)(a1 + 200));
  return result;
}
