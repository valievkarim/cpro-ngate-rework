// EA 0x501220 _ZN10vpnSession15getTunnelsStatsEv
vpnSession *__fastcall vpnSession::getTunnelsStats(vpnSession *this, const __m128i *a2)
{
  unsigned __int64 v2; // rbp
  __m128i v3; // xmm0
  __int64 v5; // rax

  v2 = (unsigned __int64)&a2[1];
  if ( ((unsigned __int8)a2 & 1) != 0 )
  {
    v3 = _mm_loadu_si128(a2 + 2);
    *((_QWORD *)this + 2) = a2[3].m128i_i64[0];
    *(__m128i *)this = v3;
  }
  else
  {
    v2 |= 1u;
    QReadWriteLock::lockForRead((QReadWriteLock *)((unsigned __int64)&a2[1] & 0xFFFFFFFFFFFFFFFELL));
    v5 = a2[3].m128i_i64[0];
    *(__m128i *)this = _mm_loadu_si128(a2 + 2);
    *((_QWORD *)this + 2) = v5;
  }
  QReadWriteLock::unlock((QReadWriteLock *)(v2 & 0xFFFFFFFFFFFFFFFELL));
  return this;
}
