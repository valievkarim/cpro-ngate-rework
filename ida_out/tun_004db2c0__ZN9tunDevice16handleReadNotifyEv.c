// EA 0x4db2c0 _ZN9tunDevice16handleReadNotifyEv
__int64 __fastcall tunDevice::handleReadNotify(tunDevice *this)
{
  char *v2; // rbx
  signed __int32 v3; // et0
  __int64 v4; // rdi
  int v5; // eax
  int *v6; // rbx
  void **v7; // r8
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // r13
  char *v12; // rax
  __int64 v13; // rax
  __int64 v14; // [rsp+8h] [rbp-50h] BYREF
  __int64 v15; // [rsp+10h] [rbp-48h] BYREF
  __int64 v16; // [rsp+18h] [rbp-40h]
  __int64 v17; // [rsp+20h] [rbp-38h]
  char *v18; // [rsp+28h] [rbp-30h]

  v2 = (char *)this + 128;
  do
  {
    v5 = read(*((_DWORD *)this + 24), v2, 0x800u);
    if ( v5 < 0 )
    {
      v6 = __errno_location();
      if ( *v6 == 11 )
        return QMetaObject::activate(this, (QObject *)&tunDevice::staticMetaObject, nullptr, 0, v7);
      v15 = 2;
      v18 = "default";
      v16 = 0;
      v17 = 0;
      QMessageLogger::debug((QMessageLogger *)&v14);
      v10 = v14;
      if ( *(int *)(v14 + 40) > 1 )
        *(_DWORD *)(v14 + 72) |= 1u;
      *(_BYTE *)(v10 + 32) = 0;
      v11 = QDebug::operator<<(&v14, "Error read from TUN device (");
      v12 = strerror(*v6);
      v13 = QDebug::operator<<(v11, v12);
      QDebug::operator<<(v13, ")");
      goto LABEL_14;
    }
    if ( !v5 )
    {
      v15 = 2;
      v18 = "default";
      v16 = 0;
      v17 = 0;
      QMessageLogger::debug((QMessageLogger *)&v14);
      v9 = v14;
      if ( *(int *)(v14 + 40) > 1 )
        *(_DWORD *)(v14 + 72) |= 1u;
      *(_BYTE *)(v9 + 32) = 0;
      QDebug::operator<<(&v14, "EOF while read from TUN device");
LABEL_14:
      QDebug::~QDebug((QDebug *)&v14);
      return QMetaObject::activate(this, (QObject *)&tunDevice::staticMetaObject, nullptr, 0, v7);
    }
    QByteArray::QByteArray((QByteArray *)&v15, v2, v5);
    QList<QByteArray>::append((char *)this + 88, &v15);
    v4 = v15;
    if ( *(_DWORD *)v15 )
    {
      if ( *(_DWORD *)v15 == -1 )
        continue;
      v3 = _InterlockedSub((volatile signed __int32 *)v15, 1u);
      v4 = v15;
      if ( v3 )
        continue;
    }
    QArrayData::deallocate(v4, 1, 8);
  }
  while ( *(_DWORD *)(*((_QWORD *)this + 11) + 12LL) - *(_DWORD *)(*((_QWORD *)this + 11) + 8LL) <= 1023 );
  QSocketNotifier::setEnabled(*((QSocketNotifier **)this + 14), 0);
  return QMetaObject::activate(this, (QObject *)&tunDevice::staticMetaObject, nullptr, 0, v7);
}
