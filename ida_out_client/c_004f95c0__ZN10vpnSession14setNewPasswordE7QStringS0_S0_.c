// EA 0x4f95c0 _ZN10vpnSession14setNewPasswordE7QStringS0_S0_
__int64 __fastcall vpnSession::setNewPassword(
        __int64 a1,
        volatile signed __int32 **a2,
        volatile signed __int32 **a3,
        volatile signed __int32 **a4)
{
  volatile signed __int32 *v4; // rcx
  volatile signed __int32 *v5; // rdx
  volatile signed __int32 *v6; // rdx
  volatile signed __int32 *v7; // rdi
  signed __int32 v8; // et0
  volatile signed __int32 *v9; // rdi
  __int64 result; // rax
  signed __int32 v11; // et0
  volatile signed __int32 *v12; // [rsp+8h] [rbp-40h] BYREF
  volatile signed __int32 *v13; // [rsp+10h] [rbp-38h] BYREF
  _QWORD v14[6]; // [rsp+18h] [rbp-30h] BYREF

  v4 = *a4;
  v12 = v4;
  if ( (unsigned int)(*v4 + 1) > 1 )
    _InterlockedAdd(v4, 1u);
  v5 = *a3;
  v13 = v5;
  if ( (unsigned int)(*v5 + 1) > 1 )
    _InterlockedAdd(v5, 1u);
  v6 = *a2;
  v14[0] = v6;
  if ( (unsigned int)(*v6 + 1) > 1 )
    _InterlockedAdd(v6, 1u);
  vpnSession::changePassword(a1, v14, &v13, &v12);
  QString::~QString(v14);
  v7 = v13;
  if ( !*v13 || *v13 != -1 && (v8 = _InterlockedSub(v13, 1u), v7 = v13, !v8) )
  {
    QArrayData::deallocate(v7, 2, 8);
    v9 = v12;
    result = *(unsigned int *)v12;
    if ( (_DWORD)result )
      goto LABEL_11;
    return QArrayData::deallocate(v9, 2, 8);
  }
  v9 = v12;
  result = *(unsigned int *)v12;
  if ( !(_DWORD)result )
    return QArrayData::deallocate(v9, 2, 8);
LABEL_11:
  if ( (_DWORD)result != -1 )
  {
    v11 = _InterlockedSub(v9, 1u);
    v9 = v12;
    if ( !v11 )
      return QArrayData::deallocate(v9, 2, 8);
  }
  return result;
}
