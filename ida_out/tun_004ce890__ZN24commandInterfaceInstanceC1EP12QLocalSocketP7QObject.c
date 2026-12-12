// EA 0x4ce890 _ZN24commandInterfaceInstanceC1EP12QLocalSocketP7QObject
// Alternative name is '_ZN24commandInterfaceInstanceC2EP12QLocalSocketP7QObject'
void __fastcall commandInterfaceInstance::commandInterfaceInstance(
        commandInterfaceInstance *this,
        QLocalSocket *a2,
        QObject *a3)
{
  __m128i si128; // xmm0
  int v4; // edx
  __int64 v5; // rax
  __int64 (__fastcall *v6)(commandInterfaceInstance *__hidden, __int64); // rdi
  signed __int32 v7; // et0
  volatile signed __int32 *v8; // rdi
  int v9; // eax
  signed __int32 v10; // et0
  QObject *v11; // r15
  __int64 v12; // rax
  __int64 v13; // rax
  __int64 v14; // rsi
  QObject *v15; // rcx
  __int64 v16; // rax
  QObject *v17; // r14
  __int64 v18; // rsi
  __int64 v19; // r12
  __int64 v20; // rax
  __m128 v21; // [rsp+0h] [rbp-E0h] BYREF
  char *v22; // [rsp+10h] [rbp-D0h]
  QObject *v23; // [rsp+18h] [rbp-C8h]
  _BYTE v24[8]; // [rsp+20h] [rbp-C0h] BYREF
  _BYTE v25[8]; // [rsp+28h] [rbp-B8h] BYREF
  _BYTE v26[8]; // [rsp+30h] [rbp-B0h] BYREF
  _BYTE v27[8]; // [rsp+38h] [rbp-A8h] BYREF
  _QWORD v28[2]; // [rsp+40h] [rbp-A0h] BYREF
  __int64 (__fastcall *v29)(commandInterfaceInstance *__hidden); // [rsp+50h] [rbp-90h] BYREF
  __int64 v30; // [rsp+58h] [rbp-88h]
  _QWORD v31[2]; // [rsp+60h] [rbp-80h] BYREF
  __int64 (__fastcall *v32)(commandInterfaceInstance *__hidden, __int64); // [rsp+70h] [rbp-70h] BYREF
  __int64 v33; // [rsp+78h] [rbp-68h]
  _QWORD v34[2]; // [rsp+80h] [rbp-60h] BYREF
  __int64 v35; // [rsp+90h] [rbp-50h] BYREF
  __int128 v36; // [rsp+98h] [rbp-48h]
  char *v37; // [rsp+A8h] [rbp-38h]

  v23 = this;
  v21 = _mm_loadh_ps((const double *)&QListData::shared_null);
  QObject::QObject(this, a3);
  *((_QWORD *)this + 2) = a2;
  si128 = _mm_load_si128((const __m128i *)&v21);
  *((_QWORD *)this + 5) = &QArrayData::shared_null;
  *(_QWORD *)this = &off_CBCBB8;
  v22 = (char *)this + 64;
  *((__m128i *)this + 4) = si128;
  v35 = 2;
  v36 = 0;
  v37 = "default";
  QMessageLogger::debug((QMessageLogger *)v31);
  v5 = v31[0];
  if ( *(int *)(v31[0] + 40LL) > 1 )
    *(_DWORD *)(v31[0] + 72LL) |= 1u;
  *(_BYTE *)(v5 + 32) = 0;
  v34[0] = QString::fromAscii_helper((QString *)"  Ix%1 ", (const char *)7, v4);
  QString::arg(&v32, v34, v23, 16, 16, 48);
  QDebug::putString((QDebug *)v31, (const QChar *)((char *)v32 + *((_QWORD *)v32 + 2)), *((unsigned int *)v32 + 1));
  if ( *(_BYTE *)(v31[0] + 32LL) )
    QTextStream::operator<<(v31[0], 32);
  QDebug::operator<<(v31, " New connection started. Awaiting commands on connection");
  v6 = v32;
  if ( !*(_DWORD *)v32
    || *(_DWORD *)v32 != -1 && (v7 = _InterlockedSub((volatile signed __int32 *)v32, 1u), v6 = v32, !v7) )
  {
    QArrayData::deallocate(v6, 2, 8);
    v8 = (volatile signed __int32 *)v34[0];
    v9 = *(_DWORD *)v34[0];
    if ( *(_DWORD *)v34[0] )
      goto LABEL_9;
LABEL_13:
    QArrayData::deallocate(v8, 2, 8);
    goto LABEL_11;
  }
  v8 = (volatile signed __int32 *)v34[0];
  v9 = *(_DWORD *)v34[0];
  if ( !*(_DWORD *)v34[0] )
    goto LABEL_13;
LABEL_9:
  if ( v9 != -1 )
  {
    v10 = _InterlockedSub(v8, 1u);
    v8 = (volatile signed __int32 *)v34[0];
    if ( !v10 )
      goto LABEL_13;
  }
LABEL_11:
  QDebug::~QDebug((QDebug *)v31);
  v11 = v23;
  QObject::setParent(*((QObject **)v23 + 2), v23);
  v12 = *((_QWORD *)v11 + 2);
  v23 = v11;
  v28[1] = 0;
  v21.m128_u64[0] = v12;
  v30 = 0;
  v28[0] = QIODevice::readyRead;
  v29 = commandInterfaceInstance::handleRead;
  v13 = operator new(0x20u);
  *(_DWORD *)v13 = 1;
  v14 = v21.m128_u64[0];
  *(_QWORD *)(v13 + 8) = QtPrivate::QSlotObject<void (commandInterfaceInstance::*)(void),QtPrivate::List<>,void>::impl;
  v15 = v23;
  *(_QWORD *)(v13 + 16) = v29;
  *(_QWORD *)(v13 + 24) = v30;
  QObject::connectImpl(v24, v14, v28, v15, &v29, v13, 0, 0, &QIODevice::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v24);
  v31[1] = 0;
  v33 = 0;
  v21.m128_u64[0] = *((_QWORD *)v23 + 2);
  v31[0] = QIODevice::bytesWritten;
  v32 = commandInterfaceInstance::handleWrite;
  v16 = operator new(0x20u);
  *(_DWORD *)v16 = 1;
  v17 = v23;
  v18 = v21.m128_u64[0];
  *(_QWORD *)(v16 + 8) = QtPrivate::QSlotObject<void (commandInterfaceInstance::*)(long long),QtPrivate::List<long long>,void>::impl;
  *(_QWORD *)(v16 + 16) = v32;
  *(_QWORD *)(v16 + 24) = v33;
  QObject::connectImpl(v25, v18, v31, v17, &v32, v16, 0, 0, &QIODevice::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v25);
  v34[1] = 0;
  *(_QWORD *)&v36 = 0;
  v19 = *((_QWORD *)v17 + 2);
  v34[0] = QLocalSocket::disconnected;
  v35 = (__int64)commandInterfaceInstance::handleDisconnect;
  v20 = operator new(0x20u);
  *(_DWORD *)v20 = 1;
  *(_QWORD *)(v20 + 8) = QtPrivate::QSlotObject<void (commandInterfaceInstance::*)(void),QtPrivate::List<>,void>::impl;
  *(_QWORD *)(v20 + 16) = v35;
  *(_QWORD *)(v20 + 24) = v36;
  QObject::connectImpl(v26, v19, v34, v17, &v35, v20, 0, 0, &QLocalSocket::staticMetaObject);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v26);
  QObject::connect(
    v27,
    *((_QWORD *)v17 + 2),
    "2error(QLocalSocket::LocalSocketError)",
    v17,
    "1handleSocketError(QLocalSocket::LocalSocketError)",
    0);
  QMetaObject::Connection::~Connection((QMetaObject::Connection *)v27);
  *((_QWORD *)v17 + 10) = 0;
  *(_OWORD *)((char *)v17 + 24) = 0;
  *((_OWORD *)v17 + 3) = 0;
}
