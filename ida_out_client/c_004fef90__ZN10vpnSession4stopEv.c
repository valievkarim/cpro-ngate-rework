// EA 0x4fef90 _ZN10vpnSession4stopEv
void __fastcall vpnSession::stop(vpnSession *this, int a2)
{
  __int64 v2; // rbx
  __int64 v3; // rbp
  __int64 v4; // rax
  volatile __int32 *v6; // rbx
  __int64 v7; // rax
  __int64 v8; // rax
  int *v9; // rdi
  __int64 v10; // rdi
  __int64 v11; // rax
  __int64 v12; // rax
  QHostInfo *v13; // rdi
  __int64 v14; // rax
  __int64 v15; // rax
  __int64 v16; // rdi
  __int64 v17; // rax
  __int64 v18; // rax
  __int64 v19; // rax
  __int64 v20; // rax
  __int64 v21; // rdi
  __int64 v22; // rax
  __int64 v23; // rax
  __int64 v24; // rdi
  __int64 v25; // rax
  __int64 v26; // rax
  __int64 v27; // rax
  __int64 v28; // rax
  __int64 v29; // rax
  __int64 v30; // rax
  __int64 v31; // rax
  __int64 v32; // rax
  __int64 v33; // rax
  __int64 v34; // rax
  __int64 v35; // [rsp+0h] [rbp-70h] BYREF
  _BYTE v36[8]; // [rsp+8h] [rbp-68h] BYREF
  _BYTE v37[8]; // [rsp+10h] [rbp-60h] BYREF
  __int64 v38; // [rsp+18h] [rbp-58h] BYREF
  __int64 v39; // [rsp+20h] [rbp-50h]
  __int64 v40; // [rsp+28h] [rbp-48h]
  char *v41; // [rsp+30h] [rbp-40h]
  __int64 v42; // [rsp+40h] [rbp-30h]
  __int64 v43; // [rsp+48h] [rbp-28h]

  v4 = *((unsigned int *)this + 6);
  v43 = v3;
  v42 = v2;
  v6 = (volatile __int32 *)((char *)this + 24);
  switch ( v4 )
  {
    case 0LL:
      v38 = 2;
      v41 = "default";
      v39 = 0;
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v33 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v33 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v34 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(v34, "VPN session already in offline state. Unable to close it again.");
      goto LABEL_12;
    case 1LL:
      v13 = (QHostInfo *)*((unsigned int *)this + 26);
      if ( (int)v13 >= 0 )
      {
        QHostInfo::abortHostLookup(v13, a2);
        *((_DWORD *)this + 26) = -1;
      }
      v38 = 2;
      v39 = 0;
      v41 = "default";
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v14 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v14 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v15 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(v15, "VPN session termination requested while resolving gate address. VPN session closed.");
      QString::~QString(v36);
      QString::~QString(v37);
      QDebug::~QDebug((QDebug *)&v35);
      LODWORD(v38) = 4;
      QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v38);
      goto LABEL_18;
    case 2LL:
      v16 = *((_QWORD *)this + 31);
      if ( v16 )
        (*(void (__fastcall **)(__int64))(*(_QWORD *)v16 + 232LL))(v16);
      v38 = 2;
      v39 = 0;
      v41 = "default";
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v17 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v17 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v18 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(v18, "VPN session termination requested while gate login in progress. VPN session closed.");
      goto LABEL_38;
    case 3LL:
      v38 = 2;
      v41 = "default";
      v39 = 0;
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v19 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v19 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v20 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(
        v20,
        "VPN session termination requested while awaiting credentials input from user. VPN session closed.");
      goto LABEL_27;
    case 4LL:
      v38 = 2;
      v41 = "default";
      v39 = 0;
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v29 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v29 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v30 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(
        v30,
        "VPN session termination requested while awaiting certificate choosing from user. VPN session closed.");
      goto LABEL_27;
    case 5LL:
      v38 = 2;
      v41 = "default";
      v39 = 0;
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v31 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v31 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v32 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(
        v32,
        "VPN session termination requested while awaiting decision on CRL error from user. VPN session closed.");
      goto LABEL_27;
    case 6LL:
      v38 = 2;
      v41 = "default";
      v39 = 0;
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v27 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v27 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v28 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(
        v28,
        "VPN session termination requested while awaiting OTP input from user. VPN session closed.");
LABEL_27:
      QString::~QString(v36);
      QString::~QString(v37);
      QDebug::~QDebug((QDebug *)&v35);
      goto LABEL_18;
    case 7LL:
      v21 = *((_QWORD *)this + 31);
      if ( v21 )
        (*(void (__fastcall **)(__int64))(*(_QWORD *)v21 + 232LL))(v21);
      v38 = 2;
      v39 = 0;
      v41 = "default";
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v22 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v22 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v23 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(
        v23,
        "VPN session termination requested while extra authorization with gate in progress. VPN session closed.");
      goto LABEL_38;
    case 8LL:
    case 9LL:
    case 12LL:
    case 13LL:
    case 14LL:
      v38 = 2;
      v41 = "default";
      v39 = 0;
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v7 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v7 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v8 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(v8, "VPN session termination requested.");
      QString::~QString(v36);
      QString::~QString(v37);
      QDebug::~QDebug((QDebug *)&v35);
      v9 = *((int **)this + 49);
      if ( v9[4] >= 0 )
        QTimer::stop((QTimer *)v9);
      v10 = *((_QWORD *)this + 31);
      if ( v10 )
        (*(void (__fastcall **)(__int64))(*(_QWORD *)v10 + 232LL))(v10);
      vpnSession::destroyTunnels(this);
      return;
    case 10LL:
    case 11LL:
      v38 = 2;
      v41 = "default";
      v39 = 0;
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v11 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v11 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v12 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(v12, "VPN session already stopping. Ignoring.");
LABEL_12:
      QString::~QString(v36);
      QString::~QString(v37);
      QDebug::~QDebug((QDebug *)&v35);
      return;
    case 15LL:
      v24 = *((_QWORD *)this + 31);
      if ( v24 )
        (*(void (__fastcall **)(__int64))(*(_QWORD *)v24 + 232LL))(v24);
      v38 = 2;
      v39 = 0;
      v41 = "default";
      v40 = 0;
      QMessageLogger::debug((QMessageLogger *)&v35);
      v25 = v35;
      if ( *(int *)(v35 + 40) > 1 )
        *(_DWORD *)(v35 + 72) |= 1u;
      *(_BYTE *)(v25 + 32) = 0;
      QString::QString((QString *)v37, "  Vx%1 ");
      QString::arg(v36, v37, this, 16, 16, 48);
      v26 = QDebug::operator<<(&v35, v36);
      QDebug::operator<<(
        v26,
        "VPN session termination requested while password change is in progress. VPN session closed.");
LABEL_38:
      QString::~QString(v36);
      QString::~QString(v37);
      QDebug::~QDebug((QDebug *)&v35);
      LODWORD(v38) = 4;
      QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v38);
      if ( *((_DWORD *)this + 6) )
      {
LABEL_18:
        _InterlockedExchange(v6, 0);
        vpnSession::stateUpdated(this);
        vpnSession::stopped(this);
      }
      break;
    default:
      return;
  }
}
