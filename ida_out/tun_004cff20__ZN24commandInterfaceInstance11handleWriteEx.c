// EA 0x4cff20 _ZN24commandInterfaceInstance11handleWriteEx
void __fastcall commandInterfaceInstance::handleWrite(commandInterfaceInstance *this, __int64 a2)
{
  int v2; // eax
  _DWORD *v4; // rax
  __int64 v5; // rdx
  __int64 v6; // rsi
  __int64 v7; // r8
  QIODevice *v8; // rdi
  __int64 v9; // rax
  __int64 v10; // r14
  __int64 v11; // rax
  __int64 v12; // rax
  volatile signed __int32 *v13; // rax
  __int64 v14; // rax
  _QWORD *v15; // rbp
  __int64 v16; // rdx
  tunnelIOBlock *v17; // rbp
  void **v18; // r14
  int v19; // edx
  __int64 v20; // rax
  volatile signed __int32 *v21; // rdi
  signed __int32 v22; // et0
  volatile signed __int32 *v23; // rdi
  signed __int32 v24; // et0
  _DWORD *v25; // r15
  _DWORD *v26; // r14
  __int64 v27; // rax
  __int64 v28; // rdx
  _DWORD *v29; // rdi
  _DWORD *v30; // r14
  _DWORD *v31; // rbp
  __int64 v32; // rax
  __int64 v33; // rdx
  _DWORD *v34; // rdi
  __int64 v35; // rax
  __int64 v36; // rdx
  QtPrivate::RefCount *v37; // r15
  __int64 v38; // rax
  void **v39; // rdi
  signed __int64 v40; // rdx
  volatile signed __int32 *v41; // rax
  __int64 v42; // rax
  _QWORD *v43; // rbp
  volatile signed __int32 *v44; // rax
  __int64 v45; // rax
  _QWORD *v46; // rbp
  _QWORD *v47; // rbp
  volatile signed __int32 *v48; // rax
  __int64 v49; // rax
  QDebug *v50; // [rsp+0h] [rbp-88h]
  __int64 v51; // [rsp+10h] [rbp-78h] BYREF
  volatile signed __int32 *v52; // [rsp+18h] [rbp-70h] BYREF
  __int64 v53; // [rsp+20h] [rbp-68h] BYREF
  volatile signed __int32 *v54; // [rsp+28h] [rbp-60h] BYREF
  __int64 v55; // [rsp+30h] [rbp-58h] BYREF
  __int64 v56; // [rsp+38h] [rbp-50h]
  __int64 v57; // [rsp+40h] [rbp-48h]
  char *v58; // [rsp+48h] [rbp-40h]

  if ( !a2 && *(_DWORD *)(*((_QWORD *)this + 8) + 4LL) )
    return;
LABEL_3:
  v4 = *((_DWORD **)this + 9);
  v5 = (int)v4[2];
  if ( (_DWORD)v5 == v4[3] )
    return;
  while ( 1 )
  {
    v6 = *((_QWORD *)this + 8);
    if ( !*(_DWORD *)(v6 + 4) )
    {
      if ( *v4 > 1u )
      {
        v30 = &v4[2 * v5 + 4];
        v31 = (_DWORD *)QListData::detach((commandInterfaceInstance *)((char *)this + 72), v4[1]);
        v32 = *((_QWORD *)this + 9);
        v33 = 8LL * *(int *)(v32 + 8);
        v34 = (_DWORD *)(v32 + v33 + 16);
        if ( v30 != v34 && 8LL * *(int *)(v32 + 12) - v33 > 0 )
          memcpy(v34, v30, 8LL * *(int *)(v32 + 12) - v33);
        if ( *v31 && (*v31 == -1 || _InterlockedSub(v31, 1u)) )
        {
          v4 = *((_DWORD **)this + 9);
        }
        else
        {
          QListData::dispose(v31);
          v4 = *((_DWORD **)this + 9);
        }
      }
      v16 = (int)v4[2];
      v17 = *(tunnelIOBlock **)&v4[2 * v16 + 4];
      if ( *v4 > 1u )
      {
        v25 = &v4[2 * v16 + 4];
        v26 = (_DWORD *)QListData::detach((commandInterfaceInstance *)((char *)this + 72), v4[1]);
        v27 = *((_QWORD *)this + 9);
        v28 = 8LL * *(int *)(v27 + 8);
        v29 = (_DWORD *)(v27 + v28 + 16);
        if ( v25 != v29 && 8LL * *(int *)(v27 + 12) - v28 > 0 )
          memcpy(v29, v25, 8LL * *(int *)(v27 + 12) - v28);
        if ( *v26 && (*v26 == -1 || _InterlockedSub(v26, 1u)) )
        {
          v4 = *((_DWORD **)this + 9);
        }
        else
        {
          QListData::dispose(v26);
          v4 = *((_DWORD **)this + 9);
        }
      }
      v18 = (void **)&v4[2 * v4[2] + 4];
      if ( *v4 <= 1u )
        goto LABEL_21;
      v35 = QListData::detach((commandInterfaceInstance *)((char *)this + 72), v4[1]);
      v36 = *((_QWORD *)this + 9);
      v37 = (QtPrivate::RefCount *)v35;
      v38 = 8LL * *(int *)(v36 + 8);
      v39 = (void **)(v36 + v38 + 16);
      if ( v18 == v39 || (v40 = 8LL * *(int *)(v36 + 12) - v38, v40 <= 0) )
      {
        if ( (unsigned __int8)QtPrivate::RefCount::deref(v37) )
        {
LABEL_61:
          v18 = (void **)(*((_QWORD *)this + 9) + 8LL * *(int *)(*((_QWORD *)this + 9) + 8LL) + 16);
LABEL_21:
          QListData::erase((commandInterfaceInstance *)((char *)this + 72), v18);
          if ( *(_BYTE *)(Logger::globalInstance((commandInterfaceInstance *)((char *)this + 72)) + 50) )
          {
            v55 = 2;
            v56 = 0;
            v58 = "default";
            v57 = 0;
            QMessageLogger::debug((QMessageLogger *)&v51);
            v20 = v51;
            if ( *(int *)(v51 + 40) > 1 )
              *(_DWORD *)(v51 + 72) |= 1u;
            *(_BYTE *)(v20 + 32) = 0;
            v53 = QString::fromAscii_helper((QString *)"  Ix%1 ", (const char *)7, v19);
            QString::arg(&v52, &v53, this, 16, 16, 48);
            QDebug::putString(
              (QDebug *)&v51,
              (const QChar *)((char *)v52 + *((_QWORD *)v52 + 2)),
              *((unsigned int *)v52 + 1));
            if ( *(_BYTE *)(v51 + 32) )
              QTextStream::operator<<(v51, 32);
            v50 = (QDebug *)QDebug::operator<<(&v51, "+++++    SENDING    +++++\n");
            tunnelIOBlock::toString((tunnelIOBlock *)&v54);
            QDebug::putString(v50, (const QChar *)((char *)v54 + *((_QWORD *)v54 + 2)), *((unsigned int *)v54 + 1));
            if ( *(_BYTE *)(*(_QWORD *)v50 + 32LL) )
              QTextStream::operator<<(*(_QWORD *)v50, 32);
            v21 = v54;
            if ( !*v54 || *v54 != -1 && (v22 = _InterlockedSub(v54, 1u), v21 = v54, !v22) )
              QArrayData::deallocate(v21, 2, 8);
            v23 = v52;
            if ( !*v52 || *v52 != -1 && (v24 = _InterlockedSub(v52, 1u), v23 = v52, !v24) )
              QArrayData::deallocate(v23, 2, 8);
            QString::~QString(&v53);
            QDebug::~QDebug((QDebug *)&v51);
          }
          QDataStream::QDataStream(&v55, (char *)this + 64, 2);
          putIOBlockToDataStream((QDataStream *)&v55, v17);
          *((_QWORD *)this + 6) = *(int *)(*((_QWORD *)this + 8) + 4LL);
          QByteArray::insert((commandInterfaceInstance *)((char *)this + 64), 0, (const char *)this + 48, 8);
          *((_QWORD *)this + 6) += 8LL;
          *((_QWORD *)this + 7) = 0;
          if ( v17 )
            (*(void (__fastcall **)(tunnelIOBlock *))(*(_QWORD *)v17 + 8LL))(v17);
          QDataStream::~QDataStream((QDataStream *)&v55);
          v7 = *((_QWORD *)this + 6);
          if ( !v7 )
            goto LABEL_3;
          v6 = *((_QWORD *)this + 8);
          goto LABEL_6;
        }
      }
      else
      {
        memcpy(v39, v18, v40);
        if ( (unsigned __int8)QtPrivate::RefCount::deref(v37) )
          goto LABEL_61;
      }
      QListData::dispose(v37);
      goto LABEL_61;
    }
    v7 = *((_QWORD *)this + 6);
    if ( !v7 )
    {
      v2 = v4[3];
      while ( v2 != (_DWORD)v5 )
        ;
      return;
    }
LABEL_6:
    v8 = *((QIODevice **)this + 2);
    v9 = QIODevice::write(v8, (const char *)(*((_QWORD *)this + 7) + *(_QWORD *)(v6 + 16) + v6), v7);
    v10 = v9;
    if ( v9 < 0 )
      break;
    if ( !v9 )
      return;
    if ( *(_BYTE *)(Logger::globalInstance(v8) + 50) )
    {
      v55 = 2;
      v58 = "default";
      v56 = 0;
      v57 = 0;
      QMessageLogger::debug((QMessageLogger *)&v52);
      v41 = v52;
      if ( *((int *)v52 + 10) > 1 )
        *((_DWORD *)v52 + 18) |= 1u;
      *((_BYTE *)v41 + 32) = 0;
      QString::QString((QString *)&v54, "  Ix%1 ");
      QString::arg(&v53, &v54, this, 16, 16, 48);
      v42 = QDebug::operator<<(&v52, v53);
      v43 = (_QWORD *)QDebug::operator<<(v42, "Written ");
      QTextStream::operator<<(*v43, v10);
      if ( *(_BYTE *)(*v43 + 32LL) )
        QTextStream::operator<<(*v43, 32);
      QDebug::operator<<(v43, " bytes to local socket");
      QString::~QString(&v53);
      QString::~QString(&v54);
      v8 = (QIODevice *)&v52;
      QDebug::~QDebug((QDebug *)&v52);
    }
    v11 = *((_QWORD *)this + 6);
    *((_QWORD *)this + 7) += v10;
    v12 = v11 - v10;
    *((_QWORD *)this + 6) = v12;
    if ( v12 )
    {
      if ( *(_BYTE *)(Logger::globalInstance(v8) + 50) )
      {
        v55 = 2;
        v58 = "default";
        v56 = 0;
        v57 = 0;
        QMessageLogger::debug((QMessageLogger *)&v52);
        v44 = v52;
        if ( *((int *)v52 + 10) > 1 )
          *((_DWORD *)v52 + 18) |= 1u;
        *((_BYTE *)v44 + 32) = 0;
        QString::QString((QString *)&v54, "  Ix%1 ");
        QString::arg(&v53, &v54, this, 16, 16, 48);
        v45 = QDebug::operator<<(&v52, v53);
        v46 = (_QWORD *)QDebug::operator<<(v45, "Sent block part ");
        QTextStream::operator<<(*v46, *((_QWORD *)this + 7));
        if ( *(_BYTE *)(*v46 + 32LL) )
          QTextStream::operator<<(*v46, 32);
        v47 = (_QWORD *)QDebug::operator<<(v46, " bytes, still to go ");
        QTextStream::operator<<(*v47, *((_QWORD *)this + 6));
        if ( *(_BYTE *)(*v47 + 32LL) )
          QTextStream::operator<<(*v47, 32);
        QDebug::operator<<(v47, " bytes");
        QString::~QString(&v53);
        QString::~QString(&v54);
        QDebug::~QDebug((QDebug *)&v52);
      }
      return;
    }
    if ( *(_BYTE *)(Logger::globalInstance(v8) + 50) )
    {
      v55 = 2;
      v58 = "default";
      v56 = 0;
      v57 = 0;
      QMessageLogger::debug((QMessageLogger *)&v52);
      v13 = v52;
      if ( *((int *)v52 + 10) > 1 )
        *((_DWORD *)v52 + 18) |= 1u;
      *((_BYTE *)v13 + 32) = 0;
      QString::QString((QString *)&v54, "  Ix%1 ");
      QString::arg(&v53, &v54, this, 16, 16, 48);
      v14 = QDebug::operator<<(&v52, v53);
      v15 = (_QWORD *)QDebug::operator<<(v14, "Sent whole block with ");
      QTextStream::operator<<(*v15, *((_QWORD *)this + 7));
      if ( *(_BYTE *)(*v15 + 32LL) )
        QTextStream::operator<<(*v15, 32);
      QDebug::operator<<(v15, " bytes");
      QString::~QString(&v53);
      QString::~QString(&v54);
      QDebug::~QDebug((QDebug *)&v52);
    }
    QByteArray::clear((commandInterfaceInstance *)((char *)this + 64));
    v4 = *((_DWORD **)this + 9);
    v5 = (int)v4[2];
    if ( (_DWORD)v5 == v4[3] )
      return;
  }
  v55 = 2;
  v58 = "default";
  v56 = 0;
  v57 = 0;
  QMessageLogger::critical((QMessageLogger *)&v52);
  v48 = v52;
  if ( *((int *)v52 + 10) > 1 )
    *((_DWORD *)v52 + 18) |= 1u;
  *((_BYTE *)v48 + 32) = 0;
  QString::QString((QString *)&v54, "  Ix%1 ");
  QString::arg(&v53, &v54, this, 16, 16, 48);
  v49 = QDebug::operator<<(&v52, v53);
  QDebug::operator<<(v49, "Error while writing to local socket");
  QString::~QString(&v53);
  QString::~QString(&v54);
  QDebug::~QDebug((QDebug *)&v52);
}
