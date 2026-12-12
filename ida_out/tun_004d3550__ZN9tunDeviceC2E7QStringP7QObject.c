// EA 0x4d3550 _ZN9tunDeviceC2E7QStringP7QObject
// Alternative name is '_ZN9tunDeviceC1E7QStringP7QObject'
_DWORD *__fastcall tunDevice::tunDevice(__int64 a1, volatile signed __int32 **a2, QObject *a3)
{
  __m128i v3; // xmm0
  __m128i v4; // xmm2
  volatile signed __int32 *v5; // rdx
  __m128 v6; // xmm1
  __m128i si128; // xmm3
  __m128 v9; // xmm0
  __m128i v10[4]; // [rsp+0h] [rbp-48h] BYREF

  QThread::QThread((QThread *)a1, a3);
  *(_DWORD *)(a1 + 28) = -1;
  *(_QWORD *)a1 = &off_CBCA98;
  *(_QWORD *)(a1 + 16) = QListData::shared_null;
  *(_WORD *)(a1 + 24) = 0;
  routeTable::load((routeTable *)(a1 + 16));
  v3 = _mm_loadl_epi64((const __m128i *)&QArrayData::shared_null);
  v4 = _mm_unpacklo_epi64(_mm_loadl_epi64((const __m128i *)&QListData::shared_null), v3);
  *(_QWORD *)(a1 + 56) = v3.m128i_i64[0];
  *(__m128i *)(a1 + 40) = v4;
  v5 = *a2;
  v10[0] = v4;
  *(_QWORD *)(a1 + 64) = v5;
  if ( (unsigned int)(*v5 + 1) > 1 )
    _InterlockedAdd(v5, 1u);
  *(_QWORD *)(a1 + 2176) = v3.m128i_i64[0];
  v6 = _mm_loadh_ps((const double *)&QListData::shared_null);
  *(_QWORD *)(a1 + 88) = QListData::shared_null;
  *(__m128 *)(a1 + 72) = v6;
  QHostAddress::QHostAddress((QHostAddress *)(a1 + 2192));
  QHostAddress::QHostAddress((QHostAddress *)(a1 + 2200));
  QHostAddress::QHostAddress((QHostAddress *)(a1 + 2208));
  si128 = _mm_load_si128(v10);
  *(_BYTE *)(a1 + 2272) = 0;
  *(_DWORD *)(a1 + 96) = -1;
  v9 = _mm_loadh_ps((const double *)&QListData::shared_null);
  *(_BYTE *)(a1 + 2184) = 0;
  *(__m128 *)(a1 + 2224) = v9;
  *(_QWORD *)(a1 + 2264) = QListData::shared_null;
  *(_BYTE *)(a1 + 2221) = 0;
  *(__m128i *)(a1 + 2248) = si128;
  *(_OWORD *)(a1 + 112) = 0;
  return QListData::shared_null;
}
