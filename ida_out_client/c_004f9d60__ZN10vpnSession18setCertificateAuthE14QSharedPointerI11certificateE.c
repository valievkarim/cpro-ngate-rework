// EA 0x4f9d60 _ZN10vpnSession18setCertificateAuthE14QSharedPointerI11certificateE
void __fastcall vpnSession::setCertificateAuth(vpnSession *this, const __m128i *a2)
{
  volatile signed __int32 *v2; // rax
  __m128i v3; // xmm0
  __int64 v4; // rbp

  v2 = (volatile signed __int32 *)a2->m128i_i64[1];
  v3 = _mm_loadl_epi64(a2);
  if ( v2 )
  {
    _InterlockedAdd(v2, 1u);
    _InterlockedAdd(v2 + 1, 1u);
  }
  v4 = *((_QWORD *)this + 24);
  *(__m128i *)((char *)this + 184) = _mm_unpacklo_epi64(v3, (__m128i)(unsigned __int64)v2);
  if ( !v4 )
    goto LABEL_7;
  if ( !_InterlockedSub((volatile signed __int32 *)(v4 + 4), 1u) )
    (*(void (__fastcall **)(__int64))(v4 + 8))(v4);
  if ( !_InterlockedSub((volatile signed __int32 *)v4, 1u) )
  {
    operator delete((void *)v4);
    vpnSession::login(this);
  }
  else
  {
LABEL_7:
    vpnSession::login(this);
  }
}
