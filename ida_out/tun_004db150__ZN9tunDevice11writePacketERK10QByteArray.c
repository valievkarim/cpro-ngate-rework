// EA 0x4db150 _ZN9tunDevice11writePacketERK10QByteArray
__int64 __fastcall tunDevice::writePacket(tunDevice *this, const QByteArray *a2)
{
  QSocketNotifier *v2; // rdi
  __int64 v4; // rax
  __int64 v5; // rax
  __int64 v6; // [rsp+8h] [rbp-40h] BYREF
  __int64 v7; // [rsp+10h] [rbp-38h]
  __int64 v8; // [rsp+18h] [rbp-30h]
  __int64 v9; // [rsp+20h] [rbp-28h]
  char *v10; // [rsp+28h] [rbp-20h]

  if ( *(_DWORD *)(*((_QWORD *)this + 10) + 12LL) - *(_DWORD *)(*((_QWORD *)this + 10) + 8LL) > 1023 )
  {
    v7 = 2;
    v10 = "default";
    v8 = 0;
    v9 = 0;
    QMessageLogger::critical((QMessageLogger *)&v6);
    v4 = v6;
    if ( *(int *)(v6 + 40) > 1 )
      *(_DWORD *)(v6 + 72) |= 1u;
    *(_BYTE *)(v4 + 32) = 0;
    QDebug::operator<<(&v6, "Packet queue full, droping packet");
    QDebug::~QDebug((QDebug *)&v6);
    return 1;
  }
  else
  {
    QList<QByteArray>::append((char *)this + 80, a2);
    if ( *(_DWORD *)(*((_QWORD *)this + 10) + 12LL) - *(_DWORD *)(*((_QWORD *)this + 10) + 8LL) == 1 )
    {
      v2 = *((QSocketNotifier **)this + 15);
      if ( v2 )
      {
        QSocketNotifier::setEnabled(v2, 1);
        return 1;
      }
      else
      {
        v7 = 2;
        v10 = "default";
        v8 = 0;
        v9 = 0;
        QMessageLogger::critical((QMessageLogger *)&v6);
        v5 = v6;
        if ( *(int *)(v6 + 40) > 1 )
          *(_DWORD *)(v6 + 72) |= 1u;
        *(_BYTE *)(v5 + 32) = 0;
        QDebug::operator<<(&v6, "Unable to set");
        QDebug::~QDebug((QDebug *)&v6);
        return 0;
      }
    }
    else
    {
      return 1;
    }
  }
}
