// EA 0x500d80 _ZN10vpnSession15getTunnelsCountEv
__int64 __fastcall vpnSession::getTunnelsCount(vpnSession *this)
{
  volatile signed __int32 *v1; // rdi
  signed __int32 v2; // et0
  unsigned int v3; // r12d
  void *ptr; // [rsp+0h] [rbp+0h] BYREF
  volatile signed __int32 *vars8; // [rsp+8h] [rbp+8h] BYREF

  vars8 = (volatile signed __int32 *)&QArrayData::shared_null;
  ptr = &QListData::shared_null;
  qt_qFindChildren_helper(this, &vars8, &tunnel::staticMetaObject, &ptr, 1);
  v1 = vars8;
  if ( !*vars8 || *vars8 != -1 && (v2 = _InterlockedSub(vars8, 1u), v1 = vars8, !v2) )
    QArrayData::deallocate(v1, 2, 8);
  v3 = *((_DWORD *)ptr + 3) - *((_DWORD *)ptr + 2);
  if ( *(_DWORD *)ptr && (*(_DWORD *)ptr == -1 || _InterlockedSub((volatile signed __int32 *)ptr, 1u)) )
    return v3;
  QListData::dispose(ptr);
  return v3;
}
