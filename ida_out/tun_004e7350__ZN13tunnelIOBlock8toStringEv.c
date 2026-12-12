// EA 0x4e7350 _ZN13tunnelIOBlock8toStringEv
tunnelIOBlock *__fastcall tunnelIOBlock::toString(tunnelIOBlock *this, __int64 a2)
{
  char v4; // al
  __int64 v5; // rsi
  QMapDataBase *v6; // rdi
  signed __int32 v7; // et0
  QMapDataBase *v8; // rdi
  QMapDataBase *v9; // r12
  char *v10; // rax
  __int64 v11; // rbx
  volatile signed __int32 *v12; // rdi
  signed __int32 v13; // et0
  QMapDataBase *v14; // rdi
  signed __int32 v15; // et0
  volatile signed __int32 *v16; // rdi
  signed __int32 v17; // et0
  volatile signed __int32 *v18; // rdi
  signed __int32 v19; // et0
  int v20; // edx
  int v21; // edx
  int v23; // edx
  QtPrivate::RefCount *v24; // rdi
  QtPrivate::RefCount *v25; // rbx
  QMapNodeBase *v26; // rax
  QMapNodeBase *v27; // rbx
  signed __int32 v28; // et0
  volatile signed __int32 *v29; // rdi
  volatile signed __int32 *v30; // rdi
  volatile signed __int32 v31; // eax
  signed __int32 v32; // et0
  volatile signed __int32 *v33; // rdi
  volatile signed __int32 v34; // eax
  signed __int32 v35; // et0
  volatile signed __int32 *v36; // rdi
  volatile signed __int32 v37; // eax
  signed __int32 v38; // et0
  int v39; // edx
  volatile signed __int32 *v40; // rdi
  signed __int32 v41; // et0
  __int64 v42; // rdi
  QMapDataBase *v43; // rdi
  __int64 v44; // rdi
  QMapDataBase *v45; // rdi
  QtPrivate::RefCount *v46; // [rsp+28h] [rbp-A0h] BYREF
  volatile signed __int32 *v47; // [rsp+30h] [rbp-98h] BYREF
  volatile signed __int32 *v48; // [rsp+38h] [rbp-90h] BYREF
  volatile signed __int32 *v49; // [rsp+40h] [rbp-88h] BYREF
  volatile signed __int32 *v50; // [rsp+48h] [rbp-80h] BYREF
  QMapDataBase *Data; // [rsp+50h] [rbp-78h] BYREF
  __m128i v52; // [rsp+58h] [rbp-70h]
  QMapDataBase *v53; // [rsp+70h] [rbp-58h] BYREF
  __m128i v54; // [rsp+78h] [rbp-50h]

  *(_QWORD *)this = &QArrayData::shared_null;
  v4 = *(_BYTE *)(a2 + 8);
  switch ( v4 )
  {
    case 1:
      QString::append(this, "+++  Tunnel response  +++\n");
      break;
    case 2:
      QString::append(this, "+++   Tunnel packet   +++\n");
      break;
    case 0:
      QString::append(this, "+++  Tunnel command   +++\n");
      break;
  }
  (*(void (__fastcall **)(QMapDataBase **, __int64))(*(_QWORD *)a2 + 16LL))(&Data, a2);
  QString::fromUtf8_helper((QString *)&v50, "Type -> ", 8);
  QString::append((QString *)&v50, (const QString *)&Data);
  v49 = v50;
  if ( (unsigned int)(*v50 + 1) > 1 )
    _InterlockedAdd(v50, 1u);
  QString::fromUtf8_helper((QString *)&v53, "\n", 1);
  QString::append((QString *)&v49, (const QString *)&v53);
  QString::~QString(&v53);
  QString::append(this, (const QString *)&v49);
  QString::~QString(&v49);
  QString::~QString(&v50);
  QString::~QString(&Data);
  if ( *(_DWORD *)(*(_QWORD *)(a2 + 16) + 4LL) )
  {
    QString::fromUtf8_helper((QString *)&v53, "Parameters:\n", 12);
    v5 = (__int64)&v53;
    QString::append(this, (const QString *)&v53);
    v6 = v53;
    if ( !*(_DWORD *)v53
      || *(_DWORD *)v53 != -1 && (v7 = _InterlockedSub((volatile signed __int32 *)v53, 1u), v6 = v53, !v7) )
    {
      v5 = 2;
      QArrayData::deallocate(v6, 2, 8);
    }
    v8 = *(QMapDataBase **)(a2 + 16);
    if ( (unsigned __int8)QtPrivate::RefCount::ref(v8) )
    {
      v9 = *(QMapDataBase **)(a2 + 16);
      Data = v9;
    }
    else
    {
      Data = (QMapDataBase *)QMapDataBase::createData(v8);
      v9 = Data;
      v44 = *(_QWORD *)(*(_QWORD *)(a2 + 16) + 16LL);
      if ( v44 )
      {
        v5 = (__int64)Data;
        *((_QWORD *)v9 + 2) = QMapNode<QString,QVariant>::copy(v44, Data);
        v45 = Data;
        **((_QWORD **)Data + 2) = ((unsigned __int64)Data + 8) | **((_QWORD **)Data + 2) & 3LL;
        QMapDataBase::recalcMostLeftNode(v45);
        v9 = Data;
      }
    }
    v10 = (char *)v9 + 8;
    if ( *((_QWORD *)v9 + 2) )
    {
      v11 = *((_QWORD *)v9 + 4);
      v52 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v11, (__m128i)(unsigned __int64)v10);
      if ( (char *)v11 != v10 )
      {
        while ( 1 )
        {
          v52 = _mm_unpacklo_epi64(
                  (__m128i)(unsigned __int64)QMapNodeBase::nextNode((QMapNodeBase *)v11),
                  (__m128i)(unsigned __int64)v11);
          if ( (unsigned int)QVariant::type((QVariant *)(v11 + 32)) == 8 )
            break;
          if ( (unsigned int)QVariant::type((QVariant *)(v52.m128i_i64[1] + 32)) == 12 )
          {
            QVariant::toByteArray((QVariant *)&v47);
            v50 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"%1:\n%2\n", (const char *)7, v21);
            QString::arg(&v49, &v50, v52.m128i_i64[1] + 24, 0, 32);
            hexDump((QByteArray *)&v53);
            QString::arg(&v48, &v49, &v53, 0, 32);
            v5 = (__int64)&v48;
            QString::append(this, (const QString *)&v48);
            QString::~QString(&v48);
            QString::~QString(&v53);
            QString::~QString(&v49);
            QString::~QString(&v50);
            QByteArray::~QByteArray(&v47);
          }
          else
          {
            v50 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"%1: %2\n", (const char *)7, v20);
            QString::arg(&v49, &v50, v52.m128i_i64[1] + 24, 0, 32);
            QVariant::toString((QVariant *)&v53);
            QString::arg(&v48, &v49, &v53, 0, 32);
            v5 = (__int64)&v48;
            QString::append(this, (const QString *)&v48);
            v12 = v48;
            if ( !*v48 || *v48 != -1 && (v13 = _InterlockedSub(v48, 1u), v12 = v48, !v13) )
            {
              v5 = 2;
              QArrayData::deallocate(v12, 2, 8);
            }
            v14 = v53;
            if ( !*(_DWORD *)v53
              || *(_DWORD *)v53 != -1 && (v15 = _InterlockedSub((volatile signed __int32 *)v53, 1u), v14 = v53, !v15) )
            {
              v5 = 2;
              QArrayData::deallocate(v14, 2, 8);
            }
            v16 = v49;
            if ( !*v49 || *v49 != -1 && (v17 = _InterlockedSub(v49, 1u), v16 = v49, !v17) )
            {
              v5 = 2;
              QArrayData::deallocate(v16, 2, 8);
            }
            v18 = v50;
            if ( !*v50 || *v50 != -1 && (v19 = _InterlockedSub(v50, 1u), v18 = v50, !v19) )
            {
              v5 = 2;
              QArrayData::deallocate(v18, 2, 8);
            }
          }
LABEL_29:
          v11 = v52.m128i_i64[0];
          if ( (QMapDataBase *)v52.m128i_i64[0] == (QMapDataBase *)((char *)Data + 8) )
            goto LABEL_34;
        }
        QVariant::toMap((QVariant *)&v46);
        v53 = (QMapDataBase *)QString::fromAscii_helper((QString *)"%1:", (const char *)3, v23);
        QString::arg(&v50, &v53, v52.m128i_i64[1] + 24, 0, 32);
        QString::append(this, (const QString *)&v50);
        QString::~QString(&v50);
        QString::~QString(&v53);
        v24 = v46;
        if ( (unsigned __int8)QtPrivate::RefCount::ref(v46) )
        {
          v25 = v46;
          v53 = v46;
        }
        else
        {
          v53 = (QMapDataBase *)QMapDataBase::createData(v24);
          v25 = v53;
          v42 = *((_QWORD *)v46 + 2);
          if ( v42 )
          {
            *((_QWORD *)v25 + 2) = QMapNode<QString,QVariant>::copy(v42, v53);
            v43 = v53;
            **((_QWORD **)v53 + 2) = ((unsigned __int64)v53 + 8) | **((_QWORD **)v53 + 2) & 3LL;
            QMapDataBase::recalcMostLeftNode(v43);
            v25 = v53;
          }
        }
        v26 = (QtPrivate::RefCount *)((char *)v25 + 8);
        if ( !*((_QWORD *)v25 + 2) )
        {
          v54 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v26, (__m128i)(unsigned __int64)v26);
          goto LABEL_63;
        }
        v27 = *((QMapNodeBase **)v25 + 4);
        v54 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v27, (__m128i)(unsigned __int64)v26);
        if ( v27 == v26 )
        {
LABEL_63:
          QString::fromUtf8_helper((QString *)&v50, "\n", 1);
          v5 = (__int64)&v50;
          QString::append(this, (const QString *)&v50);
          v40 = v50;
          if ( !*v50 || *v50 != -1 && (v41 = _InterlockedSub(v50, 1u), v40 = v50, !v41) )
          {
            v5 = 2;
            QArrayData::deallocate(v40, 2, 8);
          }
          QMap<QString,QVariant>::~QMap(&v53, v5);
          QMap<QString,QVariant>::~QMap(&v46, v5);
          goto LABEL_29;
        }
        while ( 1 )
        {
          v54 = _mm_unpacklo_epi64(
                  (__m128i)(unsigned __int64)QMapNodeBase::nextNode(v27),
                  (__m128i)(unsigned __int64)v27);
          v49 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)" %1=%2;", (const char *)7, v39);
          QString::arg(&v48, &v49, v54.m128i_i64[1] + 24, 0, 32);
          QVariant::toString((QVariant *)&v50);
          QString::arg(&v47, &v48, &v50, 0, 32);
          QString::append(this, (const QString *)&v47);
          v29 = v47;
          if ( *v47 && (*v47 == -1 || (v28 = _InterlockedSub(v47, 1u), v29 = v47, v28)) )
          {
            v30 = v50;
            v31 = *v50;
            if ( !*v50 )
              goto LABEL_59;
          }
          else
          {
            QArrayData::deallocate(v29, 2, 8);
            v30 = v50;
            v31 = *v50;
            if ( !*v50 )
              goto LABEL_59;
          }
          if ( v31 != -1 )
          {
            v32 = _InterlockedSub(v30, 1u);
            v30 = v50;
            if ( !v32 )
            {
LABEL_59:
              QArrayData::deallocate(v30, 2, 8);
              v33 = v48;
              v34 = *v48;
              if ( !*v48 )
                goto LABEL_60;
              goto LABEL_51;
            }
          }
          v33 = v48;
          v34 = *v48;
          if ( !*v48 )
            goto LABEL_60;
LABEL_51:
          if ( v34 == -1 || (v35 = _InterlockedSub(v33, 1u), v33 = v48, v35) )
          {
            v36 = v49;
            v37 = *v49;
            if ( *v49 )
              goto LABEL_54;
            goto LABEL_61;
          }
LABEL_60:
          QArrayData::deallocate(v33, 2, 8);
          v36 = v49;
          v37 = *v49;
          if ( *v49 )
          {
LABEL_54:
            if ( v37 == -1 )
              goto LABEL_56;
            v38 = _InterlockedSub(v36, 1u);
            v36 = v49;
            if ( v38 )
              goto LABEL_56;
          }
LABEL_61:
          QArrayData::deallocate(v36, 2, 8);
LABEL_56:
          v27 = (QMapNodeBase *)v54.m128i_i64[0];
          if ( (QMapDataBase *)v54.m128i_i64[0] == (QMapDataBase *)((char *)v53 + 8) )
            goto LABEL_63;
        }
      }
    }
    else
    {
      v52 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v10, (__m128i)(unsigned __int64)v10);
    }
LABEL_34:
    QMap<QString,QVariant>::~QMap(&Data, v5);
  }
  QString::fromUtf8_helper((QString *)&v53, "+++++++++++++++++++++++++\n", 26);
  QString::append(this, (const QString *)&v53);
  QString::~QString(&v53);
  return this;
}
