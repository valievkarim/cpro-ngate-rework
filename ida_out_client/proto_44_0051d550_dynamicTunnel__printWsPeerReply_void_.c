// EA 0x51d550 dynamicTunnel::printWsPeerReply(void)
void __fastcall dynamicTunnel::printWsPeerReply(dynamicTunnel *this)
{
  int v2; // edx
  volatile signed __int32 *v3; // rax
  __int64 v4; // rax
  __int64 v5; // r13
  __int64 v6; // rdi
  const char *v7; // rsi
  QtPrivate::RefCount *v8; // rdi
  volatile signed __int32 ***v9; // rbx
  int v10; // edx
  __int64 v11; // rax
  __int64 v12; // r13
  volatile signed __int32 *v13; // rdi
  signed __int32 v14; // et0
  __int64 v15; // rdi
  __int64 v16; // r13
  volatile signed __int32 *v17; // rdi
  signed __int32 v18; // et0
  __int64 v19; // rdi
  volatile signed __int32 *v20; // rdi
  signed __int32 v21; // et0
  volatile signed __int32 *v22; // rdi
  signed __int32 v23; // et0
  volatile signed __int32 *v24; // rdi
  signed __int32 v25; // et0
  volatile signed __int32 *v26; // rdi
  volatile signed __int32 v27; // eax
  signed __int32 v28; // et0
  volatile signed __int32 **v29; // rcx
  volatile signed __int32 *v30; // rdx
  volatile signed __int32 *v31; // rdx
  __int64 v32; // rsi
  int v33; // edx
  int v34; // edx
  void *v35; // r13
  char *v36; // rbx
  char *v37; // r12
  __int64 v38; // rbp
  volatile signed __int32 ***v39; // [rsp+10h] [rbp-B8h]
  void *ptr; // [rsp+38h] [rbp-90h] BYREF
  volatile signed __int32 *v41; // [rsp+40h] [rbp-88h] BYREF
  volatile signed __int32 *v42; // [rsp+48h] [rbp-80h] BYREF
  __int64 v43; // [rsp+50h] [rbp-78h] BYREF
  volatile signed __int32 *v44; // [rsp+58h] [rbp-70h] BYREF
  volatile signed __int32 *v45; // [rsp+60h] [rbp-68h] BYREF
  volatile signed __int32 *v46; // [rsp+68h] [rbp-60h] BYREF
  __int64 v47; // [rsp+70h] [rbp-58h]
  __int64 v48; // [rsp+78h] [rbp-50h]
  __int64 v49; // [rsp+80h] [rbp-48h]
  char *v50; // [rsp+88h] [rbp-40h]

  if ( *((_QWORD *)this + 25) )
  {
    *((_BYTE *)this + 320) = 1;
    QWebSocket::httpRawHeaderPairs((QWebSocket *)&ptr);
    v47 = 2;
    v50 = "default";
    v48 = 0;
    v49 = 0;
    QMessageLogger::debug((QMessageLogger *)&v42);
    v3 = v42;
    if ( *((int *)v42 + 10) > 1 )
      *((_DWORD *)v42 + 18) |= 1u;
    *((_BYTE *)v3 + 32) = 0;
    v44 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v2);
    QString::arg(&v43, &v44, this, 16, 16, 48);
    v4 = QDebug::operator<<(&v42, &v43);
    v5 = QDebug::operator<<(v4, "Received http reply '");
    QWebSocket::httpStatusLine((QWebSocket *)&v46);
    QByteArray::trimmed_helper((QByteArray *)&v45, (QByteArray *)&v46);
    v6 = QDebug::operator<<(v5, &v45);
    v7 = "' with headers:";
    if ( *((_DWORD *)ptr + 3) == *((_DWORD *)ptr + 2) )
      v7 = "' without any headers";
    QDebug::operator<<(v6, v7);
    QByteArray::~QByteArray(&v45);
    QByteArray::~QByteArray(&v46);
    QString::~QString(&v43);
    QString::~QString(&v44);
    QDebug::~QDebug((QDebug *)&v42);
    v8 = (QtPrivate::RefCount *)ptr;
    v9 = (volatile signed __int32 ***)((char *)ptr + 8 * *((int *)ptr + 2) + 16);
    v39 = (volatile signed __int32 ***)((char *)ptr + 8 * *((int *)ptr + 3) + 16);
    if ( v39 != v9 )
    {
      while ( 1 )
      {
        v29 = *v9;
        v30 = **v9;
        v42 = v30;
        if ( (unsigned int)(*v30 + 1) > 1 )
          _InterlockedAdd(v30, 1u);
        v31 = v29[1];
        v41 = v31;
        if ( (unsigned int)(*v31 + 1) > 1 )
          _InterlockedAdd(v31, 1u);
        v32 = *((int *)v42 + 1);
        if ( (unsigned int)qstrnicmp((const char *)v42 + *((_QWORD *)v42 + 2), v32, "Set-Cookie", -1) )
        {
          if ( !(unsigned int)qstrnicmp(
                                (const char *)v42 + *((_QWORD *)v42 + 2),
                                *((int *)v42 + 1),
                                "Sec-WebSocket-Accept",
                                -1) )
            dynamicTunnel::obfuscateSecWebsocketAcceptHeader(this, (QByteArray *)&v41, v34);
        }
        else
        {
          vpnSession::obfuscateSessionIdHeader((vpnSession *)&v41, (QByteArray *)v32, v33);
        }
        v47 = 2;
        v48 = 0;
        v49 = 0;
        v50 = "default";
        QMessageLogger::debug((QMessageLogger *)&v43);
        v11 = v43;
        if ( *(int *)(v43 + 40) > 1 )
          *(_DWORD *)(v43 + 72) |= 1u;
        *(_BYTE *)(v11 + 32) = 0;
        v45 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v10);
        QString::arg(&v44, &v45, this, 16, 16, 48);
        QDebug::putString(
          (QDebug *)&v43,
          (const QChar *)((char *)v44 + *((_QWORD *)v44 + 2)),
          *((unsigned int *)v44 + 1));
        v12 = v43;
        if ( *(_BYTE *)(v43 + 32) )
        {
          QTextStream::operator<<(v43, 32);
          v12 = v43;
        }
        QString::fromUtf8_helper((QString *)&v46, "    ", 4);
        QTextStream::operator<<(v12, &v46);
        v13 = v46;
        if ( *v46 && (*v46 == -1 || (v14 = _InterlockedSub(v46, 1u), v13 = v46, v14)) )
        {
          v15 = v43;
          if ( !*(_BYTE *)(v43 + 32) )
            goto LABEL_17;
        }
        else
        {
          QArrayData::deallocate(v13, 2, 8);
          v15 = v43;
          if ( !*(_BYTE *)(v43 + 32) )
            goto LABEL_17;
        }
        QTextStream::operator<<(v15, 32);
LABEL_17:
        QDebug::putByteArray(&v43, (char *)v42 + *((_QWORD *)v42 + 2), *((int *)v42 + 1), 0);
        v16 = v43;
        if ( *(_BYTE *)(v43 + 32) )
        {
          QTextStream::operator<<(v43, 32);
          v16 = v43;
        }
        QString::fromUtf8_helper((QString *)&v46, ": ", 2);
        QTextStream::operator<<(v16, &v46);
        v17 = v46;
        if ( *v46 && (*v46 == -1 || (v18 = _InterlockedSub(v46, 1u), v17 = v46, v18)) )
        {
          v19 = v43;
          if ( *(_BYTE *)(v43 + 32) )
            goto LABEL_55;
        }
        else
        {
          QArrayData::deallocate(v17, 2, 8);
          v19 = v43;
          if ( *(_BYTE *)(v43 + 32) )
LABEL_55:
            QTextStream::operator<<(v19, 32);
        }
        QDebug::putByteArray(&v43, (char *)v41 + *((_QWORD *)v41 + 2), *((int *)v41 + 1), 0);
        if ( *(_BYTE *)(v43 + 32) )
          QTextStream::operator<<(v43, 32);
        v20 = v44;
        if ( !*v44 || *v44 != -1 && (v21 = _InterlockedSub(v44, 1u), v20 = v44, !v21) )
          QArrayData::deallocate(v20, 2, 8);
        v22 = v45;
        if ( !*v45 || *v45 != -1 && (v23 = _InterlockedSub(v45, 1u), v22 = v45, !v23) )
          QArrayData::deallocate(v22, 2, 8);
        QDebug::~QDebug((QDebug *)&v43);
        v24 = v41;
        if ( *v41 && (*v41 == -1 || (v25 = _InterlockedSub(v41, 1u), v24 = v41, v25)) )
        {
          v26 = v42;
          v27 = *v42;
          if ( !*v42 )
            goto LABEL_48;
LABEL_35:
          if ( v27 != -1 )
          {
            v28 = _InterlockedSub(v26, 1u);
            v26 = v42;
            if ( !v28 )
              goto LABEL_48;
          }
          if ( v39 == ++v9 )
            goto LABEL_49;
        }
        else
        {
          QArrayData::deallocate(v24, 1, 8);
          v26 = v42;
          v27 = *v42;
          if ( *v42 )
            goto LABEL_35;
LABEL_48:
          ++v9;
          QArrayData::deallocate(v26, 1, 8);
          if ( v39 == v9 )
          {
LABEL_49:
            v8 = (QtPrivate::RefCount *)ptr;
            break;
          }
        }
      }
    }
    if ( !(unsigned __int8)QtPrivate::RefCount::deref(v8) )
    {
      v35 = ptr;
      v36 = (char *)ptr + 8 * *((int *)ptr + 3) + 16;
      v37 = (char *)ptr + 8 * *((int *)ptr + 2) + 16;
      while ( v37 != v36 )
      {
        v38 = *((_QWORD *)v36 - 1);
        v36 -= 8;
        if ( v38 )
        {
          QByteArray::~QByteArray((void *)(v38 + 8));
          QByteArray::~QByteArray((void *)v38);
          operator delete((void *)v38);
        }
      }
      QListData::dispose(v35);
    }
  }
}
