// EA 0x501290 _ZN10vpnSession26onHttpTransactionEncryptedEP13QNetworkReply
__int64 __fastcall vpnSession::onHttpTransactionEncrypted(volatile signed __int32 **this, QNetworkReply *a2)
{
  unsigned __int64 v2; // rbx
  volatile signed __int32 *v3; // rdx
  int v4; // edx
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // rbx
  __int64 v8; // rax
  _DWORD *v9; // rax
  __int64 v10; // rdx
  volatile signed __int32 **v11; // rbx
  signed __int32 v12; // et0
  volatile signed __int32 *v13; // rdi
  volatile signed __int32 *v14; // rdx
  __int64 v15; // rdi
  signed __int32 v16; // et0
  int v17; // edx
  __int64 v18; // rax
  __int64 v19; // rax
  __int64 v20; // r12
  int v21; // edx
  __int64 v22; // rax
  __int64 v24; // [rsp+0h] [rbp-B8h]
  _DWORD *v26; // [rsp+28h] [rbp-90h] BYREF
  __int64 v27; // [rsp+30h] [rbp-88h] BYREF
  char v28[8]; // [rsp+38h] [rbp-80h] BYREF
  __int64 v29; // [rsp+40h] [rbp-78h] BYREF
  char v30[8]; // [rsp+48h] [rbp-70h] BYREF
  _QWORD v31[2]; // [rsp+50h] [rbp-68h] BYREF
  __int64 v32; // [rsp+60h] [rbp-58h] BYREF
  __int64 v33; // [rsp+68h] [rbp-50h]
  __int64 v34; // [rsp+70h] [rbp-48h]
  char *v35; // [rsp+78h] [rbp-40h]

  certificateStoragesThread::globalInstance((certificateStoragesThread *)this);
  if ( (unsigned __int8)certificateStoragesThread::isCSPBasedStorage((certificateStoragesThread *)this) )
  {
    v2 = (unsigned __int64)(this + 2);
    if ( ((unsigned __int8)this & 1) == 0 )
    {
      v2 |= 1u;
      QReadWriteLock::lockForWrite((QReadWriteLock *)((unsigned __int64)(this + 2) & 0xFFFFFFFFFFFFFFFELL));
    }
    if ( (volatile signed __int32 *)QSslConfiguration::msspiIssuerList != *(this + 45) )
    {
      v32 = QSslConfiguration::msspiIssuerList;
      if ( *QSslConfiguration::msspiIssuerList )
      {
        if ( *QSslConfiguration::msspiIssuerList != -1 )
          _InterlockedAdd(QSslConfiguration::msspiIssuerList, 1u);
      }
      else
      {
        QList<QByteArray>::QList(&v32);
      }
      v3 = *(this + 45);
      *(this + 45) = (volatile signed __int32 *)v32;
      v32 = (__int64)v3;
      QList<QByteArray>::~QList(&v32);
    }
    QReadWriteLock::unlock((QReadWriteLock *)(v2 & 0xFFFFFFFFFFFFFFFELL));
  }
  v32 = 2;
  v35 = "default";
  v33 = 0;
  v34 = 0;
  QMessageLogger::debug((QMessageLogger *)&v27);
  v5 = v27;
  if ( *(int *)(v27 + 40) > 1 )
    *(_DWORD *)(v27 + 72) |= 1u;
  *(_BYTE *)(v5 + 32) = 0;
  v29 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v4);
  QString::arg(v28, &v29, this, 16, 16, 48);
  v6 = QDebug::operator<<(&v27, v28);
  v7 = QDebug::operator<<(v6, "VPN session ");
  QObject::property((QObject *)v31, (const char *)a2);
  QVariant::toString((QVariant *)v30);
  v8 = QDebug::operator<<(v7, v30);
  QDebug::operator<<(v8, " SSL handshake succesful");
  QString::~QString(v30);
  QVariant::~QVariant((QVariant *)v31);
  QString::~QString(v28);
  QString::~QString(&v29);
  QDebug::~QDebug((QDebug *)&v27);
  v9 = &QListData::shared_null;
  v10 = (__int64)*(this + 45);
  v26 = &QListData::shared_null;
  v11 = (volatile signed __int32 **)(v10 + 16 + 8LL * *(int *)(v10 + 8));
  v24 = v10 + 16 + 8LL * *(int *)(v10 + 12);
  if ( (volatile signed __int32 **)v24 != v11 )
  {
    do
    {
      while ( 1 )
      {
        v14 = *v11;
        v32 = (__int64)v14;
        if ( (unsigned int)(*v14 + 1) > 1 )
          _InterlockedAdd(v14, 1u);
        certificate::decodeIssuerText(v31, &v32);
        v15 = v32;
        if ( !*(_DWORD *)v32
          || *(_DWORD *)v32 != -1 && (v16 = _InterlockedSub((volatile signed __int32 *)v32, 1u), v15 = v32, !v16) )
        {
          QArrayData::deallocate(v15, 1, 8);
        }
        v13 = (volatile signed __int32 *)v31[0];
        if ( *(_DWORD *)(v31[0] + 4LL) )
        {
          QList<QString>::append(&v26, v31);
          v13 = (volatile signed __int32 *)v31[0];
        }
        if ( !*v13 )
          break;
        if ( *v13 != -1 )
        {
          v12 = _InterlockedSub(v13, 1u);
          v13 = (volatile signed __int32 *)v31[0];
          if ( !v12 )
            break;
        }
        if ( (volatile signed __int32 **)v24 == ++v11 )
          goto LABEL_26;
      }
      ++v11;
      QArrayData::deallocate(v13, 2, 8);
    }
    while ( (volatile signed __int32 **)v24 != v11 );
LABEL_26:
    v9 = v26;
  }
  if ( v9[3] - v9[2] > 0 )
  {
    v32 = 2;
    v33 = 0;
    v34 = 0;
    v35 = "default";
    QMessageLogger::debug((QMessageLogger *)&v27);
    v18 = v27;
    if ( *(int *)(v27 + 40) > 1 )
      *(_DWORD *)(v27 + 72) |= 1u;
    *(_BYTE *)(v18 + 32) = 0;
    v29 = QString::fromAscii_helper((QString *)"  Vx%1 ", (const char *)7, v17);
    QString::arg(v28, &v29, this, 16, 16, 48);
    v19 = QDebug::operator<<(&v27, v28);
    v20 = QDebug::operator<<(v19, "Peer gateway accept certificates with next issuers:\n[");
    v31[0] = QString::fromAscii_helper((QString *)"],\n[", (const char *)4, v21);
    QtPrivate::QStringList_join((QString *)v30);
    v22 = QDebug::operator<<(v20, v30);
    QDebug::operator<<(v22, "]");
    QString::~QString(v30);
    QString::~QString(v31);
    QString::~QString(v28);
    QString::~QString(&v29);
    QDebug::~QDebug((QDebug *)&v27);
  }
  return QList<QString>::~QList(&v26);
}
