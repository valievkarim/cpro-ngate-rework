// EA 0x50e7e0 _ZN10vpnSession15onTunnelDeletedEv
void __fastcall vpnSession::onTunnelDeleted(vpnSession *this, __int64 a2, __int64 a3, __int64 a4, void **a5)
{
  unsigned int v5; // eax
  int v6; // edx
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // rax
  __int64 v10; // rax
  int v11; // edx
  _DWORD *v12; // [rsp+0h] [rbp-78h] BYREF
  __int64 v13; // [rsp+8h] [rbp-70h] BYREF
  _BYTE v14[8]; // [rsp+10h] [rbp-68h] BYREF
  __int64 v15; // [rsp+18h] [rbp-60h] BYREF
  __int64 v16; // [rsp+20h] [rbp-58h] BYREF
  __int64 v17; // [rsp+28h] [rbp-50h]
  __int64 v18; // [rsp+30h] [rbp-48h]
  char *v19; // [rsp+38h] [rbp-40h]

  QMetaObject::activate(this, (QObject *)&vpnSession::staticMetaObject, (const QMetaObject *)7, 0, a5);
  v5 = *((_DWORD *)this + 6);
  if ( v5 == 10 )
  {
    v16 = (__int64)QArrayData::shared_null;
    v12 = QListData::shared_null;
    qt_qFindChildren_helper(this, &v16, &tunnel::staticMetaObject, &v12, 1);
    QString::~QString(&v16);
    if ( v12[3] == v12[2] )
    {
      v16 = 2;
      v19 = "default";
      v17 = 0;
      v18 = 0;
      QMessageLogger::debug((QMessageLogger *)&v13);
      v9 = v13;
      if ( *(int *)(v13 + 40) > 1 )
        *(_DWORD *)(v13 + 72) |= 1u;
      *(_BYTE *)(v9 + 32) = 0;
      QString::QString((QString *)&v15, "  Vx%1 ");
      QString::arg(v14, &v15, this, 16, 16, 48);
      v10 = QDebug::operator<<(&v13, v14);
      QDebug::operator<<(v10, "All tunnels destroyed. VPN session performing logout.");
      QString::~QString(v14);
      QString::~QString(&v15);
      QDebug::~QDebug((QDebug *)&v13);
      vpnSession::logout(this, (__int64)"All tunnels destroyed. VPN session performing logout.", v11);
    }
    QList<tunnel *>::~QList(&v12);
  }
  else
  {
    if ( v5 <= 0xA )
    {
      if ( v5 - 8 > 1 )
        return;
    }
    else if ( v5 - 12 > 2 )
    {
      return;
    }
    v16 = 2;
    v17 = 0;
    v19 = "default";
    v18 = 0;
    QMessageLogger::critical((QMessageLogger *)&v13);
    v7 = v13;
    if ( *(int *)(v13 + 40) > 1 )
      *(_DWORD *)(v13 + 72) |= 1u;
    *(_BYTE *)(v7 + 32) = 0;
    v15 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v6);
    QString::arg(v14, &v15, this, 16, 16, 48);
    v8 = QDebug::operator<<(&v13, v14);
    QDebug::operator<<(v8, "Detected unexpectedly destroyed tunnel. Stopping VPN session.");
    QString::~QString(v14);
    QString::~QString(&v15);
    QDebug::~QDebug((QDebug *)&v13);
    LODWORD(v16) = 27;
    QList<vpnSession::vpnSessionError>::append((vpnSession *)((char *)this + 368), &v16);
    vpnSession::stop(this, (int)&v16);
  }
}
