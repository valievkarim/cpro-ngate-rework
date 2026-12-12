// EA 0x50d520 _ZN13dynamicTunnel12updateStatusEv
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
  char *v53; // [rsp+0h] [rbp-1F8h]
  unsigned int i; // [rsp+28h] [rbp-1D0h]
  unsigned int v55; // [rsp+28h] [rbp-1D0h]
  unsigned int v56; // [rsp+58h] [rbp-1A0h]
  char v58; // [rsp+8Fh] [rbp-169h]
  _DWORD *v59; // [rsp+90h] [rbp-168h] BYREF
  char v60[8]; // [rsp+98h] [rbp-160h] BYREF
  char v61[8]; // [rsp+A0h] [rbp-158h] BYREF
  char v62[8]; // [rsp+A8h] [rbp-150h] BYREF
  char v63[8]; // [rsp+B0h] [rbp-148h] BYREF
  char v64[8]; // [rsp+B8h] [rbp-140h] BYREF
  __int64 v65; // [rsp+C0h] [rbp-138h] BYREF
  volatile signed __int32 *v66; // [rsp+C8h] [rbp-130h] BYREF
  __int64 v67; // [rsp+D0h] [rbp-128h] BYREF
  char v68[8]; // [rsp+D8h] [rbp-120h] BYREF
  char v69[8]; // [rsp+E0h] [rbp-118h] BYREF
  _DWORD *v70; // [rsp+E8h] [rbp-110h] BYREF
  volatile signed __int32 *v71; // [rsp+F0h] [rbp-108h] BYREF
  char v72[8]; // [rsp+F8h] [rbp-100h] BYREF
  __m128i v73; // [rsp+100h] [rbp-F8h] BYREF
  __int64 v74; // [rsp+110h] [rbp-E8h]
  volatile signed __int32 *v75[4]; // [rsp+120h] [rbp-D8h] BYREF
  volatile signed __int32 *v76; // [rsp+140h] [rbp-B8h] BYREF
  __int64 v77; // [rsp+148h] [rbp-B0h]
  char *v78; // [rsp+150h] [rbp-A8h]
  __m128i v79; // [rsp+160h] [rbp-98h] BYREF
  __int64 v80; // [rsp+170h] [rbp-88h]
  __int64 v81; // [rsp+180h] [rbp-78h] BYREF
  __int64 v82; // [rsp+188h] [rbp-70h]
  __int64 v83; // [rsp+190h] [rbp-68h]
  __int64 v84; // [rsp+1A0h] [rbp-58h] BYREF
  __int64 v85; // [rsp+1A8h] [rbp-50h]
  char *v86; // [rsp+1B0h] [rbp-48h]

  v1 = QArrayData::shared_null;
  v59 = QArrayData::shared_null;
  QMetaObject::tr(
    (QMetaObject *)&v67,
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
  tunnel::getStateText((tunnel *)v68);
  QString::arg(&v66, &v67, v68, 0, 32);
  v53 = (char *)this + 128;
  tunnelConfig::getTunnelRemoteURI((tunnelConfig *)v69, (__int64)this + 128, v2);
  QString::arg(&v65, &v66, v69, 0, 32);
  v3 = *((QWebSocket **)this + 25);
  if ( !v3 )
  {
    v70 = QArrayData::shared_null;
    v5 = QArrayData::shared_null;
LABEL_45:
    v71 = QArrayData::shared_null;
    v58 = 0;
    goto LABEL_4;
  }
  v4 = QWebSocket::peerPort(v3);
  QString::number((QString *)&v70, v4, 10);
  if ( !*((_QWORD *)this + 25) )
  {
    v5 = v70;
    goto LABEL_45;
  }
  QWebSocket::peerAddress((QWebSocket *)v72);
  QHostAddress::toString((QHostAddress *)&v71);
  v58 = 1;
  v5 = v70;
  v1 = v71;
LABEL_4:
  v6 = (volatile signed __int32 *)(int)v5[1];
  v7 = (_DWORD *)((char *)v5 + *((_QWORD *)v5 + 2));
  v8 = *(int *)(v65 + 4);
  v9 = *(_QWORD *)(v65 + 16) + v65;
  v75[1] = v6;
  LOBYTE(v75[0]) = 2;
  v75[2] = v7;
  v10 = *((int *)v1 + 1);
  v11 = (char *)v1 + *((_QWORD *)v1 + 2);
  LOBYTE(v76) = 2;
  v77 = v10;
  v78 = v11;
  v74 = 0;
  v73 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)&v76, (__m128i)(unsigned __int64)v75);
  QtPrivate::argToQString(v64, v8, v9, 2, &v73);
  QString::arg(v63, v64, *((_QWORD *)this + 8), 0, 10, 32);
  QString::arg(v62, v63, *((_QWORD *)this + 6), 0, 10, 32);
  QString::arg(v61, v62, *((_QWORD *)this + 7), 0, 10, 32);
  QString::QString((QString *)&v79, "ClientAddress");
  v84 = QJsonObject::operator[](v53, &v79);
  v85 = v12;
  QJsonValueRef::toString((QJsonValueRef *)&v81);
  QHostAddress::QHostAddress((QHostAddress *)v75, (const QString *)&v81);
  QString::~QString(&v81);
  QString::~QString(&v79);
  QHostAddress::toString((QHostAddress *)&v73);
  QString::arg(v60, v61, &v73, 0, 32);
  QString::QString((QString *)&v79, "GatewayAddress");
  v84 = QJsonObject::operator[](v53, &v79);
  v85 = v13;
  QJsonValueRef::toString((QJsonValueRef *)&v81);
  QHostAddress::QHostAddress((QHostAddress *)&v76, (const QString *)&v81);
  QString::~QString(&v81);
  QString::~QString(&v79);
  QHostAddress::toString((QHostAddress *)&v84);
  QString::arg(&v81, v60, &v84, 0, 32);
  QString::append((QString *)&v59, (const QString *)&v81);
  QString::~QString(&v81);
  QString::~QString(&v84);
  QHostAddress::~QHostAddress((QHostAddress *)&v76);
  QString::~QString(v60);
  QString::~QString(&v73);
  QHostAddress::~QHostAddress((QHostAddress *)v75);
  QString::~QString(v61);
  QString::~QString(v62);
  QString::~QString(v63);
  QString::~QString(v64);
  QString::~QString(&v71);
  if ( v58 )
    QHostAddress::~QHostAddress((QHostAddress *)v72);
  QString::~QString(&v70);
  QString::~QString(&v65);
  QString::~QString(v69);
  QString::~QString(&v66);
  QString::~QString(v68);
  QString::~QString(&v67);
  for ( i = 0; ; ++i )
  {
    v79.m128i_i64[0] = QString::fromAscii_helper((QString *)"Subnets", (const char *)7, v14);
    v81 = QJsonObject::operator[](v53, &v79);
    v82 = v40;
    QJsonValueRef::toArray((QJsonValueRef *)&v84);
    v56 = QJsonArray::size((QJsonArray *)&v84);
    QJsonArray::~QJsonArray((QJsonArray *)&v84);
    v16 = v79.m128i_i64[0];
    if ( !*(_DWORD *)v79.m128i_i64[0] )
      break;
    if ( *(_DWORD *)v79.m128i_i64[0] != -1 )
    {
      v15 = _InterlockedSub((volatile signed __int32 *)v79.m128i_i64[0], 1u);
      v16 = v79.m128i_i64[0];
      if ( !v15 )
        break;
    }
    if ( i >= v56 )
      goto LABEL_25;
LABEL_10:
    QMetaObject::tr(
      (QMetaObject *)&v66,
      (const char *)&dynamicTunnel::staticMetaObject,
      "Tunneled resource:        %1/%2\n",
      0);
    v71 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"Netmask", (const char *)7, v17);
    v70 = (_DWORD *)QString::fromAscii_helper((QString *)"Subnets", (const char *)7, v18);
    v19.m128i_i64[0] = QJsonObject::operator[](v53, &v70);
    v73 = v19;
    QJsonValueRef::toArray((QJsonValueRef *)v75);
    v76 = (volatile signed __int32 *)QJsonArray::operator[](v75, i);
    v77 = v20;
    QJsonValueRef::toObject((QJsonValueRef *)&v79);
    v81 = QJsonObject::operator[](&v79, &v71);
    v82 = v21;
    QJsonValueRef::toValue((QJsonValueRef *)&v84);
    QJsonValue::toString((QJsonValue *)v72);
    QJsonValue::~QJsonValue((QJsonValue *)&v84);
    QHostAddress::QHostAddress((QHostAddress *)v68, (const QString *)v72);
    QString::~QString(v72);
    QJsonObject::~QJsonObject((QJsonObject *)&v79);
    QJsonArray::~QJsonArray((QJsonArray *)v75);
    QString::~QString(&v70);
    v22 = v71;
    if ( !*v71 || *v71 != -1 && (v23 = _InterlockedSub(v71, 1u), v22 = v71, !v23) )
      QArrayData::deallocate(v22, 2, 8);
    QHostAddress::toString((QHostAddress *)&v67);
    v71 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"Network", (const char *)7, v24);
    v70 = (_DWORD *)QString::fromAscii_helper((QString *)"Subnets", (const char *)7, v25);
    v26.m128i_i64[0] = QJsonObject::operator[](v53, &v70);
    v73 = v26;
    QJsonValueRef::toArray((QJsonValueRef *)v75);
    v76 = (volatile signed __int32 *)QJsonArray::operator[](v75, i);
    v77 = v27;
    QJsonValueRef::toObject((QJsonValueRef *)&v79);
    v81 = QJsonObject::operator[](&v79, &v71);
    v82 = v28;
    QJsonValueRef::toValue((QJsonValueRef *)&v84);
    QJsonValue::toString((QJsonValue *)v72);
    QJsonValue::~QJsonValue((QJsonValue *)&v84);
    QHostAddress::QHostAddress((QHostAddress *)v69, (const QString *)v72);
    QString::~QString(v72);
    QJsonObject::~QJsonObject((QJsonObject *)&v79);
    QJsonArray::~QJsonArray((QJsonArray *)v75);
    QString::~QString(&v70);
    QString::~QString(&v71);
    QHostAddress::toString((QHostAddress *)&v76);
    v29 = *(int *)(v67 + 4);
    v30 = *((int *)v66 + 1);
    v31 = (char *)v66 + *((_QWORD *)v66 + 2);
    v83 = *(_QWORD *)(v67 + 16) + v67;
    LOBYTE(v81) = 2;
    v82 = v29;
    v32 = *((int *)v76 + 1);
    v33 = (char *)v76 + *((_QWORD *)v76 + 2);
    LOBYTE(v84) = 2;
    v86 = v33;
    v85 = v32;
    v80 = 0;
    v79 = _mm_unpacklo_epi64((__m128i)(unsigned __int64)&v84, (__m128i)(unsigned __int64)&v81);
    QtPrivate::argToQString(v75, v30, v31, 2, &v79);
    QString::append((QString *)&v59, (const QString *)v75);
    v34 = v75[0];
    if ( !*v75[0] || *v75[0] != -1 && (v35 = _InterlockedSub(v75[0], 1u), v34 = v75[0], !v35) )
      QArrayData::deallocate(v34, 2, 8);
    v36 = v76;
    if ( !*v76 || *v76 != -1 && (v37 = _InterlockedSub(v76, 1u), v36 = v76, !v37) )
      QArrayData::deallocate(v36, 2, 8);
    QHostAddress::~QHostAddress((QHostAddress *)v69);
    QString::~QString(&v67);
    QHostAddress::~QHostAddress((QHostAddress *)v68);
    v38 = v66;
    if ( *v66 )
    {
      if ( *v66 == -1 )
        continue;
      v39 = _InterlockedSub(v66, 1u);
      v38 = v66;
      if ( v39 )
        continue;
    }
    QArrayData::deallocate(v38, 2, 8);
  }
  QArrayData::deallocate(v16, 2, 8);
  if ( i < v56 )
    goto LABEL_10;
LABEL_25:
  v42 = 0;
  while ( 2 )
  {
    v79.m128i_i64[0] = QString::fromAscii_helper((QString *)"DNSs", (const char *)4, v41);
    v81 = QJsonObject::operator[](v53, &v79);
    v82 = v48;
    QJsonValueRef::toArray((QJsonValueRef *)&v84);
    v55 = QJsonArray::size((QJsonArray *)&v84);
    QJsonArray::~QJsonArray((QJsonArray *)&v84);
    v44 = v79.m128i_i64[0];
    if ( *(_DWORD *)v79.m128i_i64[0] )
    {
      if ( *(_DWORD *)v79.m128i_i64[0] == -1
        || (v43 = _InterlockedSub((volatile signed __int32 *)v79.m128i_i64[0], 1u), v44 = v79.m128i_i64[0], v43) )
      {
        if ( v42 >= v55 )
          break;
        goto LABEL_29;
      }
    }
    QArrayData::deallocate(v44, 2, 8);
    if ( v42 < v55 )
    {
LABEL_29:
      QMetaObject::tr(
        (QMetaObject *)v72,
        (const char *)&dynamicTunnel::staticMetaObject,
        "DNS:                      %1\n",
        0);
      v73.m128i_i64[0] = QString::fromAscii_helper((QString *)"DNSs", (const char *)4, v45);
      v76 = (volatile signed __int32 *)QJsonObject::operator[](v53, &v73);
      v77 = v46;
      QJsonValueRef::toArray((QJsonValueRef *)&v79);
      v81 = QJsonArray::operator[](&v79, v42);
      v82 = v47;
      QJsonValueRef::toValue((QJsonValueRef *)&v84);
      QJsonValue::toString((QJsonValue *)v75);
      QJsonValue::~QJsonValue((QJsonValue *)&v84);
      QHostAddress::QHostAddress((QHostAddress *)&v84, (const QString *)v75);
      QString::~QString(v75);
      QJsonArray::~QJsonArray((QJsonArray *)&v79);
      QString::~QString(&v73);
      QHostAddress::toString((QHostAddress *)&v81);
      QString::arg(&v79, v72, &v81, 0, 32);
      QString::append((QString *)&v59, (const QString *)&v79);
      ++v42;
      QString::~QString(&v79);
      QString::~QString(&v81);
      QHostAddress::~QHostAddress((QHostAddress *)&v84);
      QString::~QString(v72);
      continue;
    }
    break;
  }
  if ( *((_QWORD *)this + 37) )
  {
    QMetaObject::tr(
      (QMetaObject *)&v84,
      (const char *)&dynamicTunnel::staticMetaObject,
      "Ping min/avg/max:         %1/%2/%3 ms\n",
      0);
    QString::arg(&v81, &v84, *((_QWORD *)this + 38), 0, 10, 32);
    v51 = *((_QWORD *)this + 37);
    v52 = (double)(int)v51;
    if ( v51 < 0 )
      v52 = (double)(int)(*((_DWORD *)this + 74) & 1 | (*((_QWORD *)this + 37) >> 1))
          + (double)(int)(*((_DWORD *)this + 74) & 1 | (*((_QWORD *)this + 37) >> 1));
    QString::arg(&v79, &v81, 0, 102, 2, 32, *((double *)this + 36) / v52);
    QString::arg(&v76, &v79, *((_QWORD *)this + 39), 0, 10, 32);
    QString::append((QString *)&v59, (const QString *)&v76);
    QString::~QString(&v76);
    QString::~QString(&v79);
    QString::~QString(&v81);
  }
  else
  {
    QMetaObject::tr(
      (QMetaObject *)&v84,
      (const char *)&dynamicTunnel::staticMetaObject,
      "Ping min/avg/max:         N/A\n",
      0);
    QString::append((QString *)&v59, (const QString *)&v84);
  }
  QString::~QString(&v84);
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
  QString::~QString(&v59);
}
