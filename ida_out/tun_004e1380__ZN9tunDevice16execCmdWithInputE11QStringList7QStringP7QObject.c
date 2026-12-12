// EA 0x4e1380 _ZN9tunDevice16execCmdWithInputE11QStringList7QStringP7QObject
__int64 __fastcall tunDevice::execCmdWithInput(QListData *a1, _QWORD *a2, QObject *a3)
{
  _DWORD *v3; // rax
  const QString *v4; // rbx
  volatile signed __int32 *v5; // rdx
  volatile signed __int32 *v6; // rax
  __int64 v7; // rdx
  unsigned int v8; // esi
  int v9; // ecx
  _WORD *v10; // rdx
  volatile signed __int32 *v11; // rdi
  signed __int32 v12; // et0
  volatile signed __int32 *v13; // rdi
  volatile signed __int32 v14; // eax
  signed __int32 v15; // et0
  __int64 *v16; // rax
  void *v17; // rbp
  volatile signed __int32 *v18; // rax
  volatile signed __int32 *v19; // rax
  bool v20; // cc
  __int64 v21; // rax
  __int64 v22; // rax
  __int64 v23; // rax
  const QChar *v24; // rsi
  int v25; // eax
  __int64 v26; // rax
  __int64 v27; // rax
  __int64 v28; // rax
  __int64 v29; // rax
  unsigned int v30; // eax
  volatile signed __int32 *v31; // rax
  __int64 v32; // rax
  unsigned int v33; // r13d
  __int64 v35; // rax
  __int64 v36; // rax
  __int64 v37; // rax
  __int64 v38; // rax
  __int64 v39; // rax
  __int64 v40; // rax
  __int64 v41; // rax
  __int64 v42; // rax
  volatile signed __int32 *v43; // rax
  __int64 v44; // rax
  unsigned int v45; // [rsp+0h] [rbp-B8h]
  QMetaObject *v46; // [rsp+0h] [rbp-B8h]
  const QString *v47; // [rsp+8h] [rbp-B0h]
  _DWORD *v50; // [rsp+28h] [rbp-90h] BYREF
  volatile signed __int32 *v51; // [rsp+30h] [rbp-88h] BYREF
  __int64 v52; // [rsp+38h] [rbp-80h] BYREF
  int v53[2]; // [rsp+40h] [rbp-78h] BYREF
  volatile signed __int32 *v54; // [rsp+48h] [rbp-70h] BYREF
  _BYTE v55[16]; // [rsp+50h] [rbp-68h] BYREF
  __int64 v56; // [rsp+60h] [rbp-58h] BYREF
  __int64 v57; // [rsp+68h] [rbp-50h]
  __int64 v58; // [rsp+70h] [rbp-48h]
  char *v59; // [rsp+78h] [rbp-40h]

  QProcess::QProcess((QProcess *)v55, a3);
  v51 = (volatile signed __int32 *)&QArrayData::shared_null;
  v50 = &QArrayData::shared_null;
  v3 = *(_DWORD **)a1;
  if ( *(_DWORD *)(*(_QWORD *)a1 + 12LL) != *(_DWORD *)(*(_QWORD *)a1 + 8LL) )
  {
    if ( *v3 > 1u )
    {
      QList<QString>::detach_helper(a1, (unsigned int)v3[1]);
      v3 = *(_DWORD **)a1;
      v4 = (const QString *)(*(_QWORD *)a1 + 8LL * *(int *)(*(_QWORD *)a1 + 8LL) + 16);
      if ( **(_DWORD **)a1 > 1u )
      {
        QList<QString>::detach_helper(a1, (unsigned int)v3[1]);
        v3 = *(_DWORD **)a1;
      }
    }
    else
    {
      v4 = (const QString *)&v3[2 * v3[2] + 4];
    }
    v47 = (const QString *)&v3[2 * v3[3] + 4];
    if ( v4 != v47 )
    {
      while ( 1 )
      {
        while ( 1 )
        {
          if ( v50[1] )
            QString::append(&v50, 32);
          if ( (unsigned int)QString::indexOf(v4, 32, 0, 1) != -1 )
            break;
          QString::append((QString *)&v50, v4);
          v4 = (const QString *)((char *)v4 + 8);
          if ( v47 == v4 )
          {
LABEL_24:
            v3 = *(_DWORD **)a1;
            goto LABEL_25;
          }
        }
        v5 = *(volatile signed __int32 **)v4;
        v56 = (__int64)v5;
        if ( (unsigned int)(*v5 + 1) > 1 )
          _InterlockedAdd(v5, 1u);
        QString::insert(&v56, 0, 34);
        v54 = (volatile signed __int32 *)v56;
        if ( (unsigned int)(*(_DWORD *)v56 + 1) > 1 )
          _InterlockedAdd((volatile signed __int32 *)v56, 1u);
        v6 = v54;
        if ( *v54 > 1u )
          break;
        v7 = *((int *)v54 + 1);
        v8 = v7 + 2;
        if ( (int)v7 + 2 > (v54[2] & 0x7FFFFFFFu) )
          goto LABEL_12;
LABEL_13:
        v9 = v7 + 1;
        v10 = (_WORD *)((char *)v6 + 2 * v7 + *((_QWORD *)v6 + 2));
        *((_DWORD *)v6 + 1) = v9;
        *v10 = 34;
        *(_WORD *)((char *)v54 + 2 * *((int *)v54 + 1) + *((_QWORD *)v54 + 2)) = 0;
        QString::append((QString *)&v50, (const QString *)&v54);
        v11 = v54;
        if ( *v54 && (*v54 == -1 || (v12 = _InterlockedSub(v54, 1u), v11 = v54, v12)) )
        {
          v13 = (volatile signed __int32 *)v56;
          v14 = *(_DWORD *)v56;
          if ( *(_DWORD *)v56 )
            goto LABEL_17;
        }
        else
        {
          QArrayData::deallocate(v11, 2, 8);
          v13 = (volatile signed __int32 *)v56;
          v14 = *(_DWORD *)v56;
          if ( *(_DWORD *)v56 )
          {
LABEL_17:
            if ( v14 == -1 )
              goto LABEL_19;
            v15 = _InterlockedSub(v13, 1u);
            v13 = (volatile signed __int32 *)v56;
            if ( v15 )
              goto LABEL_19;
          }
        }
        QArrayData::deallocate(v13, 2, 8);
LABEL_19:
        v4 = (const QString *)((char *)v4 + 8);
        if ( v47 == v4 )
          goto LABEL_24;
      }
      v8 = *((_DWORD *)v54 + 1) + 2;
LABEL_12:
      QString::reallocData((QString *)&v54, v8, 1);
      v6 = v54;
      v7 = *((int *)v54 + 1);
      goto LABEL_13;
    }
LABEL_25:
    if ( *v3 > 1u )
      QList<QString>::detach_helper(a1, *(unsigned int *)(*(_QWORD *)a1 + 4LL));
    v16 = (__int64 *)(*(_QWORD *)a1 + 8LL * *(int *)(*(_QWORD *)a1 + 8LL) + 16);
    v56 = *v16;
    *v16 = (__int64)&QArrayData::shared_null;
    if ( **(_DWORD **)a1 > 1u )
      QList<QString>::detach_helper(a1, *(unsigned int *)(*(_QWORD *)a1 + 4LL));
    v17 = (void *)(*(_QWORD *)a1 + 8LL * *(int *)(*(_QWORD *)a1 + 8LL) + 16);
    if ( **(_DWORD **)a1 > 1u )
    {
      QList<QString>::detach(a1);
      v17 = (void *)(*(_QWORD *)a1 + 8LL * *(int *)(*(_QWORD *)a1 + 8LL) + 16);
    }
    QString::~QString(v17);
    QListData::erase(a1, (void **)v17);
    v18 = v51;
    v51 = (volatile signed __int32 *)v56;
    v56 = (__int64)v18;
    QString::~QString(&v56);
    v59 = "default";
    v56 = 2;
    v57 = 0;
    v58 = 0;
    QMessageLogger::debug((QMessageLogger *)&v54);
    v19 = v54;
    v20 = *((_DWORD *)v54 + 10) <= 1;
    *((_BYTE *)v54 + 32) = 0;
    if ( !v20 )
      *((_DWORD *)v19 + 18) |= 1u;
    v21 = QDebug::operator<<(&v54, "Starting command:\n");
    v22 = QDebug::operator<<(v21, v50);
    v23 = QDebug::operator<<(v22, "\n\nwith additional data:\n");
    QDebug::operator<<(v23, *a2);
    QDebug::~QDebug((QDebug *)&v54);
    QProcess::start(v55, &v51, a1, 3);
    v24 = nullptr;
    if ( (_UNKNOWN *)*a2 != &QArrayData::shared_null )
      v24 = (const QChar *)(*(_QWORD *)(*a2 + 16LL) + *a2);
    QString::toLocal8Bit_helper((QString *)&v56, v24, *(_DWORD *)(*a2 + 4LL));
    QIODevice::write((QIODevice *)v55, (const char *)(*(_QWORD *)(v56 + 16) + v56), *(int *)(v56 + 4));
    QByteArray::~QByteArray(&v56);
    QProcess::closeWriteChannel((QProcess *)v55);
    QProcess::waitForFinished((QProcess *)v55, 15000);
    v45 = QProcess::state((QProcess *)v55);
    if ( v45 )
    {
      v56 = 2;
      v57 = 0;
      v58 = 0;
      v59 = "default";
      QMessageLogger::critical((QMessageLogger *)&v54);
      *((_BYTE *)v54 + 32) = 0;
      v35 = QDebug::operator<<(&v54, "Executed command:\n");
      v36 = QDebug::operator<<(v35, v50);
      v37 = QDebug::operator<<(v36, "\n\nwith additional data:\n");
      v38 = QDebug::operator<<(v37, *a2);
      *(_QWORD *)v53 = *(_QWORD *)QDebug::operator<<(v38, "\n\nwasn't finished in reasonable amount of time (");
      ++*(_DWORD *)(*(_QWORD *)v53 + 24LL);
      qt_QMetaEnum_debugOperator(
        (QDebug *)&v52,
        (int)v53,
        (const QMetaObject *)v45,
        (const char *)&QProcess::staticMetaObject);
      QDebug::operator<<(&v52, ")");
      QDebug::~QDebug((QDebug *)&v52);
      QDebug::~QDebug((QDebug *)v53);
      QDebug::~QDebug((QDebug *)&v54);
      QProcess::kill((QProcess *)v55);
    }
    else
    {
      if ( (unsigned int)QProcess::exitStatus((QProcess *)v55) )
      {
        v56 = 2;
        v57 = 0;
        v58 = 0;
        v59 = "default";
        QMessageLogger::critical((QMessageLogger *)&v54);
        *((_BYTE *)v54 + 32) = 0;
        v39 = QDebug::operator<<(&v54, "Executed command:\n");
        v40 = QDebug::operator<<(v39, v50);
        v41 = QDebug::operator<<(v40, "\n\nwith additional data:\n");
        v42 = QDebug::operator<<(v41, *a2);
        QDebug::operator<<(v42, "\n\ncrashed");
        v33 = 0;
        QDebug::~QDebug((QDebug *)&v54);
        goto LABEL_47;
      }
      v25 = QProcess::exitCode((QProcess *)v55);
      v56 = 2;
      v57 = 0;
      v58 = 0;
      v59 = "default";
      if ( !v25 )
      {
        QMessageLogger::debug((QMessageLogger *)&v54);
        QDebug::operator<<(&v54, "Command finished successfully");
        v33 = 1;
        QDebug::~QDebug((QDebug *)&v54);
        goto LABEL_47;
      }
      QMessageLogger::critical((QMessageLogger *)&v54);
      *((_BYTE *)v54 + 32) = 0;
      v26 = QDebug::operator<<(&v54, "Executed command:\n");
      v27 = QDebug::operator<<(v26, v50);
      v28 = QDebug::operator<<(v27, "\n\nwith additional data:\n");
      v29 = QDebug::operator<<(v28, *a2);
      v46 = (QMetaObject *)QDebug::operator<<(v29, "\n\nfinished with error code (");
      v30 = QProcess::exitCode((QProcess *)v55);
      QTextStream::operator<<(*(_QWORD *)v46, v30);
      if ( *(_BYTE *)(*(_QWORD *)v46 + 32LL) )
        QTextStream::operator<<(*(_QWORD *)v46, 32);
      QDebug::operator<<(v46, ")");
      QDebug::~QDebug((QDebug *)&v54);
      QProcess::readAllStandardOutput((QProcess *)&v56);
      QString::fromLocal8Bit((QString *)v53, (const QByteArray *)&v56);
      QByteArray::~QByteArray(&v56);
      QProcess::readAllStandardError((QProcess *)&v56);
      QString::fromLocal8Bit((QString *)&v52, (const QByteArray *)&v56);
      QByteArray::~QByteArray(&v56);
      if ( *(_DWORD *)(*(_QWORD *)v53 + 4LL) )
      {
        v56 = 2;
        v57 = 0;
        v58 = 0;
        v59 = "default";
        QMessageLogger::critical((QMessageLogger *)&v54);
        v43 = v54;
        v20 = *((_DWORD *)v54 + 10) <= 1;
        *((_BYTE *)v54 + 32) = 0;
        if ( !v20 )
          *((_DWORD *)v43 + 18) |= 1u;
        v44 = QDebug::operator<<(&v54, "stdout:\n");
        QDebug::operator<<(v44, *(_QWORD *)v53);
        QDebug::~QDebug((QDebug *)&v54);
      }
      if ( *(_DWORD *)(v52 + 4) )
      {
        v56 = 2;
        v57 = 0;
        v58 = 0;
        v59 = "default";
        QMessageLogger::critical((QMessageLogger *)&v54);
        v31 = v54;
        v20 = *((_DWORD *)v54 + 10) <= 1;
        *((_BYTE *)v54 + 32) = 0;
        if ( !v20 )
          *((_DWORD *)v31 + 18) |= 1u;
        v32 = QDebug::operator<<(&v54, "stderr:\n");
        QDebug::operator<<(v32, v52);
        QDebug::~QDebug((QDebug *)&v54);
      }
      QString::~QString(&v52);
      QString::~QString(v53);
    }
  }
  v33 = 0;
LABEL_47:
  QString::~QString(&v50);
  QString::~QString(&v51);
  QProcess::~QProcess((QProcess *)v55);
  return v33;
}
