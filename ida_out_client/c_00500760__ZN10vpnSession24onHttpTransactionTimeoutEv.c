// EA 0x500760 _ZN10vpnSession24onHttpTransactionTimeoutEv
QObject *__fastcall vpnSession::onHttpTransactionTimeout(vpnSession *this)
{
  QObject *v1; // rax
  __int64 v2; // rax
  QObject *result; // rax
  QObject *v4; // rbp
  int v5; // r13d
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  __int64 v13; // rax
  __int64 v14; // rax
  __int64 v15; // rax
  __int64 v16; // rax
  __int64 v17; // [rsp+18h] [rbp-90h]
  __int64 v18; // [rsp+20h] [rbp-88h] BYREF
  _BYTE v19[8]; // [rsp+28h] [rbp-80h] BYREF
  __int64 v20; // [rsp+30h] [rbp-78h] BYREF
  _BYTE v21[8]; // [rsp+38h] [rbp-70h] BYREF
  _BYTE v22[16]; // [rsp+40h] [rbp-68h] BYREF
  __int64 v23; // [rsp+50h] [rbp-58h] BYREF
  __int64 v24; // [rsp+58h] [rbp-50h]
  __int64 v25; // [rsp+60h] [rbp-48h]
  char *v26; // [rsp+68h] [rbp-40h]

  v1 = (QObject *)QObject::sender(this);
  v2 = QMetaObject::cast((QMetaObject *)&QTimer::staticMetaObject, v1);
  result = (QObject *)QMetaObject::cast(
                        (QMetaObject *)&QNetworkReply::staticMetaObject,
                        *(QObject **)(*(_QWORD *)(v2 + 8) + 16LL));
  if ( result )
  {
    v4 = result;
    QVariant::QVariant((QVariant *)&v23, 1);
    QObject::setProperty(v4, "WatchdogTimeout", (const QVariant *)&v23);
    QVariant::~QVariant((QVariant *)&v23);
    QObject::property((QObject *)&v23, (const char *)v4);
    v5 = QVariant::toInt((QVariant *)&v23, nullptr);
    QVariant::~QVariant((QVariant *)&v23);
    if ( v5 == 3 )
    {
      v23 = 2;
      v26 = "default";
      v24 = 0;
      v25 = 0;
      QMessageLogger::critical((QMessageLogger *)&v20);
      v15 = v20;
      if ( *(int *)(v20 + 40) > 1 )
        *(_DWORD *)(v20 + 72) |= 1u;
      *(_BYTE *)(v15 + 32) = 0;
      QString::QString((QString *)v22, "  Vx%1 ");
      QString::arg(v21, v22, this, 16, 16, 48);
      v16 = QDebug::operator<<(&v20, v21);
      QDebug::operator<<(
        v16,
        "Unable to refresh config from remote gate in a reasonable time. Aborting stale transaction.");
      QString::~QString(v21);
      QString::~QString(v22);
      QDebug::~QDebug((QDebug *)&v20);
      LODWORD(v23) = 24;
      QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v23);
      return (QObject *)(*(__int64 (__fastcall **)(QObject *))(*(_QWORD *)v4 + 232LL))(v4);
    }
    if ( v5 > 3 )
    {
      if ( v5 == 4 )
      {
        v23 = 2;
        v26 = "default";
        v24 = 0;
        v25 = 0;
        QMessageLogger::critical((QMessageLogger *)&v20);
        v8 = v20;
        if ( *(int *)(v20 + 40) > 1 )
          *(_DWORD *)(v20 + 72) |= 1u;
        *(_BYTE *)(v8 + 32) = 0;
        QString::QString((QString *)v22, "  Vx%1 ");
        QString::arg(v21, v22, this, 16, 16, 48);
        v9 = QDebug::operator<<(&v20, v21);
        QDebug::operator<<(
          v9,
          "Unable to change password on remote gate in a reasonable time. Aborting stale transaction.");
        QString::~QString(v21);
        QString::~QString(v22);
        QDebug::~QDebug((QDebug *)&v20);
        LODWORD(v23) = 25;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v23);
        return (QObject *)(*(__int64 (__fastcall **)(QObject *))(*(_QWORD *)v4 + 232LL))(v4);
      }
    }
    else
    {
      if ( !v5 )
      {
        v23 = 2;
        v26 = "default";
        v24 = 0;
        v25 = 0;
        QMessageLogger::critical((QMessageLogger *)&v20);
        v10 = v20;
        if ( *(int *)(v20 + 40) > 1 )
          *(_DWORD *)(v20 + 72) |= 1u;
        *(_BYTE *)(v10 + 32) = 0;
        QString::QString((QString *)v22, "  Vx%1 ");
        QString::arg(v21, v22, this, 16, 16, 48);
        v11 = QDebug::operator<<(&v20, v21);
        QDebug::operator<<(v11, "Unable to login to remote gate in a reasonable time. Aborting stale transaction.");
        QString::~QString(v21);
        QString::~QString(v22);
        QDebug::~QDebug((QDebug *)&v20);
        LODWORD(v23) = 22;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v23);
        return (QObject *)(*(__int64 (__fastcall **)(QObject *))(*(_QWORD *)v4 + 232LL))(v4);
      }
      if ( v5 == 2 )
      {
        v23 = 2;
        v26 = "default";
        v24 = 0;
        v25 = 0;
        QMessageLogger::critical((QMessageLogger *)&v20);
        v6 = v20;
        if ( *(int *)(v20 + 40) > 1 )
          *(_DWORD *)(v20 + 72) |= 1u;
        *(_BYTE *)(v6 + 32) = 0;
        QString::QString((QString *)v22, "  Vx%1 ");
        QString::arg(v21, v22, this, 16, 16, 48);
        v7 = QDebug::operator<<(&v20, v21);
        QDebug::operator<<(
          v7,
          "Unable to correctly logout from remote gate in a reasonable time. Aborting stale transaction.");
        QString::~QString(v21);
        QString::~QString(v22);
        QDebug::~QDebug((QDebug *)&v20);
        LODWORD(v23) = 23;
        QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v23);
        return (QObject *)(*(__int64 (__fastcall **)(QObject *))(*(_QWORD *)v4 + 232LL))(v4);
      }
    }
    v23 = 2;
    v26 = "default";
    v24 = 0;
    v25 = 0;
    QMessageLogger::critical((QMessageLogger *)&v18);
    v12 = v18;
    if ( *(int *)(v18 + 40) > 1 )
      *(_DWORD *)(v18 + 72) |= 1u;
    *(_BYTE *)(v12 + 32) = 0;
    QString::QString((QString *)&v20, "  Vx%1 ");
    QString::arg(v19, &v20, this, 16, 16, 48);
    v13 = QDebug::operator<<(&v18, v19);
    v17 = QDebug::operator<<(
            v13,
            "Unknown transaction with remote gate failed to complete in a reasonable time. Aborting stale transaction (");
    QObject::property((QObject *)v22, (const char *)v4);
    QVariant::toString((QVariant *)v21);
    v14 = QDebug::operator<<(v17, v21);
    QDebug::operator<<(v14, ").");
    QString::~QString(v21);
    QVariant::~QVariant((QVariant *)v22);
    QString::~QString(v19);
    QString::~QString(&v20);
    QDebug::~QDebug((QDebug *)&v18);
    LODWORD(v23) = 26;
    QList<vpnSession::vpnSessionError>::append((char *)this + 368, &v23);
    return (QObject *)(*(__int64 (__fastcall **)(QObject *))(*(_QWORD *)v4 + 232LL))(v4);
  }
  return result;
}
