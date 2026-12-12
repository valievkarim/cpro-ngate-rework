// EA 0x50fdc0 _ZN13dynamicTunnel20onReceivedPongFromWSEyRK10QByteArray
unsigned __int64 __fastcall dynamicTunnel::onReceivedPongFromWS(
        dynamicTunnel *this,
        unsigned __int64 a2,
        const QByteArray *a3)
{
  QListData *v3; // r12
  _DWORD *v5; // rax
  _DWORD *v6; // rax
  _DWORD *v7; // rax
  __int64 v8; // rdx
  __int64 v9; // r13
  _DWORD *v10; // r14
  unsigned __int64 result; // rax
  double v12; // xmm0_8
  _DWORD *v13; // r14
  __int64 v14; // rax
  __int64 v15; // rdx
  QtPrivate::RefCount *v16; // r15
  __int64 v17; // rax
  _DWORD *v18; // rdi
  signed __int64 v19; // rdx
  _DWORD *v20; // r14
  __int64 v21; // rax
  __int64 v22; // rdx
  QtPrivate::RefCount *v23; // r13
  __int64 v24; // rax
  _DWORD *v25; // rdi
  signed __int64 v26; // rdx
  _DWORD *v27; // r14
  __int64 v28; // rax
  __int64 v29; // rdx
  QtPrivate::RefCount *v30; // r13
  __int64 v31; // rax
  _DWORD *v32; // rdi
  signed __int64 v33; // rdx
  __int64 v34; // rax
  __int64 v35; // rdx
  void *v36; // r15
  __int64 v37; // rax
  _DWORD *v38; // rdi
  signed __int64 v39; // rdx

  v3 = (dynamicTunnel *)((char *)this + 280);
  v5 = *((_DWORD **)this + 35);
  if ( *v5 > 1u )
  {
    v27 = &v5[2 * v5[2] + 4];
    v28 = QListData::detach((dynamicTunnel *)((char *)this + 280), v5[1]);
    v29 = *((_QWORD *)this + 35);
    v30 = (QtPrivate::RefCount *)v28;
    v31 = 8LL * *(int *)(v29 + 8);
    v32 = (_DWORD *)(v29 + v31 + 16);
    if ( v27 == v32 || (v33 = 8LL * *(int *)(v29 + 12) - v31, v33 <= 0) )
    {
      if ( (unsigned __int8)QtPrivate::RefCount::deref(v30) )
        goto LABEL_2;
    }
    else
    {
      memcpy(v32, v27, v33);
      if ( (unsigned __int8)QtPrivate::RefCount::deref(v30) )
        goto LABEL_2;
    }
    QListData::dispose(v30);
  }
LABEL_2:
  QTimer::stop(*(QTimer **)(*((_QWORD *)this + 35) + 8LL * *(int *)(*((_QWORD *)this + 35) + 8LL) + 16));
  v6 = *((_DWORD **)this + 35);
  if ( *v6 <= 1u )
    goto LABEL_3;
  v20 = &v6[2 * v6[2] + 4];
  v21 = QListData::detach(v3, v6[1]);
  v22 = *((_QWORD *)this + 35);
  v23 = (QtPrivate::RefCount *)v21;
  v24 = 8LL * *(int *)(v22 + 8);
  v25 = (_DWORD *)(v22 + v24 + 16);
  if ( v20 == v25 || (v26 = 8LL * *(int *)(v22 + 12) - v24, v26 <= 0) )
  {
    if ( (unsigned __int8)QtPrivate::RefCount::deref(v23) )
      goto LABEL_3;
    goto LABEL_22;
  }
  memcpy(v25, v20, v26);
  if ( !(unsigned __int8)QtPrivate::RefCount::deref(v23) )
LABEL_22:
    QListData::dispose(v23);
LABEL_3:
  v7 = *((_DWORD **)this + 35);
  v8 = (int)v7[2];
  v9 = *(_QWORD *)&v7[2 * v8 + 4];
  if ( *v7 <= 1u )
    goto LABEL_4;
  v13 = &v7[2 * v8 + 4];
  v14 = QListData::detach(v3, v7[1]);
  v15 = *((_QWORD *)this + 35);
  v16 = (QtPrivate::RefCount *)v14;
  v17 = 8LL * *(int *)(v15 + 8);
  v18 = (_DWORD *)(v15 + v17 + 16);
  if ( v13 != v18 )
  {
    v19 = 8LL * *(int *)(v15 + 12) - v17;
    if ( v19 > 0 )
    {
      memcpy(v18, v13, v19);
      if ( (unsigned __int8)QtPrivate::RefCount::deref(v16) )
        goto LABEL_18;
LABEL_32:
      QListData::dispose(v16);
      goto LABEL_18;
    }
  }
  if ( !(unsigned __int8)QtPrivate::RefCount::deref(v16) )
    goto LABEL_32;
LABEL_18:
  v7 = *((_DWORD **)this + 35);
LABEL_4:
  v10 = &v7[2 * v7[2] + 4];
  if ( *v7 > 1u )
  {
    v34 = QListData::detach(v3, v7[1]);
    v35 = *((_QWORD *)this + 35);
    v36 = (void *)v34;
    v37 = 8LL * *(int *)(v35 + 8);
    v38 = (_DWORD *)(v35 + v37 + 16);
    if ( v10 != v38 )
    {
      v39 = 8LL * *(int *)(v35 + 12) - v37;
      if ( v39 > 0 )
        memcpy(v38, v10, v39);
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref((QtPrivate::RefCount *)v36) )
      QListData::dispose(v36);
    v10 = (_DWORD *)(*((_QWORD *)this + 35) + 8LL * *(int *)(*((_QWORD *)this + 35) + 8LL) + 16);
  }
  result = QListData::erase(v3, (void **)v10);
  if ( v9 )
    result = (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)v9 + 32LL))(v9);
  v12 = (double)(int)a2;
  if ( (a2 & 0x8000000000000000LL) != 0LL )
  {
    result = a2 & 1 | (a2 >> 1);
    v12 = (double)(int)result + (double)(int)result;
  }
  *((double *)this + 36) = v12 + *((double *)this + 36);
  if ( *((_QWORD *)this + 39) < a2 )
    *((_QWORD *)this + 39) = a2;
  if ( *((_QWORD *)this + 38) > a2 )
    *((_QWORD *)this + 38) = a2;
  ++*((_QWORD *)this + 37);
  return result;
}
