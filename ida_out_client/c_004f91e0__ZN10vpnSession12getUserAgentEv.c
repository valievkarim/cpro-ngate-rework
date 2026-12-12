// EA 0x4f91e0 _ZN10vpnSession12getUserAgentEv
vpnSession *__fastcall vpnSession::getUserAgent(vpnSession *this)
{
  volatile signed __int32 *v2; // rax
  __int64 v3; // rcx
  __int64 v4; // rsi
  __int64 v5; // rdx
  __int64 v6; // rcx
  unsigned __int64 v7; // rax
  __m128 v8; // xmm0
  int v9; // edx
  int v10; // edx
  __m128 v11; // xmm0
  __int64 v12; // rdi
  __int64 v13; // rsi
  __int64 v14; // r9
  __int64 v15; // rdx
  __int64 v16; // rsi
  __int64 v17; // rcx
  __int64 v18; // rcx
  __int64 v19; // rax
  __int64 v20; // rax
  QCoreApplication *v22; // [rsp+0h] [rbp-158h] BYREF
  void *v23; // [rsp+8h] [rbp-150h]
  void *v24; // [rsp+10h] [rbp-148h]
  _QWORD *v25; // [rsp+18h] [rbp-140h] BYREF
  void *v26; // [rsp+20h] [rbp-138h] BYREF
  __int64 v27; // [rsp+28h] [rbp-130h] BYREF
  __int64 v28; // [rsp+30h] [rbp-128h] BYREF
  __int64 v29; // [rsp+38h] [rbp-120h] BYREF
  __m128 v30; // [rsp+40h] [rbp-118h] BYREF
  __int64 v31; // [rsp+50h] [rbp-108h]
  _QWORD v32[4]; // [rsp+60h] [rbp-F8h] BYREF
  _QWORD v33[4]; // [rsp+80h] [rbp-D8h] BYREF
  char v34[8]; // [rsp+A0h] [rbp-B8h] BYREF
  __int64 v35; // [rsp+A8h] [rbp-B0h]
  __int64 v36; // [rsp+B0h] [rbp-A8h]
  _QWORD v37[4]; // [rsp+C0h] [rbp-98h] BYREF
  _QWORD v38[4]; // [rsp+E0h] [rbp-78h] BYREF
  __m128 v39; // [rsp+100h] [rbp-58h] BYREF
  _QWORD *v40; // [rsp+110h] [rbp-48h]
  __int64 v41; // [rsp+118h] [rbp-40h]

  v2 = (volatile signed __int32 *)vpnSession::mUserAgent;
  if ( !*(_DWORD *)(vpnSession::mUserAgent + 4LL) )
  {
    v26 = &QListData::shared_null;
    v37[0] = QString::fromAscii_helper((QString *)"%1 %2", (const char *)5, 0);
    QSysInfo::currentCpuArchitecture((QSysInfo *)v38);
    QSysInfo::kernelType((QSysInfo *)&v39);
    v3 = *(int *)(v38[0] + 4LL);
    v4 = *(int *)(v37[0] + 4LL);
    v5 = *(_QWORD *)(v37[0] + 16LL) + v37[0];
    v32[2] = *(_QWORD *)(v38[0] + 16LL) + v38[0];
    LOBYTE(v32[0]) = 2;
    v32[1] = v3;
    v6 = *(int *)(v39.m128_u64[0] + 4);
    v7 = *(_QWORD *)(v39.m128_u64[0] + 16) + v39.m128_u64[0];
    LOBYTE(v33[0]) = 2;
    v33[2] = v7;
    v22 = (QCoreApplication *)v32;
    v33[1] = v6;
    v31 = 0;
    v8 = _mm_loadh_ps((const double *)&v22);
    v24 = &v30;
    v30 = v8;
    QtPrivate::argToQString(v34, v4, v5, 2, &v30);
    QList<QString>::append(&v26, v34);
    QString::~QString(v34);
    QString::~QString(&v39);
    QString::~QString(v38);
    v25 = v37;
    QString::~QString(v37);
    QSysInfo::prettyProductName((QSysInfo *)&v39);
    LODWORD(v23) = QString::compare_helper(
                     *(_QWORD *)(v39.m128_u64[0] + 16) + v39.m128_u64[0],
                     *(unsigned int *)(v39.m128_u64[0] + 4),
                     "unknown",
                     0xFFFFFFFFLL,
                     1);
    QString::~QString(&v39);
    if ( (_DWORD)v23 )
    {
      QSysInfo::prettyProductName((QSysInfo *)&v39);
      QList<QString>::append(&v26, &v39);
      QString::~QString(&v39);
    }
    v28 = QString::fromAscii_helper((QString *)"%1/%2 (%3)", (const char *)0xA, v9);
    v30.m128_u64[0] = QString::fromAscii_helper((QString *)"; ", (const char *)2, v10);
    v23 = &v29;
    QtPrivate::QStringList_join((QString *)&v29);
    QCoreApplication::applicationVersion(v22);
    QCoreApplication::applicationName((QCoreApplication *)v33);
    v11 = _mm_loadh_ps((const double *)&v25);
    v12 = *(int *)(v29 + 4);
    v13 = *(_QWORD *)(v29 + 16) + v29;
    v14 = *(int *)(v28 + 4);
    v15 = *(_QWORD *)(v28 + 16) + v28;
    LOBYTE(v38[0]) = 2;
    v38[1] = v12;
    v38[2] = v13;
    v16 = *(int *)(v32[0] + 4LL);
    v17 = *(_QWORD *)(v32[0] + 16LL) + v32[0];
    LOBYTE(v37[0]) = 2;
    v37[1] = v16;
    v37[2] = v17;
    v18 = *(int *)(v33[0] + 4LL);
    v19 = *(_QWORD *)(v33[0] + 16LL) + v33[0];
    v34[0] = 2;
    v35 = v18;
    v36 = v19;
    v41 = 0;
    v40 = v38;
    v39 = v11;
    QtPrivate::argToQString(&v27, v14, v15, 3, &v39);
    v20 = vpnSession::mUserAgent;
    vpnSession::mUserAgent = v27;
    v27 = v20;
    QString::~QString(&v27);
    QString::~QString(v33);
    QString::~QString(v22);
    QString::~QString(v23);
    QString::~QString(v24);
    QString::~QString(&v28);
    QList<QString>::~QList(&v26);
    v2 = (volatile signed __int32 *)vpnSession::mUserAgent;
  }
  *(_QWORD *)this = v2;
  if ( (unsigned int)(*v2 + 1) > 1 )
    _InterlockedAdd(v2, 1u);
  return this;
}
