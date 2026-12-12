// EA 0x4f2990 _ZN26tunnelCommandInterfaceReal11handleWriteEx
void __fastcall tunnelCommandInterfaceReal::handleWrite(tunnelCommandInterfaceReal *this, __int64 a2)
{
  __int64 v3; // rdx
  _DWORD *v4; // rax
  _DWORD *v5; // rax
  __int64 v6; // rdx
  tunnelIOBlock *v7; // r12
  void **v8; // r14
  __int64 v9; // rax
  __int64 v10; // rdx
  __int64 v11; // rdx
  _DWORD *v12; // r14
  __int64 v13; // rax
  __int64 v14; // rdx
  _DWORD *v15; // r12
  __int64 v16; // rax
  _DWORD *v17; // rdi
  signed __int64 v18; // rdx
  _DWORD *v19; // r15
  _DWORD *v20; // r14
  __int64 v21; // rax
  __int64 v22; // rdx
  _DWORD *v23; // rdi
  __int64 v24; // rax
  __int64 v25; // rdx
  QtPrivate::RefCount *v26; // r15
  __int64 v27; // rax
  void **v28; // rdi
  signed __int64 v29; // rdx
  __int64 v30; // rax
  char v31[8]; // [rsp+8h] [rbp-60h] BYREF
  _QWORD v32[11]; // [rsp+10h] [rbp-58h] BYREF

  if ( a2 || !*(_DWORD *)(*((_QWORD *)this + 10) + 4LL) )
  {
LABEL_5:
    if ( *(_DWORD *)(*((_QWORD *)this + 11) + 8LL) != *(_DWORD *)(*((_QWORD *)this + 11) + 12LL) )
    {
      while ( 1 )
      {
        if ( (unsigned int)QLocalSocket::state((tunnelCommandInterfaceReal *)((char *)this + 16)) != 3 )
          return;
        if ( *(_DWORD *)(*((_QWORD *)this + 10) + 4LL) )
        {
          v3 = *((_QWORD *)this + 8);
          if ( !v3 )
            goto LABEL_5;
          goto LABEL_14;
        }
        v4 = *((_DWORD **)this + 11);
        if ( *v4 > 1u )
        {
          v12 = &v4[2 * v4[2] + 4];
          v13 = QListData::detach((tunnelCommandInterfaceReal *)((char *)this + 88), v4[1]);
          v14 = *((_QWORD *)this + 11);
          v15 = (_DWORD *)v13;
          v16 = 8LL * *(int *)(v14 + 8);
          v17 = (_DWORD *)(v14 + v16 + 16);
          if ( v12 != v17 )
          {
            v18 = 8LL * *(int *)(v14 + 12) - v16;
            if ( v18 > 0 )
              memcpy(v17, v12, v18);
          }
          if ( !*v15 || *v15 != -1 && !_InterlockedSub(v15, 1u) )
            QListData::dispose(v15);
        }
        v5 = *((_DWORD **)this + 11);
        v6 = (int)v5[2];
        v7 = *(tunnelIOBlock **)&v5[2 * v6 + 4];
        if ( *v5 > 1u )
        {
          v19 = &v5[2 * v6 + 4];
          v20 = (_DWORD *)QListData::detach((tunnelCommandInterfaceReal *)((char *)this + 88), v5[1]);
          v21 = *((_QWORD *)this + 11);
          v22 = 8LL * *(int *)(v21 + 8);
          v23 = (_DWORD *)(v21 + v22 + 16);
          if ( v19 != v23 && 8LL * *(int *)(v21 + 12) - v22 > 0 )
            memcpy(v23, v19, 8LL * *(int *)(v21 + 12) - v22);
          if ( *v20 && (*v20 == -1 || _InterlockedSub(v20, 1u)) )
          {
            v5 = *((_DWORD **)this + 11);
          }
          else
          {
            QListData::dispose(v20);
            v5 = *((_DWORD **)this + 11);
          }
        }
        v8 = (void **)&v5[2 * v5[2] + 4];
        if ( *v5 > 1u )
          break;
LABEL_11:
        QListData::erase((tunnelCommandInterfaceReal *)((char *)this + 88), v8);
        QDataStream::QDataStream(v32, (char *)this + 80, 2);
        putIOBlockToDataStream((QDataStream *)v32, v7);
        *((_QWORD *)this + 8) = *(int *)(*((_QWORD *)this + 10) + 4LL);
        QByteArray::insert((tunnelCommandInterfaceReal *)((char *)this + 80), 0, (const char *)this + 64, 8);
        *((_QWORD *)this + 8) += 8LL;
        *((_QWORD *)this + 9) = 0;
        if ( v7 )
          (*(void (__fastcall **)(tunnelIOBlock *))(*(_QWORD *)v7 + 8LL))(v7);
        QDataStream::~QDataStream((QDataStream *)v32);
        v3 = *((_QWORD *)this + 8);
        if ( !v3 )
          goto LABEL_5;
LABEL_14:
        v9 = QIODevice::write(
               (tunnelCommandInterfaceReal *)((char *)this + 16),
               (const char *)(*((_QWORD *)this + 9) + *(_QWORD *)(*((_QWORD *)this + 10) + 16LL)
                                                    + *((_QWORD *)this + 10)),
               v3);
        if ( v9 < 0 )
        {
          v32[0] = 2;
          v32[1] = 0;
          v32[2] = 0;
          v32[3] = "default";
          QMessageLogger::critical((QMessageLogger *)v31);
          QDebug::operator<<(v31, "Error while writing to local socket");
          QDebug::~QDebug((QDebug *)v31);
          return;
        }
        if ( v9 )
        {
          v10 = *((_QWORD *)this + 8);
          *((_QWORD *)this + 9) += v9;
          v11 = v10 - v9;
          *((_QWORD *)this + 8) = v11;
          if ( !v11 )
          {
            QByteArray::clear((tunnelCommandInterfaceReal *)((char *)this + 80));
            if ( *(_DWORD *)(*((_QWORD *)this + 11) + 8LL) != *(_DWORD *)(*((_QWORD *)this + 11) + 12LL) )
              continue;
          }
        }
        return;
      }
      v24 = QListData::detach((tunnelCommandInterfaceReal *)((char *)this + 88), v5[1]);
      v25 = *((_QWORD *)this + 11);
      v26 = (QtPrivate::RefCount *)v24;
      v27 = 8LL * *(int *)(v25 + 8);
      v28 = (void **)(v25 + v27 + 16);
      if ( v8 == v28 || (v29 = 8LL * *(int *)(v25 + 12) - v27, v29 <= 0) )
      {
        if ( (unsigned __int8)QtPrivate::RefCount::deref(v26) )
        {
LABEL_39:
          v30 = *((_QWORD *)this + 11);
LABEL_27:
          v8 = (void **)(v30 + 8LL * *(int *)(v30 + 8) + 16);
          goto LABEL_11;
        }
      }
      else
      {
        memcpy(v28, v8, v29);
        if ( (unsigned __int8)QtPrivate::RefCount::deref(v26) )
          goto LABEL_39;
      }
      QListData::dispose(v26);
      v30 = *((_QWORD *)this + 11);
      goto LABEL_27;
    }
  }
}
