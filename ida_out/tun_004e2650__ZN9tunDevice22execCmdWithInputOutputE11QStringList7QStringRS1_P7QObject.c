// EA 0x4e2650 _ZN9tunDevice22execCmdWithInputOutputE11QStringList7QStringRS1_P7QObject
__int64 __fastcall tunDevice::execCmdWithInputOutput(
        QListData *a1,
        _QWORD *a2,
        volatile signed __int32 **a3,
        QObject *a4)
{
  _DWORD *v4; // rax
  const QString *v5; // rbx
  volatile signed __int32 *v6; // rdx
  volatile signed __int32 *v7; // rax
  __int64 v8; // rdx
  unsigned int v9; // esi
  int v10; // ecx
  _WORD *v11; // rdx
  volatile signed __int32 *v12; // rdi
  signed __int32 v13; // et0
  volatile signed __int32 *v14; // rdi
  volatile signed __int32 v15; // eax
  signed __int32 v16; // et0
  __int64 v17; // rax
  int v18; // edx
  int v19; // edx
  int v20; // edx
  volatile signed __int32 **v21; // rax
  void *v22; // r12
  volatile signed __int32 *v23; // rdx
  volatile signed __int32 *v24; // rax
  bool v25; // cc
  __int64 v26; // rax
  __int64 v27; // rax
  __int64 v28; // rax
  const QChar *v29; // rsi
  __int64 v30; // rax
  __int64 v31; // rax
  __int64 v32; // rax
  __int64 v33; // rax
  unsigned int v34; // eax
  volatile signed __int32 *v35; // rax
  __int64 v36; // rax
  unsigned int v37; // r13d
  __int64 v39; // rax
  __int64 v40; // rax
  __int64 v41; // rax
  __int64 v42; // rax
  int v43; // edx
  const char *v44; // rsi
  _BYTE *v45; // rax
  volatile signed __int32 *v46; // rax
  volatile signed __int32 *v47; // rdx
  volatile signed __int32 *v48; // rax
  __int64 v49; // rax
  __int64 v50; // rax
  __int64 v51; // rax
  __int64 v52; // rax
  __int64 v53; // rax
  volatile signed __int32 *v54; // rax
  __int64 v55; // rax
  int v56; // [rsp+0h] [rbp-C8h]
  char *v57; // [rsp+0h] [rbp-C8h]
  int v58[2]; // [rsp+8h] [rbp-C0h]
  int v59; // [rsp+8h] [rbp-C0h]
  _DWORD *v63; // [rsp+30h] [rbp-98h] BYREF
  volatile signed __int32 *v64; // [rsp+38h] [rbp-90h] BYREF
  __int64 v65; // [rsp+40h] [rbp-88h] BYREF
  __int64 v66; // [rsp+48h] [rbp-80h] BYREF
  __int64 v67; // [rsp+50h] [rbp-78h] BYREF
  volatile signed __int32 *v68; // [rsp+58h] [rbp-70h] BYREF
  _BYTE v69[16]; // [rsp+60h] [rbp-68h] BYREF
  __int64 v70; // [rsp+70h] [rbp-58h] BYREF
  __int64 v71; // [rsp+78h] [rbp-50h]
  __int64 v72; // [rsp+80h] [rbp-48h]
  char *v73; // [rsp+88h] [rbp-40h]

  QProcess::QProcess((QProcess *)v69, a4);
  QProcessEnvironment::QProcessEnvironment((QProcessEnvironment *)&v65);
  v64 = (volatile signed __int32 *)&QArrayData::shared_null;
  v63 = &QArrayData::shared_null;
  v4 = *(_DWORD **)a1;
  if ( *(_DWORD *)(*(_QWORD *)a1 + 12LL) == *(_DWORD *)(*(_QWORD *)a1 + 8LL) )
    goto LABEL_45;
  if ( *v4 > 1u )
  {
    QList<QString>::detach_helper(a1, (unsigned int)v4[1]);
    v4 = *(_DWORD **)a1;
    v5 = (const QString *)(*(_QWORD *)a1 + 8LL * *(int *)(*(_QWORD *)a1 + 8LL) + 16);
    if ( **(_DWORD **)a1 > 1u )
    {
      QList<QString>::detach_helper(a1, (unsigned int)v4[1]);
      v4 = *(_DWORD **)a1;
    }
  }
  else
  {
    v5 = (const QString *)&v4[2 * v4[2] + 4];
  }
  *(_QWORD *)v58 = &v4[2 * v4[3] + 4];
  if ( v5 != *(const QString **)v58 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
        if ( v63[1] )
          QString::append(&v63, 32);
        if ( (unsigned int)QString::indexOf(v5, 32, 0, 1) != -1 )
          break;
        QString::append((QString *)&v63, v5);
        v5 = (const QString *)((char *)v5 + 8);
        if ( *(const QString **)v58 == v5 )
          goto LABEL_24;
      }
      v6 = *(volatile signed __int32 **)v5;
      v70 = (__int64)v6;
      if ( (unsigned int)(*v6 + 1) > 1 )
        _InterlockedAdd(v6, 1u);
      QString::insert(&v70, 0, 34);
      v68 = (volatile signed __int32 *)v70;
      if ( (unsigned int)(*(_DWORD *)v70 + 1) > 1 )
        _InterlockedAdd((volatile signed __int32 *)v70, 1u);
      v7 = v68;
      if ( *v68 > 1u )
        break;
      v8 = *((int *)v68 + 1);
      v9 = v8 + 2;
      if ( (int)v8 + 2 > (v68[2] & 0x7FFFFFFFu) )
        goto LABEL_12;
LABEL_13:
      v10 = v8 + 1;
      v11 = (_WORD *)((char *)v7 + 2 * v8 + *((_QWORD *)v7 + 2));
      *((_DWORD *)v7 + 1) = v10;
      *v11 = 34;
      *(_WORD *)((char *)v68 + 2 * *((int *)v68 + 1) + *((_QWORD *)v68 + 2)) = 0;
      QString::append((QString *)&v63, (const QString *)&v68);
      v12 = v68;
      if ( *v68 && (*v68 == -1 || (v13 = _InterlockedSub(v68, 1u), v12 = v68, v13)) )
      {
        v14 = (volatile signed __int32 *)v70;
        v15 = *(_DWORD *)v70;
        if ( *(_DWORD *)v70 )
          goto LABEL_17;
      }
      else
      {
        QArrayData::deallocate(v12, 2, 8);
        v14 = (volatile signed __int32 *)v70;
        v15 = *(_DWORD *)v70;
        if ( *(_DWORD *)v70 )
        {
LABEL_17:
          if ( v15 == -1 )
            goto LABEL_19;
          v16 = _InterlockedSub(v14, 1u);
          v14 = (volatile signed __int32 *)v70;
          if ( v16 )
            goto LABEL_19;
        }
      }
      QArrayData::deallocate(v14, 2, 8);
LABEL_19:
      v5 = (const QString *)((char *)v5 + 8);
      if ( *(const QString **)v58 == v5 )
        goto LABEL_24;
    }
    v9 = *((_DWORD *)v68 + 1) + 2;
LABEL_12:
    QString::reallocData((QString *)&v68, v9, 1);
    v7 = v68;
    v8 = *((int *)v68 + 1);
    goto LABEL_13;
  }
LABEL_24:
  QProcess::processEnvironment((QProcess *)&v67);
  v17 = v65;
  v65 = v67;
  v67 = v17;
  QProcessEnvironment::~QProcessEnvironment((QProcessEnvironment *)&v67);
  v70 = QString::fromAscii_helper((QString *)"LANG", (const char *)4, v18);
  QProcessEnvironment::remove((QProcessEnvironment *)&v65, (const QString *)&v70);
  QString::~QString(&v70);
  v68 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"C", (const char *)1, v19);
  v70 = QString::fromAscii_helper((QString *)"LANG", (const char *)4, v20);
  QProcessEnvironment::insert((QProcessEnvironment *)&v65, (const QString *)&v70, (const QString *)&v68);
  QString::~QString(&v70);
  QString::~QString(&v68);
  QProcess::setProcessEnvironment((QProcess *)v69, (const QProcessEnvironment *)&v65);
  if ( **(_DWORD **)a1 > 1u )
    QList<QString>::detach_helper(a1, *(unsigned int *)(*(_QWORD *)a1 + 4LL));
  v21 = (volatile signed __int32 **)(*(_QWORD *)a1 + 8LL * *(int *)(*(_QWORD *)a1 + 8LL) + 16);
  v68 = *v21;
  *v21 = (volatile signed __int32 *)&QArrayData::shared_null;
  if ( **(_DWORD **)a1 > 1u )
    QList<QString>::detach_helper(a1, *(unsigned int *)(*(_QWORD *)a1 + 4LL));
  v22 = (void *)(*(_QWORD *)a1 + 8LL * *(int *)(*(_QWORD *)a1 + 8LL) + 16);
  if ( **(_DWORD **)a1 > 1u )
  {
    QList<QString>::detach(a1);
    v22 = (void *)(*(_QWORD *)a1 + 8LL * *(int *)(*(_QWORD *)a1 + 8LL) + 16);
  }
  QString::~QString(v22);
  QListData::erase(a1, (void **)v22);
  v23 = v68;
  v68 = v64;
  v64 = v23;
  QString::~QString(&v68);
  v70 = 2;
  v71 = 0;
  v72 = 0;
  v73 = "default";
  QMessageLogger::debug((QMessageLogger *)&v68);
  v24 = v68;
  v25 = *((_DWORD *)v68 + 10) <= 1;
  *((_BYTE *)v68 + 32) = 0;
  if ( !v25 )
    *((_DWORD *)v24 + 18) |= 1u;
  v26 = QDebug::operator<<(&v68, "Starting command:\n");
  v27 = QDebug::operator<<(v26, v63);
  v28 = QDebug::operator<<(v27, "\n\nwith additional data:\n");
  QDebug::operator<<(v28, *a2);
  QDebug::~QDebug((QDebug *)&v68);
  QProcess::start(v69, &v64, a1, 3);
  v29 = nullptr;
  if ( (_UNKNOWN *)*a2 != &QArrayData::shared_null )
    v29 = (const QChar *)(*(_QWORD *)(*a2 + 16LL) + *a2);
  QString::toLocal8Bit_helper((QString *)&v70, v29, *(_DWORD *)(*a2 + 4LL));
  QIODevice::write((QIODevice *)v69, (const char *)(*(_QWORD *)(v70 + 16) + v70), *(int *)(v70 + 4));
  QByteArray::~QByteArray(&v70);
  QProcess::closeWriteChannel((QProcess *)v69);
  QProcess::waitForFinished((QProcess *)v69, 15000);
  if ( (unsigned int)QProcess::state((QProcess *)v69) )
  {
    v70 = 2;
    v71 = 0;
    v72 = 0;
    v73 = "default";
    QMessageLogger::critical((QMessageLogger *)&v68);
    *((_BYTE *)v68 + 32) = 0;
    v39 = QDebug::operator<<(&v68, "Executed command:\n");
    v40 = QDebug::operator<<(v39, v63);
    v41 = QDebug::operator<<(v40, "\n\nwith additional data:\n");
    v42 = QDebug::operator<<(v41, *a2);
    QDebug::operator<<(v42, "\n\nwasn't finished in reasonable amount of time");
    QDebug::~QDebug((QDebug *)&v68);
    QProcess::kill((QProcess *)v69);
LABEL_45:
    v37 = 0;
    goto LABEL_46;
  }
  v56 = QProcess::exitStatus((QProcess *)v69);
  if ( v56 )
  {
    v70 = 2;
    v71 = 0;
    v72 = 0;
    v73 = "default";
    QMessageLogger::critical((QMessageLogger *)&v68);
    *((_BYTE *)v68 + 32) = 0;
    v50 = QDebug::operator<<(&v68, "Executed command:\n");
    v51 = QDebug::operator<<(v50, v63);
    v52 = QDebug::operator<<(v51, "\n\nwith additional data:\n");
    v53 = QDebug::operator<<(v52, *a2);
    QDebug::operator<<(v53, "\n\n crashed");
    v37 = 0;
    QDebug::~QDebug((QDebug *)&v68);
    goto LABEL_46;
  }
  v59 = QProcess::exitCode((QProcess *)v69);
  if ( v59 )
  {
    v70 = 2;
    v71 = 0;
    v72 = 0;
    v73 = "default";
    QMessageLogger::critical((QMessageLogger *)&v68);
    *((_BYTE *)v68 + 32) = 0;
    v30 = QDebug::operator<<(&v68, "Executed command:\n");
    v31 = QDebug::operator<<(v30, v63);
    v32 = QDebug::operator<<(v31, "\n\nwith additional data:\n");
    v33 = QDebug::operator<<(v32, *a2);
    v57 = (char *)QDebug::operator<<(v33, "\n\nfinished with error code (");
    v34 = QProcess::exitCode((QProcess *)v69);
    QTextStream::operator<<(*(_QWORD *)v57, v34);
    if ( *(_BYTE *)(*(_QWORD *)v57 + 32LL) )
      QTextStream::operator<<(*(_QWORD *)v57, 32);
    QDebug::operator<<(v57, ")");
    QDebug::~QDebug((QDebug *)&v68);
    QProcess::readAllStandardOutput((QProcess *)&v70);
    QString::fromLocal8Bit((QString *)&v67, (const QByteArray *)&v70);
    QByteArray::~QByteArray(&v70);
    QProcess::readAllStandardError((QProcess *)&v70);
    QString::fromLocal8Bit((QString *)&v66, (const QByteArray *)&v70);
    QByteArray::~QByteArray(&v70);
    if ( *(_DWORD *)(v67 + 4) )
    {
      v70 = 2;
      v71 = 0;
      v72 = 0;
      v73 = "default";
      QMessageLogger::critical((QMessageLogger *)&v68);
      v54 = v68;
      v25 = *((_DWORD *)v68 + 10) <= 1;
      *((_BYTE *)v68 + 32) = 0;
      if ( !v25 )
        *((_DWORD *)v54 + 18) |= 1u;
      v55 = QDebug::operator<<(&v68, "stdout:\n");
      QDebug::operator<<(v55, v67);
      QDebug::~QDebug((QDebug *)&v68);
    }
    if ( *(_DWORD *)(v66 + 4) )
    {
      v70 = 2;
      v71 = 0;
      v72 = 0;
      v73 = "default";
      QMessageLogger::critical((QMessageLogger *)&v68);
      v35 = v68;
      v25 = *((_DWORD *)v68 + 10) <= 1;
      *((_BYTE *)v68 + 32) = 0;
      if ( !v25 )
        *((_DWORD *)v35 + 18) |= 1u;
      v36 = QDebug::operator<<(&v68, "stderr:\n");
      QDebug::operator<<(v36, v66);
      QDebug::~QDebug((QDebug *)&v68);
    }
    QString::~QString(&v66);
    QString::~QString(&v67);
    goto LABEL_45;
  }
  QProcess::readAllStandardOutput((QProcess *)&v68);
  if ( (unsigned __int8)QByteArray::isNull((QByteArray *)&v68) )
  {
    v46 = (volatile signed __int32 *)&QArrayData::shared_null;
  }
  else
  {
    v43 = *((_DWORD *)v68 + 1);
    v44 = (char *)v68 + *((_QWORD *)v68 + 2);
    if ( v43 )
    {
      v45 = (char *)v68 + *((_QWORD *)v68 + 2);
      do
      {
        if ( !*v45 )
          break;
        ++v56;
        ++v45;
      }
      while ( v43 != v56 );
      v59 = v56;
      if ( v56 == -1 )
        v59 = strlen(v44);
    }
    QString::fromUtf8_helper((QString *)&v70, v44, v59);
    v46 = (volatile signed __int32 *)v70;
  }
  v47 = *a3;
  *a3 = v46;
  v70 = (__int64)v47;
  QString::~QString(&v70);
  QByteArray::~QByteArray(&v68);
  v70 = 2;
  v71 = 0;
  v72 = 0;
  v73 = "default";
  QMessageLogger::debug((QMessageLogger *)&v68);
  v48 = v68;
  if ( *((int *)v68 + 10) > 1 )
    *((_DWORD *)v68 + 18) |= 1u;
  *((_BYTE *)v48 + 32) = 0;
  v49 = QDebug::operator<<(&v68, "Command finished successfully with output:\n");
  QDebug::operator<<(v49, *a3);
  v37 = 1;
  QDebug::~QDebug((QDebug *)&v68);
LABEL_46:
  QString::~QString(&v63);
  QString::~QString(&v64);
  QProcessEnvironment::~QProcessEnvironment((QProcessEnvironment *)&v65);
  QProcess::~QProcess((QProcess *)v69);
  return v37;
}
