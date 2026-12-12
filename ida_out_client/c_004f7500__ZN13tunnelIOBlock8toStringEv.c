// EA 0x4f7500 _ZN13tunnelIOBlock8toStringEv
tunnelIOBlock *__fastcall tunnelIOBlock::toString(tunnelIOBlock *this, __int64 a2)
{
  char v4; // al
  const char *v5; // rsi
  QMapDataBase *v6; // rdi
  QMapDataBase *v7; // r12
  char *v8; // rax
  __int64 v9; // rbx
  int v10; // edx
  int v11; // edx
  QtPrivate::RefCount *v13; // rdi
  QtPrivate::RefCount *v14; // rbx
  QMapNodeBase *v15; // rax
  QMapNodeBase *v16; // rbx
  signed __int32 v17; // et0
  volatile signed __int32 *v18; // rdi
  volatile signed __int32 *v19; // rdi
  volatile signed __int32 v20; // eax
  signed __int32 v21; // et0
  volatile signed __int32 *v22; // rdi
  volatile signed __int32 v23; // eax
  signed __int32 v24; // et0
  volatile signed __int32 *v25; // rdi
  volatile signed __int32 v26; // eax
  signed __int32 v27; // et0
  int v28; // edx
  __int64 v29; // rdi
  QMapDataBase *v30; // rdi
  __int64 v31; // rdi
  QMapDataBase *v32; // rdi
  QtPrivate::RefCount *v33; // [rsp+28h] [rbp-A0h] BYREF
  volatile signed __int32 *v34; // [rsp+30h] [rbp-98h] BYREF
  volatile signed __int32 *v35; // [rsp+38h] [rbp-90h] BYREF
  volatile signed __int32 *v36; // [rsp+40h] [rbp-88h] BYREF
  volatile signed __int32 *v37; // [rsp+48h] [rbp-80h] BYREF
  QMapDataBase *Data; // [rsp+50h] [rbp-78h] BYREF
  __m128i v39; // [rsp+58h] [rbp-70h]
  QMapDataBase *v40; // [rsp+70h] [rbp-58h] BYREF
  __m128i v41; // [rsp+78h] [rbp-50h]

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
  QString::fromUtf8_helper((QString *)&v37, "Type -> ", 8);
  QString::append((QString *)&v37, (const QString *)&Data);
  v36 = v37;
  if ( (unsigned int)(*v37 + 1) > 1 )
    _InterlockedAdd(v37, 1u);
  QString::fromUtf8_helper((QString *)&v40, "\n", 1);
  QString::append((QString *)&v36, (const QString *)&v40);
  QString::~QString(&v40);
  QString::append(this, (const QString *)&v36);
  QString::~QString(&v36);
  QString::~QString(&v37);
  QString::~QString(&Data);
  if ( *(_DWORD *)(*(_QWORD *)(a2 + 16) + 4LL) )
  {
    v5 = "Parameters:\n";
    QString::append(this, "Parameters:\n");
    v6 = *(QMapDataBase **)(a2 + 16);
    if ( (unsigned __int8)QtPrivate::RefCount::ref(v6) )
    {
      v7 = *(QMapDataBase **)(a2 + 16);
      Data = v7;
    }
    else
    {
      Data = (QMapDataBase *)QMapDataBase::createData(v6);
      v7 = Data;
      v31 = *(_QWORD *)(*(_QWORD *)(a2 + 16) + 16LL);
      if ( v31 )
      {
        v5 = (const char *)Data;
        *((_QWORD *)v7 + 2) = QMapNode<QString,QVariant>::copy(v31, Data);
        v32 = Data;
        **((_QWORD **)Data + 2) = ((unsigned __int64)Data + 8) | **((_QWORD **)Data + 2) & 3LL;
        QMapDataBase::recalcMostLeftNode(v32);
        v7 = Data;
      }
    }
    v8 = (char *)v7 + 8;
    if ( *((_QWORD *)v7 + 2) )
    {
      v9 = *((_QWORD *)v7 + 4);
      v39 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v9, (__m128i)(unsigned __int64)v8);
      if ( (char *)v9 != v8 )
      {
        while ( 1 )
        {
          v39 = _mm_unpacklo_epi64(
                  (__m128i)(unsigned __int64)QMapNodeBase::nextNode((QMapNodeBase *)v9),
                  (__m128i)(unsigned __int64)v9);
          if ( (unsigned int)QVariant::type((QVariant *)(v9 + 32)) != 8 )
          {
            if ( (unsigned int)QVariant::type((QVariant *)(v39.m128i_i64[1] + 32)) == 12 )
            {
              QVariant::toByteArray((QVariant *)&v34);
              v37 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"%1:\n%2\n", (const char *)7, v11);
              QString::arg(&v36, &v37, v39.m128i_i64[1] + 24, 0, 32);
              hexDump((QByteArray *)&v40);
              QString::arg(&v35, &v36, &v40, 0, 32);
              v5 = (const char *)&v35;
              QString::append(this, (const QString *)&v35);
              QString::~QString(&v35);
              QString::~QString(&v40);
              QString::~QString(&v36);
              QString::~QString(&v37);
              QByteArray::~QByteArray(&v34);
            }
            else
            {
              v37 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"%1: %2\n", (const char *)7, v10);
              QString::arg(&v36, &v37, v39.m128i_i64[1] + 24, 0, 32);
              QVariant::toString((QVariant *)&v40);
              QString::arg(&v35, &v36, &v40, 0, 32);
              v5 = (const char *)&v35;
              QString::append(this, (const QString *)&v35);
              QString::~QString(&v35);
              QString::~QString(&v40);
              QString::~QString(&v36);
              QString::~QString(&v37);
            }
            goto LABEL_14;
          }
          QVariant::toMap((QVariant *)&v33);
          QString::QString((QString *)&v40, "%1:");
          QString::arg(&v37, &v40, v39.m128i_i64[1] + 24, 0, 32);
          QString::append(this, (const QString *)&v37);
          QString::~QString(&v37);
          QString::~QString(&v40);
          v13 = v33;
          if ( (unsigned __int8)QtPrivate::RefCount::ref(v33) )
          {
            v14 = v33;
            v40 = v33;
          }
          else
          {
            v40 = (QMapDataBase *)QMapDataBase::createData(v13);
            v14 = v40;
            v29 = *((_QWORD *)v33 + 2);
            if ( v29 )
            {
              *((_QWORD *)v14 + 2) = QMapNode<QString,QVariant>::copy(v29, v40);
              v30 = v40;
              **((_QWORD **)v40 + 2) = ((unsigned __int64)v40 + 8) | **((_QWORD **)v40 + 2) & 3LL;
              QMapDataBase::recalcMostLeftNode(v30);
              v14 = v40;
            }
          }
          v15 = (QtPrivate::RefCount *)((char *)v14 + 8);
          if ( *((_QWORD *)v14 + 2) )
            break;
          v41 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v15, (__m128i)(unsigned __int64)v15);
LABEL_44:
          v5 = "\n";
          QString::append(this, "\n");
          QMap<QString,QVariant>::~QMap(&v40, "\n");
          QMap<QString,QVariant>::~QMap(&v33, "\n");
LABEL_14:
          v9 = v39.m128i_i64[0];
          if ( (QMapDataBase *)v39.m128i_i64[0] == (QMapDataBase *)((char *)Data + 8) )
            goto LABEL_19;
        }
        v16 = *((QMapNodeBase **)v14 + 4);
        v41 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v16, (__m128i)(unsigned __int64)v15);
        if ( v16 == v15 )
          goto LABEL_44;
        while ( 1 )
        {
          v41 = _mm_unpacklo_epi64(
                  (__m128i)(unsigned __int64)QMapNodeBase::nextNode(v16),
                  (__m128i)(unsigned __int64)v16);
          v36 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)" %1=%2;", (const char *)7, v28);
          QString::arg(&v35, &v36, v41.m128i_i64[1] + 24, 0, 32);
          QVariant::toString((QVariant *)&v37);
          QString::arg(&v34, &v35, &v37, 0, 32);
          QString::append(this, (const QString *)&v34);
          v18 = v34;
          if ( *v34 && (*v34 == -1 || (v17 = _InterlockedSub(v34, 1u), v18 = v34, v17)) )
          {
            v19 = v37;
            v20 = *v37;
            if ( !*v37 )
              goto LABEL_40;
          }
          else
          {
            QArrayData::deallocate(v18, 2, 8);
            v19 = v37;
            v20 = *v37;
            if ( !*v37 )
              goto LABEL_40;
          }
          if ( v20 != -1 )
          {
            v21 = _InterlockedSub(v19, 1u);
            v19 = v37;
            if ( !v21 )
            {
LABEL_40:
              QArrayData::deallocate(v19, 2, 8);
              v22 = v35;
              v23 = *v35;
              if ( !*v35 )
                goto LABEL_41;
              goto LABEL_32;
            }
          }
          v22 = v35;
          v23 = *v35;
          if ( !*v35 )
            goto LABEL_41;
LABEL_32:
          if ( v23 == -1 || (v24 = _InterlockedSub(v22, 1u), v22 = v35, v24) )
          {
            v25 = v36;
            v26 = *v36;
            if ( *v36 )
              goto LABEL_35;
            goto LABEL_42;
          }
LABEL_41:
          QArrayData::deallocate(v22, 2, 8);
          v25 = v36;
          v26 = *v36;
          if ( *v36 )
          {
LABEL_35:
            if ( v26 == -1 )
              goto LABEL_37;
            v27 = _InterlockedSub(v25, 1u);
            v25 = v36;
            if ( v27 )
              goto LABEL_37;
          }
LABEL_42:
          QArrayData::deallocate(v25, 2, 8);
LABEL_37:
          v16 = (QMapNodeBase *)v41.m128i_i64[0];
          if ( (QMapDataBase *)v41.m128i_i64[0] == (QMapDataBase *)((char *)v40 + 8) )
            goto LABEL_44;
        }
      }
    }
    else
    {
      v39 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)v8, (__m128i)(unsigned __int64)v8);
    }
LABEL_19:
    QMap<QString,QVariant>::~QMap(&Data, v5);
  }
  QString::append(this, "+++++++++++++++++++++++++\n");
  return this;
}
