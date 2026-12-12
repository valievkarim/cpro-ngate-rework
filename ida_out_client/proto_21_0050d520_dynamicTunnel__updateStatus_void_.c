// EA 0x50d520 dynamicTunnel::updateStatus(void)
void __fastcall dynamicTunnel::updateStatus(dynamicTunnel *this)
{
  volatile signed __int32 *v1; // rbx
  int v2; // edx
  QWebSocket *v3; // rdi
  unsigned __int16 v4; // ax
  _DWORD *v5; // rax
  volatile signed __int32 *v6; // rcx
  volatile signed __int32 *v7; // rax
  __int64 v8; // rsi
  __int64 v9; // rdx
  __int64 v10; // rax
  char *v11; // rbx
  __int64 v12; // rdx
  __int64 v13; // rdx
  int v14; // edx
  signed __int32 v15; // et0
  __int64 v16; // rdi
  int v17; // edx
  int v18; // edx
  __m128i v19; // rax
  __int64 v20; // rdx
  __int64 v21; // rdx
  volatile signed __int32 *v22; // rdi
  signed __int32 v23; // et0
  int v24; // edx
  int v25; // edx
  __m128i v26; // rax
  __int64 v27; // rdx
  __int64 v28; // rdx
  __int64 v29; // rcx
  __int64 v30; // rsi
  char *v31; // rdx
  __int64 v32; // rcx
  char *v33; // rax
  volatile signed __int32 *v34; // rdi
  signed __int32 v35; // et0
  volatile signed __int32 *v36; // rdi
  signed __int32 v37; // et0
  volatile signed __int32 *v38; // rdi
  signed __int32 v39; // et0
  __int64 v40; // rdx
  int v41; // edx
  unsigned int v42; // r14d
  signed __int32 v43; // et0
  __int64 v44; // rdi
  int v45; // edx
  __int64 v46; // rdx
  __int64 v47; // rdx
  __int64 v48; // rdx
  unsigned __int64 v49; // rbx
  __m128i v50; // xmm4
  __int64 v51; // rax
  double v52; // xmm1_8
  __int64 v53; // rdx
  char *v54; // [rsp+0h] [rbp-1F8h]
  unsigned int i; // [rsp+28h] [rbp-1D0h]
  unsigned int v56; // [rsp+28h] [rbp-1D0h]
  unsigned int v57; // [rsp+58h] [rbp-1A0h]
  char v59; // [rsp+8Fh] [rbp-169h]
  _DWORD *v60; // [rsp+90h] [rbp-168h] BYREF
  char v61[8]; // [rsp+98h] [rbp-160h] BYREF
  char v62[8]; // [rsp+A0h] [rbp-158h] BYREF
  char v63[8]; // [rsp+A8h] [rbp-150h] BYREF
  char v64[8]; // [rsp+B0h] [rbp-148h] BYREF
  char v65[8]; // [rsp+B8h] [rbp-140h] BYREF
  __int64 v66; // [rsp+C0h] [rbp-138h] BYREF
  volatile signed __int32 *v67; // [rsp+C8h] [rbp-130h] BYREF
  __int64 v68; // [rsp+D0h] [rbp-128h] BYREF
  char v69[8]; // [rsp+D8h] [rbp-120h] BYREF
  char v70[8]; // [rsp+E0h] [rbp-118h] BYREF
  _DWORD *v71; // [rsp+E8h] [rbp-110h] BYREF
  volatile signed __int32 *v72; // [rsp+F0h] [rbp-108h] BYREF
  char v73[8]; // [rsp+F8h] [rbp-100h] BYREF
  __m128i v74; // [rsp+100h] [rbp-F8h] BYREF
  __int64 v75; // [rsp+110h] [rbp-E8h]
  volatile signed __int32 *v76[4]; // [rsp+120h] [rbp-D8h] BYREF
  volatile signed __int32 *v77; // [rsp+140h] [rbp-B8h] BYREF
  __int64 v78; // [rsp+148h] [rbp-B0h]
  char *v79; // [rsp+150h] [rbp-A8h]
  __m128i v80; // [rsp+160h] [rbp-98h] BYREF
  __int64 v81; // [rsp+170h] [rbp-88h]
  __int64 v82; // [rsp+180h] [rbp-78h] BYREF
  __int64 v83; // [rsp+188h] [rbp-70h]
  __int64 v84; // [rsp+190h] [rbp-68h]
  __int64 v85; // [rsp+1A0h] [rbp-58h] BYREF
  __int64 v86; // [rsp+1A8h] [rbp-50h]
  char *v87; // [rsp+1B0h] [rbp-48h]

  v1 = QArrayData::shared_null;
  v60 = QArrayData::shared_null;
  QMetaObject::tr(
    (QMetaObject *)&v68,
    (const char *)&dynamicTunnel::staticMetaObject,
    "Status:                   %1\n"
    "Tunnel description:       %2\n"
    "Tunnel endpoint address:  %3\n"
    "Tunnel endpoint port:     %4\n"
    "Connections processed:    %5\n"
    "Bytes received:           %6\n"
    "Bytes sent:               %7\n"
    "Client assigned address:  %8\n"
    "Tunneled gateway address: %9\n",
    0);
  tunnel::getStateText((tunnel *)v69);
  QString::arg(&v67, &v68, v69, 0, 32);
  v54 = (char *)this + 128;
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)v70, (__int64)this + 128, v2);
  QString::arg(&v66, &v67, v70, 0, 32);
  v3 = *((QWebSocket **)this + 25);
  if ( !v3 )
  {
    v71 = QArrayData::shared_null;
    v5 = QArrayData::shared_null;
LABEL_45:
    v72 = QArrayData::shared_null;
    v59 = 0;
    goto LABEL_4;
  }
  v4 = QWebSocket::peerPort(v3);
  QString::number((QString *)&v71, v4, 10);
  if ( !*((_QWORD *)this + 25) )
  {
    v5 = v71;
    goto LABEL_45;
  }
  QWebSocket::peerAddress((QWebSocket *)v73);
  QHostAddress::toString((QHostAddress *)&v72);
  v59 = 1;
  v5 = v71;
  v1 = v72;
LABEL_4:
  v6 = (volatile signed __int32 *)(int)v5[1];
  v7 = (_DWORD *)((char *)v5 + *((_QWORD *)v5 + 2));
  v8 = *(int *)(v66 + 4);
  v9 = *(_QWORD *)(v66 + 16) + v66;
  v76[1] = v6;
  LOBYTE(v76[0]) = 2;
  v76[2] = v7;
  v10 = *((int *)v1 + 1);
  v11 = (char *)v1 + *((_QWORD *)v1 + 2);
  LOBYTE(v77) = 2;
  v78 = v10;
  v79 = v11;
  v75 = 0;
  v74 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)&v77, (__m128i)(unsigned __int64)v76);
  QtPrivate::argToQString(v65, v8, v9, 2, &v74);
  QString::arg(v64, v65, *((_QWORD *)this + 8), 0, 10, 32);
  QString::arg(v63, v64, *((_QWORD *)this + 6), 0, 10, 32);
  QString::arg(v62, v63, *((_QWORD *)this + 7), 0, 10, 32);
  QString::QString((QString *)&v80, "ClientAddress");
  v85 = QJsonObject::operator[](v54, &v80);
  v86 = v12;
  QJsonValueRef::toString((QJsonValueRef *)&v82);
  QHostAddress::QHostAddress((QHostAddress *)v76, (const QString *)&v82);
  QString::~QString(&v82);
  QString::~QString(&v80);
  QHostAddress::toString((QHostAddress *)&v74);
  QString::arg(v61, v62, &v74, 0, 32);
  QString::QString((QString *)&v80, "GatewayAddress");
  v85 = QJsonObject::operator[](v54, &v80);
  v86 = v13;
  QJsonValueRef::toString((QJsonValueRef *)&v82);
  QHostAddress::QHostAddress((QHostAddress *)&v77, (const QString *)&v82);
  QString::~QString(&v82);
  QString::~QString(&v80);
  QHostAddress::toString((QHostAddress *)&v85);
  QString::arg(&v82, v61, &v85, 0, 32);
  QString::append((QString *)&v60, (const QString *)&v82);
  QString::~QString(&v82);
  QString::~QString(&v85);
  QHostAddress::~QHostAddress((QHostAddress *)&v77);
  QString::~QString(v61);
  QString::~QString(&v74);
  QHostAddress::~QHostAddress((QHostAddress *)v76);
  QString::~QString(v62);
  QString::~QString(v63);
  QString::~QString(v64);
  QString::~QString(v65);
  QString::~QString(&v72);
  if ( v59 )
    QHostAddress::~QHostAddress((QHostAddress *)v73);
  QString::~QString(&v71);
  QString::~QString(&v66);
  QString::~QString(v70);
  QString::~QString(&v67);
  QString::~QString(v69);
  QString::~QString(&v68);
  for ( i = 0; ; ++i )
  {
    v80.m128i_i64[0] = QString::fromAscii_helper((QString *)"Subnets", (const char *)7, v14);
    v82 = QJsonObject::operator[](v54, &v80);
    v83 = v40;
    QJsonValueRef::toArray((QJsonValueRef *)&v85);
    v57 = QJsonArray::size((QJsonArray *)&v85);
    QJsonArray::~QJsonArray((QJsonArray *)&v85);
    v16 = v80.m128i_i64[0];
    if ( !*(_DWORD *)v80.m128i_i64[0] )
      break;
    if ( *(_DWORD *)v80.m128i_i64[0] != -1 )
    {
      v15 = _InterlockedSub((volatile signed __int32 *)v80.m128i_i64[0], 1u);
      v16 = v80.m128i_i64[0];
      if ( !v15 )
        break;
    }
    if ( i >= v57 )
      goto LABEL_25;
LABEL_10:
    QMetaObject::tr(
      (QMetaObject *)&v67,
      (const char *)&dynamicTunnel::staticMetaObject,
      "Tunneled resource:        %1/%2\n",
      0);
    v72 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"Netmask", (const char *)7, v17);
    v71 = (_DWORD *)QString::fromAscii_helper((QString *)"Subnets", (const char *)7, v18);
    v19.m128i_i64[0] = QJsonObject::operator[](v54, &v71);
    v74 = v19;
    QJsonValueRef::toArray((QJsonValueRef *)v76);
    v77 = (volatile signed __int32 *)QJsonArray::operator[](v76, i);
    v78 = v20;
    QJsonValueRef::toObject((QJsonValueRef *)&v80);
    v82 = QJsonObject::operator[](&v80, &v72);
    v83 = v21;
    QJsonValueRef::toValue((QJsonValueRef *)&v85);
    QJsonValue::toString((QJsonValue *)v73);
    QJsonValue::~QJsonValue((QJsonValue *)&v85);
    QHostAddress::QHostAddress((QHostAddress *)v69, (const QString *)v73);
    QString::~QString(v73);
    QJsonObject::~QJsonObject((QJsonObject *)&v80);
    QJsonArray::~QJsonArray((QJsonArray *)v76);
    QString::~QString(&v71);
    v22 = v72;
    if ( !*v72 || *v72 != -1 && (v23 = _InterlockedSub(v72, 1u), v22 = v72, !v23) )
      QArrayData::deallocate(v22, 2, 8);
    QHostAddress::toString((QHostAddress *)&v68);
    v72 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"Network", (const char *)7, v24);
    v71 = (_DWORD *)QString::fromAscii_helper((QString *)"Subnets", (const char *)7, v25);
    v26.m128i_i64[0] = QJsonObject::operator[](v54, &v71);
    v74 = v26;
    QJsonValueRef::toArray((QJsonValueRef *)v76);
    v77 = (volatile signed __int32 *)QJsonArray::operator[](v76, i);
    v78 = v27;
    QJsonValueRef::toObject((QJsonValueRef *)&v80);
    v82 = QJsonObject::operator[](&v80, &v72);
    v83 = v28;
    QJsonValueRef::toValue((QJsonValueRef *)&v85);
    QJsonValue::toString((QJsonValue *)v73);
    QJsonValue::~QJsonValue((QJsonValue *)&v85);
    QHostAddress::QHostAddress((QHostAddress *)v70, (const QString *)v73);
    QString::~QString(v73);
    QJsonObject::~QJsonObject((QJsonObject *)&v80);
    QJsonArray::~QJsonArray((QJsonArray *)v76);
    QString::~QString(&v71);
    QString::~QString(&v72);
    QHostAddress::toString((QHostAddress *)&v77);
    v29 = *(int *)(v68 + 4);
    v30 = *((int *)v67 + 1);
    v31 = (char *)v67 + *((_QWORD *)v67 + 2);
    v84 = *(_QWORD *)(v68 + 16) + v68;
    LOBYTE(v82) = 2;
    v83 = v29;
    v32 = *((int *)v77 + 1);
    v33 = (char *)v77 + *((_QWORD *)v77 + 2);
    LOBYTE(v85) = 2;
    v87 = v33;
    v86 = v32;
    v81 = 0;
    v80 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)&v85, (__m128i)(unsigned __int64)&v82);
    QtPrivate::argToQString(v76, v30, v31, 2, &v80);
    QString::append((QString *)&v60, (const QString *)v76);
    v34 = v76[0];
    if ( !*v76[0] || *v76[0] != -1 && (v35 = _InterlockedSub(v76[0], 1u), v34 = v76[0], !v35) )
      QArrayData::deallocate(v34, 2, 8);
    v36 = v77;
    if ( !*v77 || *v77 != -1 && (v37 = _InterlockedSub(v77, 1u), v36 = v77, !v37) )
      QArrayData::deallocate(v36, 2, 8);
    QHostAddress::~QHostAddress((QHostAddress *)v70);
    QString::~QString(&v68);
    QHostAddress::~QHostAddress((QHostAddress *)v69);
    v38 = v67;
    if ( *v67 )
    {
      if ( *v67 == -1 )
        continue;
      v39 = _InterlockedSub(v67, 1u);
      v38 = v67;
      if ( v39 )
        continue;
    }
    QArrayData::deallocate(v38, 2, 8);
  }
  QArrayData::deallocate(v16, 2, 8);
  if ( i < v57 )
    goto LABEL_10;
LABEL_25:
  v42 = 0;
  while ( 2 )
  {
    v80.m128i_i64[0] = QString::fromAscii_helper((QString *)"DNSs", (const char *)4, v41);
    v82 = QJsonObject::operator[](v54, &v80);
    v83 = v48;
    QJsonValueRef::toArray((QJsonValueRef *)&v85);
    v56 = QJsonArray::size((QJsonArray *)&v85);
    QJsonArray::~QJsonArray((QJsonArray *)&v85);
    v44 = v80.m128i_i64[0];
    if ( *(_DWORD *)v80.m128i_i64[0] )
    {
      if ( *(_DWORD *)v80.m128i_i64[0] == -1
        || (v43 = _InterlockedSub((volatile signed __int32 *)v80.m128i_i64[0], 1u), v44 = v80.m128i_i64[0], v43) )
      {
        if ( v42 >= v56 )
          break;
        goto LABEL_29;
      }
    }
    QArrayData::deallocate(v44, 2, 8);
    if ( v42 < v56 )
    {
LABEL_29:
      QMetaObject::tr(
        (QMetaObject *)v73,
        (const char *)&dynamicTunnel::staticMetaObject,
        "DNS:                      %1\n",
        0);
      v74.m128i_i64[0] = QString::fromAscii_helper((QString *)"DNSs", (const char *)4, v45);
      v77 = (volatile signed __int32 *)QJsonObject::operator[](v54, &v74);
      v78 = v46;
      QJsonValueRef::toArray((QJsonValueRef *)&v80);
      v82 = QJsonArray::operator[](&v80, v42);
      v83 = v47;
      QJsonValueRef::toValue((QJsonValueRef *)&v85);
      QJsonValue::toString((QJsonValue *)v76);
      QJsonValue::~QJsonValue((QJsonValue *)&v85);
      QHostAddress::QHostAddress((QHostAddress *)&v85, (const QString *)v76);
      QString::~QString(v76);
      QJsonArray::~QJsonArray((QJsonArray *)&v80);
      QString::~QString(&v74);
      QHostAddress::toString((QHostAddress *)&v82);
      QString::arg(&v80, v73, &v82, 0, 32);
      QString::append((QString *)&v60, (const QString *)&v80);
      ++v42;
      QString::~QString(&v80);
      QString::~QString(&v82);
      QHostAddress::~QHostAddress((QHostAddress *)&v85);
      QString::~QString(v73);
      continue;
    }
    break;
  }
  if ( *((_QWORD *)this + 37) )
  {
    QMetaObject::tr(
      (QMetaObject *)&v85,
      (const char *)&dynamicTunnel::staticMetaObject,
      "Ping min/avg/max:         %1/%2/%3 ms\n",
      0);
    QString::arg(&v82, &v85, *((_QWORD *)this + 38), 0, 10, 32);
    v51 = *((_QWORD *)this + 37);
    v52 = (double)(int)v51;
    if ( v51 < 0 )
    {
      v53 = *((_QWORD *)this + 37) & 1LL | (*((_QWORD *)this + 37) >> 1);
      v52 = (double)(int)v53 + (double)(int)v53;
    }
    QString::arg(&v80, &v82, 0, 102, 2, 32, *((double *)this + 36) / v52);
    QString::arg(&v77, &v80, *((_QWORD *)this + 39), 0, 10, 32);
    QString::append((QString *)&v60, (const QString *)&v77);
    QString::~QString(&v77);
    QString::~QString(&v80);
    QString::~QString(&v82);
  }
  else
  {
    QMetaObject::tr(
      (QMetaObject *)&v85,
      (const char *)&dynamicTunnel::staticMetaObject,
      "Ping min/avg/max:         N/A\n",
      0);
    QString::append((QString *)&v60, (const QString *)&v85);
  }
  QString::~QString(&v85);
  v49 = (unsigned __int64)this + 16;
  if ( ((unsigned __int8)this & 1) == 0 )
  {
    QReadWriteLock::lockForWrite((QReadWriteLock *)(v49 & 0xFFFFFFFFFFFFFFFELL));
    v49 |= 1u;
  }
  v50 = _mm_loadu_si128((const __m128i *)this + 3);
  *((_QWORD *)this + 11) = *((_QWORD *)this + 8);
  *(__m128i *)((char *)this + 72) = v50;
  QString::operator=((char *)this + 96);
  QReadWriteLock::unlock((QReadWriteLock *)(v49 & 0xFFFFFFFFFFFFFFFELL));
  QString::~QString(&v60);
}
