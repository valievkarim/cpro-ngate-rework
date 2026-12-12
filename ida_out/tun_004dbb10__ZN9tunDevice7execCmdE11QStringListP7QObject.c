// EA 0x4dbb10 _ZN9tunDevice7execCmdE11QStringListP7QObject
__int64 __fastcall tunDevice::execCmd(QListData *this, QObject *a2)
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
  int v22; // eax
  __int64 v23; // rax
  __int64 v24; // rax
  _QWORD *v25; // r15
  unsigned int v26; // eax
  volatile signed __int32 *v27; // rax
  __int64 v28; // rax
  unsigned int v29; // r13d
  __int64 v31; // rax
  __int64 v32; // rax
  __int64 v33; // rax
  __int64 v34; // rax
  volatile signed __int32 *v35; // rax
  __int64 v36; // rax
  __int64 v37; // [rsp+10h] [rbp-A8h]
  _DWORD *v38; // [rsp+28h] [rbp-90h] BYREF
  volatile signed __int32 *v39; // [rsp+30h] [rbp-88h] BYREF
  __int64 v40; // [rsp+38h] [rbp-80h] BYREF
  __int64 v41; // [rsp+40h] [rbp-78h] BYREF
  volatile signed __int32 *v42; // [rsp+48h] [rbp-70h] BYREF
  _BYTE v43[16]; // [rsp+50h] [rbp-68h] BYREF
  __int64 v44; // [rsp+60h] [rbp-58h] BYREF
  __int64 v45; // [rsp+68h] [rbp-50h]
  __int64 v46; // [rsp+70h] [rbp-48h]
  char *v47; // [rsp+78h] [rbp-40h]

  QProcess::QProcess((QProcess *)v43, a2);
  v39 = (volatile signed __int32 *)&QArrayData::shared_null;
  v38 = &QArrayData::shared_null;
  v3 = *(_DWORD **)this;
  if ( *(_DWORD *)(*(_QWORD *)this + 12LL) != *(_DWORD *)(*(_QWORD *)this + 8LL) )
  {
    if ( *v3 > 1u )
    {
      QList<QString>::detach_helper(this, (unsigned int)v3[1]);
      v3 = *(_DWORD **)this;
      v4 = (const QString *)(*(_QWORD *)this + 8LL * *(int *)(*(_QWORD *)this + 8LL) + 16);
      if ( **(_DWORD **)this > 1u )
      {
        QList<QString>::detach_helper(this, (unsigned int)v3[1]);
        v3 = *(_DWORD **)this;
      }
    }
    else
    {
      v4 = (const QString *)&v3[2 * v3[2] + 4];
    }
    v37 = (__int64)&v3[2 * v3[3] + 4];
    if ( v4 != (const QString *)v37 )
    {
      while ( 1 )
      {
        while ( 1 )
        {
          if ( v38[1] )
            QString::append(&v38, 32);
          if ( (unsigned int)QString::indexOf(v4, 32, 0, 1) != -1 )
            break;
          QString::append((QString *)&v38, v4);
          v4 = (const QString *)((char *)v4 + 8);
          if ( (const QString *)v37 == v4 )
          {
LABEL_24:
            v3 = *(_DWORD **)this;
            goto LABEL_25;
          }
        }
        v5 = *(volatile signed __int32 **)v4;
        v44 = (__int64)v5;
        if ( (unsigned int)(*v5 + 1) > 1 )
          _InterlockedAdd(v5, 1u);
        QString::insert(&v44, 0, 34);
        v42 = (volatile signed __int32 *)v44;
        if ( (unsigned int)(*(_DWORD *)v44 + 1) > 1 )
          _InterlockedAdd((volatile signed __int32 *)v44, 1u);
        v6 = v42;
        if ( *v42 > 1u )
          break;
        v7 = *((int *)v42 + 1);
        v8 = v7 + 2;
        if ( (int)v7 + 2 > (v42[2] & 0x7FFFFFFFu) )
          goto LABEL_12;
LABEL_13:
        v9 = v7 + 1;
        v10 = (_WORD *)((char *)v6 + 2 * v7 + *((_QWORD *)v6 + 2));
        *((_DWORD *)v6 + 1) = v9;
        *v10 = 34;
        *(_WORD *)((char *)v42 + 2 * *((int *)v42 + 1) + *((_QWORD *)v42 + 2)) = 0;
        QString::append((QString *)&v38, (const QString *)&v42);
        v11 = v42;
        if ( *v42 && (*v42 == -1 || (v12 = _InterlockedSub(v42, 1u), v11 = v42, v12)) )
        {
          v13 = (volatile signed __int32 *)v44;
          v14 = *(_DWORD *)v44;
          if ( *(_DWORD *)v44 )
            goto LABEL_17;
        }
        else
        {
          QArrayData::deallocate(v11, 2, 8);
          v13 = (volatile signed __int32 *)v44;
          v14 = *(_DWORD *)v44;
          if ( *(_DWORD *)v44 )
          {
LABEL_17:
            if ( v14 == -1 )
              goto LABEL_19;
            v15 = _InterlockedSub(v13, 1u);
            v13 = (volatile signed __int32 *)v44;
            if ( v15 )
              goto LABEL_19;
          }
        }
        QArrayData::deallocate(v13, 2, 8);
LABEL_19:
        v4 = (const QString *)((char *)v4 + 8);
        if ( (const QString *)v37 == v4 )
          goto LABEL_24;
      }
      v8 = *((_DWORD *)v42 + 1) + 2;
LABEL_12:
      QString::reallocData((QString *)&v42, v8, 1);
      v6 = v42;
      v7 = *((int *)v42 + 1);
      goto LABEL_13;
    }
LABEL_25:
    if ( *v3 > 1u )
      QList<QString>::detach_helper(this, *(unsigned int *)(*(_QWORD *)this + 4LL));
    v16 = (__int64 *)(*(_QWORD *)this + 8LL * *(int *)(*(_QWORD *)this + 8LL) + 16);
    v44 = *v16;
    *v16 = (__int64)&QArrayData::shared_null;
    if ( **(_DWORD **)this > 1u )
      QList<QString>::detach_helper(this, *(unsigned int *)(*(_QWORD *)this + 4LL));
    v17 = (void *)(*(_QWORD *)this + 8LL * *(int *)(*(_QWORD *)this + 8LL) + 16);
    if ( **(_DWORD **)this > 1u )
    {
      QList<QString>::detach(this);
      v17 = (void *)(*(_QWORD *)this + 8LL * *(int *)(*(_QWORD *)this + 8LL) + 16);
    }
    QString::~QString(v17);
    QListData::erase(this, (void **)v17);
    v18 = v39;
    v39 = (volatile signed __int32 *)v44;
    v44 = (__int64)v18;
    QString::~QString(&v44);
    v47 = "default";
    v44 = 2;
    v45 = 0;
    v46 = 0;
    QMessageLogger::debug((QMessageLogger *)&v42);
    v19 = v42;
    v20 = *((_DWORD *)v42 + 10) <= 1;
    *((_BYTE *)v42 + 32) = 0;
    if ( !v20 )
      *((_DWORD *)v19 + 18) |= 1u;
    v21 = QDebug::operator<<(&v42, "Starting command:\n");
    QDebug::operator<<(v21, v38);
    QDebug::~QDebug((QDebug *)&v42);
    QProcess::start(v43, &v39, this, 3);
    QProcess::waitForFinished((QProcess *)v43, 15000);
    if ( (unsigned int)QProcess::state((QProcess *)v43) )
    {
      v44 = 2;
      v45 = 0;
      v46 = 0;
      v47 = "default";
      QMessageLogger::critical((QMessageLogger *)&v42);
      *((_BYTE *)v42 + 32) = 0;
      v31 = QDebug::operator<<(&v42, "Executed command:\n");
      v32 = QDebug::operator<<(v31, v38);
      QDebug::operator<<(v32, "\n\nwasn't finished in reasonable amount of time");
      QDebug::~QDebug((QDebug *)&v42);
      QProcess::kill((QProcess *)v43);
    }
    else
    {
      if ( (unsigned int)QProcess::exitStatus((QProcess *)v43) )
      {
        v44 = 2;
        v45 = 0;
        v46 = 0;
        v47 = "default";
        QMessageLogger::critical((QMessageLogger *)&v42);
        *((_BYTE *)v42 + 32) = 0;
        v33 = QDebug::operator<<(&v42, "Executed command:\n");
        v34 = QDebug::operator<<(v33, v38);
        QDebug::operator<<(v34, "\n\ncrashed");
        v29 = 0;
        QDebug::~QDebug((QDebug *)&v42);
        goto LABEL_45;
      }
      v22 = QProcess::exitCode((QProcess *)v43);
      v44 = 2;
      v45 = 0;
      v46 = 0;
      v47 = "default";
      if ( !v22 )
      {
        QMessageLogger::debug((QMessageLogger *)&v42);
        QDebug::operator<<(&v42, "Command finished successfully");
        v29 = 1;
        QDebug::~QDebug((QDebug *)&v42);
        goto LABEL_45;
      }
      QMessageLogger::critical((QMessageLogger *)&v42);
      *((_BYTE *)v42 + 32) = 0;
      v23 = QDebug::operator<<(&v42, "Executed command:\n");
      v24 = QDebug::operator<<(v23, v38);
      v25 = (_QWORD *)QDebug::operator<<(v24, "\n\nfinished with error code (");
      v26 = QProcess::exitCode((QProcess *)v43);
      QTextStream::operator<<(*v25, v26);
      if ( *(_BYTE *)(*v25 + 32LL) )
        QTextStream::operator<<(*v25, 32);
      QDebug::operator<<(v25, ")");
      QDebug::~QDebug((QDebug *)&v42);
      QProcess::readAllStandardOutput((QProcess *)&v44);
      QString::fromLocal8Bit((QString *)&v41, (const QByteArray *)&v44);
      QByteArray::~QByteArray(&v44);
      QProcess::readAllStandardError((QProcess *)&v44);
      QString::fromLocal8Bit((QString *)&v40, (const QByteArray *)&v44);
      QByteArray::~QByteArray(&v44);
      if ( *(_DWORD *)(v41 + 4) )
      {
        v44 = 2;
        v45 = 0;
        v46 = 0;
        v47 = "default";
        QMessageLogger::critical((QMessageLogger *)&v42);
        v35 = v42;
        v20 = *((_DWORD *)v42 + 10) <= 1;
        *((_BYTE *)v42 + 32) = 0;
        if ( !v20 )
          *((_DWORD *)v35 + 18) |= 1u;
        v36 = QDebug::operator<<(&v42, "stdout:\n");
        QDebug::operator<<(v36, v41);
        QDebug::~QDebug((QDebug *)&v42);
      }
      if ( *(_DWORD *)(v40 + 4) )
      {
        v44 = 2;
        v45 = 0;
        v46 = 0;
        v47 = "default";
        QMessageLogger::critical((QMessageLogger *)&v42);
        v27 = v42;
        v20 = *((_DWORD *)v42 + 10) <= 1;
        *((_BYTE *)v42 + 32) = 0;
        if ( !v20 )
          *((_DWORD *)v27 + 18) |= 1u;
        v28 = QDebug::operator<<(&v42, "stderr:\n");
        QDebug::operator<<(v28, v40);
        QDebug::~QDebug((QDebug *)&v42);
      }
      QString::~QString(&v40);
      QString::~QString(&v41);
    }
  }
  v29 = 0;
LABEL_45:
  QString::~QString(&v38);
  QString::~QString(&v39);
  QProcess::~QProcess((QProcess *)v43);
  return v29;
}
