// EA 0x50f4f0 _ZN10vpnSession16setPeerCertChainE5QListI15QSslCertificateE
void __fastcall vpnSession::setPeerCertChain(_QWORD *a1, __int64 *a2)
{
  _DWORD *v4; // rax
  __int64 v5; // rdx
  __int64 v6; // rcx
  unsigned __int64 *v7; // rsi
  _DWORD *v8; // rax
  __int64 v9; // rdi
  unsigned __int64 v10; // rbx
  __int64 v11; // rax
  certificate *v12; // rdx
  certificate *v13; // r13
  _QWORD *v14; // rax
  certificate *v15; // rdi
  __int64 v16; // rax
  __int64 v17; // rax
  __int64 v18; // r15
  QReadWriteLock *v19; // rdx
  QtPrivate::RefCount *v20; // rax
  __int64 v21; // rax
  int v22; // r14d
  int v23; // edx
  __int64 v24; // rax
  QDebug *v25; // r12
  _DWORD *v26; // rax
  _DWORD *v27; // rsi
  __int64 v28; // r8
  _DWORD *v29; // rax
  __int64 v30; // r13
  _DWORD *v31; // rbx
  _DWORD *v32; // r14
  void *v33; // rdi
  __int64 v34; // [rsp+28h] [rbp-B0h]
  char v35[8]; // [rsp+38h] [rbp-A0h] BYREF
  char v36[8]; // [rsp+40h] [rbp-98h] BYREF
  __int64 v37; // [rsp+48h] [rbp-90h] BYREF
  __int64 v38; // [rsp+50h] [rbp-88h] BYREF
  __int64 v39; // [rsp+58h] [rbp-80h] BYREF
  QtPrivate::RefCount *v40; // [rsp+60h] [rbp-78h] BYREF
  unsigned __int64 v41; // [rsp+68h] [rbp-70h] BYREF
  certificate *v42; // [rsp+70h] [rbp-68h] BYREF
  void *v43; // [rsp+78h] [rbp-60h]
  unsigned __int64 v44; // [rsp+80h] [rbp-58h] BYREF
  __int64 v45; // [rsp+88h] [rbp-50h]
  __int64 v46; // [rsp+90h] [rbp-48h]
  char *v47; // [rsp+98h] [rbp-40h]

  if ( !a1[42] )
    goto LABEL_3;
  v4 = (_DWORD *)a1[44];
  v5 = (int)v4[3];
  v6 = (int)v4[2];
  if ( (_DWORD)v6 == (_DWORD)v5 )
    goto LABEL_3;
  v27 = (_DWORD *)*a2;
  if ( v4 != v27 )
  {
    v28 = (int)v27[2];
    if ( (_DWORD)v5 - (_DWORD)v6 != v27[3] - (_DWORD)v28 )
      goto LABEL_3;
    v29 = v4 + 4;
    v30 = (__int64)&v27[2 * v28 + 4];
    v31 = &v29[2 * v6];
    v32 = &v29[2 * v5];
    if ( v31 != v32 )
    {
      while ( (unsigned __int8)QSslCertificate::operator==(v31, v30) )
      {
        v31 += 2;
        v30 += 8;
        if ( v32 == v31 )
          return;
      }
LABEL_3:
      v44 = (unsigned __int64)QArrayData::shared_null;
      v7 = &v44;
      QSslCertificate::QSslCertificate(v35, &v44, 0);
      QByteArray::~QByteArray(&v44);
      v8 = (_DWORD *)*a2;
      if ( *(_DWORD *)(*a2 + 8) != *(_DWORD *)(*a2 + 12) )
      {
        if ( *v8 > 1u )
        {
          QList<QSslCertificate>::detach_helper(a2, (unsigned int)v8[1]);
          v8 = (_DWORD *)*a2;
        }
        v7 = (unsigned __int64 *)&v8[2 * v8[2] + 4];
        QSslCertificate::operator=(v35, v7);
      }
      v9 = a1[42];
      if ( v9 && (v7 = (unsigned __int64 *)v35, (unsigned __int8)QSslCertificate::operator==(v9 + 16, v35)) )
      {
        v10 = (unsigned __int64)(a1 + 2);
      }
      else
      {
        if ( !(unsigned __int8)QSslCertificate::isNull((QSslCertificate *)v35) )
        {
          QUrl::toString((QString *)v36);
          v13 = (certificate *)operator new(0xC8u);
          certificate::certificate(v13, nullptr);
          v42 = v13;
          v14 = (_QWORD *)operator new(0x18u);
          v14[2] = v13;
          v14[1] = QtSharedPointer::ExternalRefCountWithCustomDeleter<certificate,QtSharedPointer::NormalDeleter>::deleter;
          *((_DWORD *)v14 + 1) = 1;
          *(_DWORD *)v14 = 1;
          v43 = v14;
          QtSharedPointer::ExternalRefCountData::setQObjectShared((QtSharedPointer::ExternalRefCountData *)v14, v13, 1);
          v15 = v42;
          *((_BYTE *)v42 + 32) = 0;
          QString::operator=((char *)v15 + 40);
          certificate::loadFromQSsl(v42, (const QSslCertificate *)v35);
          v10 = (unsigned __int64)(a1 + 2);
          v44 = (unsigned __int64)(a1 + 2);
          QWriteLocker::relock((QWriteLocker *)&v44);
          QSharedPointer<certificate>::operator=(a1 + 42, &v42);
          if ( v44 && (v44 & 1) != 0 )
          {
            v44 &= ~1uLL;
            QReadWriteLock::unlock((QReadWriteLock *)v44);
          }
          v44 = 2;
          v47 = "default";
          v45 = 0;
          v46 = 0;
          QMessageLogger::debug((QMessageLogger *)&v37);
          v16 = v37;
          if ( *(int *)(v37 + 40) > 1 )
            *(_DWORD *)(v37 + 72) |= 1u;
          *(_BYTE *)(v16 + 32) = 0;
          QString::QString((QString *)&v39, "  Vx%1 ");
          QString::arg(&v38, &v39, a1, 16, 16, 48);
          v17 = QDebug::operator<<(&v37, &v38);
          v18 = QDebug::operator<<(v17, "Peer certificate:\n");
          v40 = *(QtPrivate::RefCount **)(a1[42] + 96LL);
          QtPrivate::RefCount::ref(v40);
          v34 = QDebug::operator<<(v18, &v40);
          QSslCertificate::toPem((QSslCertificate *)&v41);
          v7 = &v41;
          QDebug::operator<<(v34, &v41);
          QByteArray::~QByteArray(&v41);
          QString::~QString(&v40);
          QString::~QString(&v38);
          QString::~QString(&v39);
          QDebug::~QDebug((QDebug *)&v37);
          if ( v43 )
            QSharedPointer<certificateRevocationList>::deref(v43);
          QString::~QString(v36);
          v11 = *a2;
          if ( *(_DWORD *)(*a2 + 12) == *(_DWORD *)(*a2 + 8) )
            goto LABEL_8;
          goto LABEL_18;
        }
        v10 = (unsigned __int64)(a1 + 2);
        v44 = (unsigned __int64)(a1 + 2);
        QWriteLocker::relock((QWriteLocker *)&v44);
        v33 = (void *)a1[43];
        *((_OWORD *)a1 + 21) = 0;
        if ( v33 )
          QSharedPointer<certificateRevocationList>::deref(v33);
        if ( v44 && (v44 & 1) != 0 )
        {
          v44 &= ~1uLL;
          QReadWriteLock::unlock((QReadWriteLock *)v44);
        }
      }
      v11 = *a2;
      if ( *(_DWORD *)(*a2 + 12) == *(_DWORD *)(*a2 + 8) )
      {
LABEL_8:
        v41 = v10;
        QWriteLocker::relock((QWriteLocker *)&v41);
        v12 = (certificate *)a1[44];
        a1[44] = QListData::shared_null;
        v44 = (unsigned __int64)QListData::shared_null;
        v42 = v12;
        QList<QSslCertificate>::~QList(&v42, v7);
        QList<QSslCertificate>::~QList(&v44, v7);
        if ( v41 )
        {
          if ( (v41 & 1) != 0 )
          {
            v41 &= ~1uLL;
            QReadWriteLock::unlock((QReadWriteLock *)v41);
          }
        }
LABEL_9:
        QSslCertificate::~QSslCertificate((QSslCertificate *)v35);
        return;
      }
LABEL_18:
      if ( (v10 & 1) == 0 )
      {
        QReadWriteLock::lockForWrite((QReadWriteLock *)(v10 & 0xFFFFFFFFFFFFFFFELL));
        v11 = *a2;
        v10 |= 1u;
      }
      if ( a1[44] != v11 )
      {
        QList<QSslCertificate>::QList(&v44, a2);
        v19 = (QReadWriteLock *)a1[44];
        a1[44] = v44;
        v44 = (unsigned __int64)v19;
        QList<QSslCertificate>::~QList(&v44, a2);
      }
      QReadWriteLock::unlock((QReadWriteLock *)(v10 & 0xFFFFFFFFFFFFFFFELL));
      v44 = 2;
      v47 = "default";
      v45 = 0;
      v46 = 0;
      QMessageLogger::debug((QMessageLogger *)&v40);
      v20 = v40;
      if ( *((int *)v40 + 10) > 1 )
        *((_DWORD *)v40 + 18) |= 1u;
      *((_BYTE *)v20 + 32) = 0;
      QString::QString((QString *)&v42, "  Vx%1 ");
      QString::arg(&v41, &v42, a1, 16, 16, 48);
      v21 = QDebug::operator<<(&v40, &v41);
      QDebug::operator<<(v21, "Peer certificate chain:");
      QString::~QString(&v41);
      QString::~QString(&v42);
      v22 = 0;
      QDebug::~QDebug((QDebug *)&v40);
      if ( *(_DWORD *)(a1[44] + 12LL) - *(_DWORD *)(a1[44] + 8LL) > 0 )
      {
        do
        {
          v44 = 2;
          v45 = 0;
          v46 = 0;
          v47 = "default";
          QMessageLogger::debug((QMessageLogger *)&v38);
          v24 = v38;
          if ( *(int *)(v38 + 40) > 1 )
            *(_DWORD *)(v38 + 72) |= 1u;
          *(_BYTE *)(v24 + 32) = 0;
          v40 = (QtPrivate::RefCount *)QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v23);
          QString::arg(&v39, &v40, a1, 16, 16, 48);
          QDebug::putString((QDebug *)&v38, (const QChar *)(*(_QWORD *)(v39 + 16) + v39), *(unsigned int *)(v39 + 4));
          if ( *(_BYTE *)(v38 + 32) )
            QTextStream::operator<<(v38, 32);
          QString::QString(&v41, (unsigned int)(2 * v22), 32);
          QDebug::putString((QDebug *)&v38, (const QChar *)(*(_QWORD *)(v41 + 16) + v41), *(unsigned int *)(v41 + 4));
          if ( *(_BYTE *)(v38 + 32) )
            QTextStream::operator<<(v38, 32);
          v25 = (QDebug *)QDebug::operator<<(&v38, "[");
          v26 = (_DWORD *)a1[44];
          if ( *v26 > 1u )
            QList<QSslCertificate>::detach_helper(a1 + 44, (unsigned int)v26[1]);
          getSubjectText((QSslCertificate *)&v42);
          QDebug::putString(v25, (certificate *)((char *)v42 + *((_QWORD *)v42 + 2)), *((unsigned int *)v42 + 1));
          if ( *(_BYTE *)(*(_QWORD *)v25 + 32LL) )
            QTextStream::operator<<(*(_QWORD *)v25, 32);
          QDebug::operator<<(v25, "]");
          ++v22;
          QString::~QString(&v42);
          QString::~QString(&v41);
          QString::~QString(&v39);
          QString::~QString(&v40);
          QDebug::~QDebug((QDebug *)&v38);
        }
        while ( v22 < *(_DWORD *)(a1[44] + 12LL) - *(_DWORD *)(a1[44] + 8LL) );
      }
      goto LABEL_9;
    }
  }
}
