// EA 0x4da860 _ZN9tunDevice13getConfigInfoEv
tunDevice *__fastcall tunDevice::getConfigInfo(tunDevice *this, __int64 a2, int a3)
{
  int v5; // edx
  __int64 v6; // r15
  __int64 v7; // rdx
  _DWORD *v8; // rax
  __m128 v9; // xmm0
  __int64 v10; // rsi
  __int64 v11; // r9
  const QHostAddress **v12; // rcx
  __int64 v13; // rdx
  volatile signed __int32 *v14; // rdx
  volatile signed __int32 *v15; // rax
  volatile signed __int32 *v16; // rdi
  signed __int32 v17; // et0
  volatile signed __int32 *v18; // rdi
  int v19; // eax
  signed __int32 v20; // et0
  volatile signed __int32 *v21; // rdi
  volatile signed __int32 v22; // eax
  signed __int32 v23; // et0
  volatile signed __int32 *v24; // rdi
  int v25; // eax
  signed __int32 v26; // et0
  _DWORD *v27; // rax
  const QHostAddress **v28; // rax
  __int64 v29; // rdx
  __int64 v30; // rdx
  signed __int32 v31; // et0
  volatile signed __int32 *v32; // rdi
  volatile signed __int32 *v33; // rdi
  int v34; // eax
  signed __int32 v35; // et0
  bool v36; // zf
  int v37; // edx
  volatile signed __int32 *v38; // rdi
  signed __int32 v39; // et0
  QHostAddress *v41; // [rsp+0h] [rbp-D8h] BYREF
  QString *v42; // [rsp+8h] [rbp-D0h]
  __int64 *v43; // [rsp+10h] [rbp-C8h]
  __int64 v44; // [rsp+18h] [rbp-C0h]
  volatile signed __int32 *v45; // [rsp+20h] [rbp-B8h] BYREF
  __int64 v46; // [rsp+28h] [rbp-B0h]
  __int64 v47; // [rsp+30h] [rbp-A8h] BYREF
  volatile signed __int32 *v48; // [rsp+38h] [rbp-A0h] BYREF
  __m128 v49; // [rsp+40h] [rbp-98h] BYREF
  __int64 v50; // [rsp+50h] [rbp-88h]
  volatile signed __int32 *v51[4]; // [rsp+60h] [rbp-78h] BYREF
  __int64 v52; // [rsp+80h] [rbp-58h] BYREF
  const QHostAddress **v53; // [rsp+88h] [rbp-50h]
  __int64 v54; // [rsp+90h] [rbp-48h]
  int v55; // [rsp+98h] [rbp-40h]

  *(_QWORD *)this = &QArrayData::shared_null;
  v51[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"Local IP: %1\n", (const char *)0xD, a3);
  v41 = (QHostAddress *)&v52;
  QHostAddress::toString((QHostAddress *)&v52);
  QString::arg(&v49, v51, &v52, 0, 32);
  QString::append(this, (const QString *)&v49);
  QString::~QString(&v49);
  QString::~QString(&v52);
  QString::~QString(v51);
  v51[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"Remote IP: %1\n", (const char *)0xE, v5);
  QHostAddress::toString((QHostAddress *)&v52);
  QString::arg(&v49, v51, &v52, 0, 32);
  QString::append(this, (const QString *)&v49);
  v6 = 0;
  QString::~QString(&v49);
  QString::~QString(&v52);
  QString::~QString(v51);
  v7 = *(_QWORD *)(a2 + 2232);
  v44 = a2 + 2232;
  if ( *(_DWORD *)(v7 + 12) - *(_DWORD *)(v7 + 8) > 0 )
  {
    do
    {
      v46 = QString::fromAscii_helper((QString *)"Remote resource: %1/%2\n", (const char *)0x17, v7);
      v27 = *(_DWORD **)(a2 + 2232);
      if ( *v27 > 1u )
        QList<tunRoute>::detach_helper(v44, (unsigned int)v27[1]);
      v43 = &v47;
      QHostAddress::toString((QHostAddress *)&v47);
      v8 = *(_DWORD **)(a2 + 2232);
      if ( *v8 > 1u )
        QList<tunRoute>::detach_helper(v44, (unsigned int)v8[1]);
      QHostAddress::toString((QHostAddress *)&v48);
      v9 = _mm_loadh_ps((const double *)&v41);
      v10 = *(int *)(v46 + 4);
      v11 = *(_QWORD *)(v46 + 16) + v46;
      v12 = (const QHostAddress **)*(int *)(v47 + 4);
      v13 = *(_QWORD *)(v47 + 16) + v47;
      LOBYTE(v52) = 2;
      v54 = v13;
      v53 = v12;
      v14 = (volatile signed __int32 *)*((int *)v48 + 1);
      v15 = (volatile signed __int32 *)((char *)v48 + *((_QWORD *)v48 + 2));
      LOBYTE(v51[0]) = 2;
      v51[2] = v15;
      v51[1] = v14;
      v50 = 0;
      v42 = (QString *)&v45;
      v49 = v9;
      QtPrivate::argToQString(&v45, v10, v11, 2, &v49);
      QString::append(this, v42);
      v16 = v45;
      if ( *v45 && (*v45 == -1 || (v17 = _InterlockedSub(v45, 1u), v16 = v45, v17)) )
      {
        v18 = v48;
        v19 = *v48;
        if ( !*v48 )
          goto LABEL_21;
      }
      else
      {
        QArrayData::deallocate(v16, 2, 8);
        v18 = v48;
        v19 = *v48;
        if ( !*v48 )
          goto LABEL_21;
      }
      if ( v19 != -1 )
      {
        v20 = _InterlockedSub(v18, 1u);
        v18 = v48;
        if ( !v20 )
        {
LABEL_21:
          QArrayData::deallocate(v18, 2, 8);
          v21 = (volatile signed __int32 *)v47;
          v22 = *(_DWORD *)v47;
          if ( !*(_DWORD *)v47 )
            goto LABEL_22;
          goto LABEL_12;
        }
      }
      v21 = (volatile signed __int32 *)v47;
      v22 = *(_DWORD *)v47;
      if ( !*(_DWORD *)v47 )
        goto LABEL_22;
LABEL_12:
      if ( v22 == -1 || (v23 = _InterlockedSub(v21, 1u), v21 = (volatile signed __int32 *)v47, v23) )
      {
        v24 = (volatile signed __int32 *)v46;
        v25 = *(_DWORD *)v46;
        if ( *(_DWORD *)v46 )
          goto LABEL_15;
        goto LABEL_23;
      }
LABEL_22:
      QArrayData::deallocate(v21, 2, 8);
      v24 = (volatile signed __int32 *)v46;
      v25 = *(_DWORD *)v46;
      if ( *(_DWORD *)v46 )
      {
LABEL_15:
        if ( v25 == -1 )
          goto LABEL_17;
        v26 = _InterlockedSub(v24, 1u);
        v24 = (volatile signed __int32 *)v46;
        if ( v26 )
          goto LABEL_17;
      }
LABEL_23:
      QArrayData::deallocate(v24, 2, 8);
LABEL_17:
      v7 = *(_QWORD *)(a2 + 2232);
      ++v6;
    }
    while ( *(_DWORD *)(v7 + 12) - *(_DWORD *)(v7 + 8) > (int)v6 );
  }
  QList<QHostAddress>::QList(v41, a2 + 2248);
  v28 = (const QHostAddress **)(v52 + 16 + 8LL * *(int *)(v52 + 8));
  v53 = v28;
  v29 = *(int *)(v52 + 12);
  v55 = 1;
  v30 = v52 + 16 + 8 * v29;
  v54 = v30;
  while ( (const QHostAddress **)v30 != v28 )
  {
    QHostAddress::QHostAddress((QHostAddress *)&v47, *v28);
    if ( v55 )
    {
      v49.m128_u64[0] = QString::fromAscii_helper((QString *)"DNS: %1\n", (const char *)8, v37);
      QHostAddress::toString((QHostAddress *)v51);
      QString::arg(&v48, &v49, v51, 0, 32);
      QString::append(this, (const QString *)&v48);
      v38 = v48;
      if ( !*v48 || *v48 != -1 && (v39 = _InterlockedSub(v48, 1u), v38 = v48, !v39) )
        QArrayData::deallocate(v38, 2, 8);
      v32 = v51[0];
      if ( *v51[0] && (*v51[0] == -1 || (v31 = _InterlockedSub(v51[0], 1u), v32 = v51[0], v31)) )
      {
        v33 = (volatile signed __int32 *)v49.m128_u64[0];
        v34 = *(_DWORD *)v49.m128_u64[0];
        if ( *(_DWORD *)v49.m128_u64[0] )
        {
LABEL_28:
          if ( v34 == -1 )
            goto LABEL_30;
          v35 = _InterlockedSub(v33, 1u);
          v33 = (volatile signed __int32 *)v49.m128_u64[0];
          if ( v35 )
            goto LABEL_30;
        }
      }
      else
      {
        QArrayData::deallocate(v32, 2, 8);
        v33 = (volatile signed __int32 *)v49.m128_u64[0];
        v34 = *(_DWORD *)v49.m128_u64[0];
        if ( *(_DWORD *)v49.m128_u64[0] )
          goto LABEL_28;
      }
      QArrayData::deallocate(v33, 2, 8);
LABEL_30:
      v55 = 0;
    }
    QHostAddress::~QHostAddress((QHostAddress *)&v47);
    v28 = v53 + 1;
    v36 = v55 == 1;
    v55 ^= 1u;
    ++v53;
    if ( v36 )
      break;
    v30 = v54;
  }
  QList<QHostAddress>::~QList(v41);
  return this;
}
