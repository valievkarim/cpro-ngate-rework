// EA 0x508cf0 _ZN10vpnSession17getVPNStateStringENS_5stateE
QMetaObject *__fastcall vpnSession::getVPNStateString(QMetaObject *a1, __int64 a2)
{
  switch ( a2 )
  {
    case 0LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "VPN Offline", 0);
      break;
    case 1LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Resolving gateway", 0);
      break;
    case 2LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Logging into gateway", 0);
      break;
    case 3LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Awaiting credentials", 0);
      break;
    case 4LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Awaiting certificate", 0);
      break;
    case 5LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Awaiting decision on CRL", 0);
      break;
    case 6LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Awaiting One-Time-Password", 0);
      break;
    case 7LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Extra Autorization", 0);
      break;
    case 8LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Starting VPN tunnels", 0);
      break;
    case 9LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "VPN Online", 0);
      break;
    case 10LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Stopping VPN tunnels", 0);
      break;
    case 11LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Logging out of gateway", 0);
      break;
    case 12LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Restoring VPN session", 0);
      break;
    case 13LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Refreshing VPN config", 0);
      break;
    case 14LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Reconnecting VPN tunnels", 0);
      break;
    case 15LL:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Changing password", 0);
      break;
    default:
      QMetaObject::tr(a1, (const char *)&vpnSession::staticMetaObject, "Unknown status", 0);
      break;
  }
  return a1;
}
