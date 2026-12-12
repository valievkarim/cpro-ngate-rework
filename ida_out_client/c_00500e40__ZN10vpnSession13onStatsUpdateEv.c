// EA 0x500e40 _ZN10vpnSession13onStatsUpdateEv
void __fastcall vpnSession::onStatsUpdate(__m128i *this)
{
  char *v2; // rax
  char *v3; // rdx
  char *v4; // rdi
  __int64 v5; // rax
  char *v6; // rax
  __int64 v7; // rax
  __m128i v8; // xmm0
  __int64 v9; // rbx
  __int64 v10; // rbp
  void *v11; // rdi
  signed __int32 v12; // et0
  unsigned __int64 v13; // rbx
  __m128i v14; // xmm1
  void **v15; // r8
  void *v16; // rdi
  signed __int32 v17; // et0
  __m128i v18; // xmm2
  char *v19; // rsi
  __int64 v20; // rcx
  void *ptr; // [rsp+0h] [rbp-70h] BYREF
  __m128i v22; // [rsp+8h] [rbp-68h] BYREF
  __int64 v23; // [rsp+18h] [rbp-58h]
  void *v24; // [rsp+28h] [rbp-48h] BYREF
  char *v25; // [rsp+30h] [rbp-40h]
  char *v26; // [rsp+38h] [rbp-38h]
  int v27; // [rsp+40h] [rbp-30h]

  v22 = 0;
  v24 = &QArrayData::shared_null;
  v23 = 0;
  ptr = &QListData::shared_null;
  qt_qFindChildren_helper(this, &v24, &tunnel::staticMetaObject, &ptr, 1);
  QString::~QString(&v24);
  v2 = (char *)ptr;
  v24 = ptr;
  if ( *(_DWORD *)ptr )
  {
    if ( *(_DWORD *)ptr != -1 )
    {
      _InterlockedAdd((volatile signed __int32 *)ptr, 1u);
      v2 = (char *)v24;
      v3 = (char *)v24 + 16;
      v4 = (char *)v24 + 8 * *((int *)v24 + 2) + 16;
      goto LABEL_4;
    }
  }
  else
  {
    QListData::detach((QListData *)&v24, *((_DWORD *)ptr + 1));
    v19 = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
    v2 = (char *)v24;
    v3 = (char *)v24 + 16;
    v20 = 8LL * *((int *)v24 + 2);
    v4 = (char *)v24 + v20 + 16;
    if ( v19 == v4 || 8LL * *((int *)v24 + 3) - v20 <= 0 )
      goto LABEL_4;
    memcpy(v4, v19, 8LL * *((int *)v24 + 3) - v20);
    v2 = (char *)v24;
  }
  v3 = v2 + 16;
  v4 = &v2[8 * *((int *)v2 + 2) + 16];
LABEL_4:
  v25 = v4;
  v5 = *((int *)v2 + 3);
  v27 = 1;
  v6 = &v3[8 * v5];
  v26 = v6;
  while ( v4 != v6 )
  {
    v9 = *(_QWORD *)v4;
    (*(void (__fastcall **)(_QWORD))(**(_QWORD **)v4 + 96LL))(*(_QWORD *)v4);
    v10 = v9 + 16;
    if ( (v9 & 1) == 0 )
    {
      QReadWriteLock::lockForRead((QReadWriteLock *)(v10 & 0xFFFFFFFFFFFFFFFELL));
      v10 |= 1uLL;
    }
    QReadWriteLock::unlock((QReadWriteLock *)(v10 & 0xFFFFFFFFFFFFFFFELL));
    v7 = *(_QWORD *)(v9 + 88);
    v8 = _mm_loadu_si128((const __m128i *)(v9 + 72));
    v27 = 1;
    v4 = v25 + 8;
    v23 += v7;
    v25 += 8;
    v6 = v26;
    v22 = _mm_add_epi64(v8, v22);
  }
  v11 = v24;
  if ( !*(_DWORD *)v24
    || *(_DWORD *)v24 != -1 && (v12 = _InterlockedSub((volatile signed __int32 *)v24, 1u), v11 = v24, !v12) )
  {
    QListData::dispose(v11);
    v13 = (unsigned __int64)(this + 1);
    if ( ((unsigned __int8)this & 1) != 0 )
      goto LABEL_14;
LABEL_21:
    QReadWriteLock::lockForWrite((QReadWriteLock *)(v13 & 0xFFFFFFFFFFFFFFFELL));
    v18 = _mm_load_si128(&v22);
    v13 |= 1u;
    *((_QWORD *)this + 6) = v23;
    *(this + 2) = v18;
    goto LABEL_15;
  }
  v13 = (unsigned __int64)(this + 1);
  if ( ((unsigned __int8)this & 1) == 0 )
    goto LABEL_21;
LABEL_14:
  v14 = _mm_load_si128(&v22);
  *((_QWORD *)this + 6) = v23;
  *(this + 2) = v14;
LABEL_15:
  QReadWriteLock::unlock((QReadWriteLock *)(v13 & 0xFFFFFFFFFFFFFFFELL));
  QMetaObject::activate((QMetaObject *)this, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)6, 0, v15);
  v16 = ptr;
  if ( !*(_DWORD *)ptr
    || *(_DWORD *)ptr != -1 && (v17 = _InterlockedSub((volatile signed __int32 *)ptr, 1u), v16 = ptr, !v17) )
  {
    QListData::dispose(v16);
  }
}
