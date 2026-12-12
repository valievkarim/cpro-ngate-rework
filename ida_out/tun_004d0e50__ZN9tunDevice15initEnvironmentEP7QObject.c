// EA 0x4d0e50 _ZN9tunDevice15initEnvironmentEP7QObject
void __fastcall tunDevice::initEnvironment(void **this, QObject *a2, int a3)
{
  _DWORD *v3; // rax
  int v4; // edx
  __int64 *v5; // rbx
  __int64 *v6; // rbx
  QtPrivate::RefCount *v7; // rax
  _DWORD *v8; // rax
  __int64 *v9; // rsi
  char v10; // r15
  int v11; // edx
  _QWORD *v12; // rsi
  char v13; // r15
  void **v14; // rsi
  _DWORD *v15; // rax
  __int64 *v16; // rbx
  QtPrivate::RefCount *v17; // rax
  __int64 *v18; // rbx
  __int64 *v19; // rbx
  QtPrivate::RefCount *v20; // rax
  __int64 *v21; // rbx
  char v22; // r15
  void **v23; // rsi
  _DWORD *v24; // rax
  __int64 v25; // rax
  __int64 v26; // rax
  _DWORD *v27; // rax
  __int64 v28; // rax
  int v29; // r15d
  char v30; // [rsp+18h] [rbp-D0h]
  char hasMatch; // [rsp+37h] [rbp-B1h]
  void *v32; // [rsp+40h] [rbp-A8h] BYREF
  _DWORD *v33; // [rsp+48h] [rbp-A0h] BYREF
  void *v34; // [rsp+50h] [rbp-98h] BYREF
  char v35[8]; // [rsp+58h] [rbp-90h] BYREF
  int *v36; // [rsp+60h] [rbp-88h] BYREF
  QtPrivate::RefCount *v37; // [rsp+68h] [rbp-80h] BYREF
  QtPrivate::RefCount *v38; // [rsp+70h] [rbp-78h] BYREF
  _DWORD *v39; // [rsp+78h] [rbp-70h] BYREF
  _QWORD v40[2]; // [rsp+80h] [rbp-68h] BYREF
  __int64 v41; // [rsp+90h] [rbp-58h] BYREF
  __int64 v42; // [rsp+98h] [rbp-50h] BYREF
  __int64 v43; // [rsp+A0h] [rbp-48h] BYREF
  char *v44; // [rsp+A8h] [rbp-40h] BYREF
  _BYTE v45[56]; // [rsp+B0h] [rbp-38h] BYREF

  v40[0] = QListData::shared_null;
  v41 = QString::fromAscii_helper((QString *)"ip", (const char *)2, a3);
  QStandardPaths::findExecutable((QFileInfo *)&v39, (QString *)&v41);
  v3 = (_DWORD *)tunDevice::mIpRoute2Path;
  tunDevice::mIpRoute2Path = v39;
  v39 = v3;
  QString::~QString(&v39);
  QString::~QString(&v41);
  QList<QString>::~QList(v40, &v41);
  if ( !*(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
  {
    QString::QString((QString *)&v41, "/usr/sbin");
    QString::QString((QString *)&v42, "/usr/bin");
    QString::QString((QString *)&v43, "/sbin");
    QString::QString((QString *)&v44, "/bin");
    v39 = QListData::shared_null;
    if ( QListData::shared_null[1] <= 3 )
    {
      if ( QListData::shared_null[0] <= 1u )
        QListData::realloc((QListData *)&v39, 4);
      else
        QList<QString>::detach_helper(&v39, 4);
    }
    v5 = &v41;
    do
      QList<QString>::append(&v39, v5++);
    while ( v5 != (__int64 *)v45 );
    QString::QString((QString *)v40, "ip");
    QStandardPaths::findExecutable((QFileInfo *)&v38, (QString *)v40);
    v6 = (__int64 *)v45;
    v7 = (QtPrivate::RefCount *)tunDevice::mIpRoute2Path;
    tunDevice::mIpRoute2Path = v38;
    v38 = v7;
    QString::~QString(&v38);
    QString::~QString(v40);
    QList<QString>::~QList(&v39, v40);
    do
      QString::~QString(--v6);
    while ( v6 != &v41 );
  }
  v40[0] = QListData::shared_null;
  v41 = QString::fromAscii_helper((QString *)"nmcli", (const char *)5, v4);
  QStandardPaths::findExecutable((QFileInfo *)&v39, (QString *)&v41);
  v8 = (_DWORD *)tunDevice::mNetworkManagerConsolePath;
  tunDevice::mNetworkManagerConsolePath = v39;
  v39 = v8;
  QString::~QString(&v39);
  QString::~QString(&v41);
  QList<QString>::~QList(v40, &v41);
  if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
    goto LABEL_78;
  QString::QString((QString *)&v41, "/usr/sbin");
  QString::QString((QString *)&v42, "/usr/bin");
  QString::QString((QString *)&v43, "/sbin");
  QString::QString((QString *)&v44, "/bin");
  v39 = QListData::shared_null;
  if ( QListData::shared_null[1] <= 3 )
  {
    if ( QListData::shared_null[0] <= 1u )
      QListData::realloc((QListData *)&v39, 4);
    else
      QList<QString>::detach_helper(&v39, 4);
  }
  v16 = &v41;
  do
    QList<QString>::append(&v39, v16++);
  while ( v16 != (__int64 *)v45 );
  QString::QString((QString *)v40, "nmcli");
  QStandardPaths::findExecutable((QFileInfo *)&v38, (QString *)v40);
  v17 = (QtPrivate::RefCount *)tunDevice::mNetworkManagerConsolePath;
  v18 = (__int64 *)v45;
  tunDevice::mNetworkManagerConsolePath = v38;
  v38 = v17;
  QString::~QString(&v38);
  QString::~QString(v40);
  QList<QString>::~QList(&v39, v40);
  do
    QString::~QString(--v18);
  while ( v18 != &v41 );
  if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
  {
LABEL_78:
    v39 = QListData::shared_null;
    QList<QString>::append(&v39, &tunDevice::mNetworkManagerConsolePath);
    QString::QString((QString *)&v41, "networking");
    QList<QString>::append(&v39, &v41);
    QString::~QString(&v41);
    v38 = (QtPrivate::RefCount *)&QArrayData::shared_null;
    v40[0] = &QArrayData::shared_null;
    QList<QString>::QList(&v41, &v39);
    v9 = v40;
    v10 = tunDevice::execCmdWithInputOutput(&v41, v40, &v38, this);
    QList<QString>::~QList(&v41, v40);
    QString::~QString(v40);
    if ( !v10
      || (QString::QString((QString *)&v41, "enabled"),
          v9 = &v41,
          v22 = QString::startsWith(&v38, &v41, 1),
          QString::~QString(&v41),
          !v22) )
    {
      if ( (_UNKNOWN *)tunDevice::mNetworkManagerConsolePath != &QArrayData::shared_null )
      {
        v41 = tunDevice::mNetworkManagerConsolePath;
        tunDevice::mNetworkManagerConsolePath = &QArrayData::shared_null;
        QString::~QString(&v41);
      }
    }
    QString::~QString(&v38);
    QList<QString>::~QList(&v39, v9);
    if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
    {
      v37 = (QtPrivate::RefCount *)QListData::shared_null;
      QList<QString>::append(&v37, &tunDevice::mNetworkManagerConsolePath);
      QString::QString((QString *)&v41, "-v");
      QList<QString>::append(&v37, &v41);
      QString::~QString(&v41);
      v36 = (int *)&QArrayData::shared_null;
      v40[0] = &QArrayData::shared_null;
      QList<QString>::QList(&v41, &v37);
      v12 = v40;
      v13 = tunDevice::execCmdWithInputOutput(&v41, v40, &v36, this);
      QList<QString>::~QList(&v41, v40);
      QString::~QString(v40);
      if ( !v13 )
      {
        if ( (_UNKNOWN *)tunDevice::mNetworkManagerConsolePath != &QArrayData::shared_null )
        {
          v41 = tunDevice::mNetworkManagerConsolePath;
          tunDevice::mNetworkManagerConsolePath = &QArrayData::shared_null;
          QString::~QString(&v41);
        }
        goto LABEL_15;
      }
      if ( !(_BYTE)`guard variable for'tunDevice::initEnvironment(QObject *)::versionRx
        && _cxa_guard_acquire(&`guard variable for'tunDevice::initEnvironment(QObject *)::versionRx) )
      {
        QString::QString((QString *)&v41, "version (\\d+)\\.(\\d+)\\.(\\d+)");
        QRegularExpression::QRegularExpression(&tunDevice::initEnvironment(QObject *)::versionRx, &v41, 0);
        _cxa_guard_release(&`guard variable for'tunDevice::initEnvironment(QObject *)::versionRx);
        __cxa_atexit(
          QRegularExpression::~QRegularExpression,
          &tunDevice::initEnvironment(QObject *)::versionRx,
          &_dso_handle);
        QString::~QString(&v41);
      }
      v12 = &tunDevice::initEnvironment(QObject *)::versionRx;
      QRegularExpression::match(&v38, &tunDevice::initEnvironment(QObject *)::versionRx, &v36, 0, 0, 0);
      if ( !(unsigned __int8)QRegularExpressionMatch::hasMatch((QRegularExpressionMatch *)&v38) )
        goto LABEL_60;
      QRegularExpressionMatch::captured((QRegularExpressionMatch *)&v39, (int)&v38);
      v12 = nullptr;
      if ( !(unsigned int)QString::toInt((QString *)&v39, nullptr, 10) )
      {
        QString::~QString(&v39);
        goto LABEL_60;
      }
      QRegularExpressionMatch::captured((QRegularExpressionMatch *)v40, (int)&v38);
      v12 = nullptr;
      if ( (unsigned int)QString::toInt((QString *)v40, nullptr, 10) == 1 )
      {
        QRegularExpressionMatch::captured((QRegularExpressionMatch *)&v41, (int)&v38);
        v12 = nullptr;
        v29 = QString::toInt((QString *)&v41, nullptr, 10);
        QString::~QString(&v41);
        QString::~QString(v40);
        QString::~QString(&v39);
        if ( v29 <= 0 )
        {
LABEL_60:
          if ( (_UNKNOWN *)tunDevice::mNetworkManagerConsolePath != &QArrayData::shared_null )
          {
            v41 = tunDevice::mNetworkManagerConsolePath;
            tunDevice::mNetworkManagerConsolePath = &QArrayData::shared_null;
            QString::~QString(&v41);
          }
        }
      }
      else
      {
        QString::~QString(v40);
        QString::~QString(&v39);
      }
      QRegularExpressionMatch::~QRegularExpressionMatch((QRegularExpressionMatch *)&v38);
LABEL_15:
      QString::~QString(&v36);
      QList<QString>::~QList(&v37, v12);
      if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
      {
        v33 = QListData::shared_null;
        QList<QString>::append(&v33, &tunDevice::mNetworkManagerConsolePath);
        QString::QString((QString *)&v36, "-t");
        QList<QString>::append(&v33, &v36);
        QString::QString((QString *)&v37, "-f");
        QList<QString>::append(&v33, &v37);
        QString::QString((QString *)&v38, "NAME,DEVICE");
        QList<QString>::append(&v33, &v38);
        QString::QString((QString *)&v39, "con");
        QList<QString>::append(&v33, &v39);
        QString::QString((QString *)v40, "show");
        QList<QString>::append(&v33, v40);
        QString::QString((QString *)&v41, "--active");
        QList<QString>::append(&v33, &v41);
        QString::~QString(&v41);
        QString::~QString(v40);
        QString::~QString(&v39);
        QString::~QString(&v38);
        QString::~QString(&v37);
        QString::~QString(&v36);
        v32 = &QArrayData::shared_null;
        v40[0] = &QArrayData::shared_null;
        QList<QString>::QList(&v41, &v33);
        v14 = (void **)v40;
        v30 = tunDevice::execCmdWithInputOutput(&v41, v40, &v32, this);
        QList<QString>::~QList(&v41, v40);
        QString::~QString(v40);
        if ( v30 )
        {
          QTextStream::QTextStream(v40, &v32, 3);
          QString::QString((QString *)&v41, "NGate VPN Tunnel \\(.+\\)");
          QRegularExpression::QRegularExpression(v35, &v41, 0);
          QString::~QString(&v41);
          v34 = &QArrayData::shared_null;
          while ( 1 )
          {
            v14 = &v34;
            if ( !(unsigned __int8)QTextStream::readLineInto((QTextStream *)v40, (QString *)&v34, 0) )
              break;
            v23 = &v34;
            QString::split(&v36, &v34, 58, 0, 1);
            if ( v36[3] - v36[2] == 2 )
            {
              QList<QString>::detach(&v36);
              v38 = *(QtPrivate::RefCount **)&v36[2 * v36[2] + 6];
              QtPrivate::RefCount::ref(v38);
              QList<QString>::detach(&v36);
              v37 = *(QtPrivate::RefCount **)&v36[2 * v36[2] + 4];
              QtPrivate::RefCount::ref(v37);
              QRegularExpression::match(&v41, v35, &v37, 0, 0, 0);
              hasMatch = QRegularExpressionMatch::hasMatch((QRegularExpressionMatch *)&v41);
              QRegularExpressionMatch::~QRegularExpressionMatch((QRegularExpressionMatch *)&v41);
              if ( hasMatch )
              {
                v41 = 2;
                v42 = 0;
                v43 = 0;
                v44 = "default";
                QMessageLogger::warning((QMessageLogger *)&v39);
                v24 = v39;
                if ( (int)v39[10] > 1 )
                  v39[18] |= 1u;
                *((_BYTE *)v24 + 32) = 0;
                v25 = QDebug::operator<<(&v39, "Found stale NGate vpn connection (");
                v26 = QDebug::operator<<(v25, v37);
                QDebug::operator<<(v26, "), removing it");
                QDebug::~QDebug((QDebug *)&v39);
                v41 = (__int64)QListData::shared_null;
                v27 = v33;
                v33 = QListData::shared_null;
                v39 = v27;
                QList<QString>::~QList(&v39, "), removing it");
                QList<QString>::~QList(&v41, "), removing it");
                QList<QString>::append(&v33, &tunDevice::mNetworkManagerConsolePath);
                QString::QString((QString *)&v39, "connection");
                QList<QString>::append(&v33, &v39);
                QString::QString((QString *)&v41, "del");
                QList<QString>::append(&v33, &v41);
                QList<QString>::append(&v33, &v37);
                QString::~QString(&v41);
                QString::~QString(&v39);
                QList<QString>::QList(&v41, &v33);
                v23 = this;
                tunDevice::execCmd((QListData *)&v41);
                QList<QString>::~QList(&v41, this);
              }
              else
              {
                v28 = QMap<QString,QString>::operator[](&v38);
                v23 = (void **)&v37;
                QString::operator=(v28, &v37);
              }
              QString::~QString(&v37);
              QString::~QString(&v38);
            }
            QList<QString>::~QList(&v36, v23);
          }
          QString::~QString(&v34);
          QRegularExpression::~QRegularExpression(v35);
          QTextStream::~QTextStream((QTextStream *)v40);
        }
        else if ( (_UNKNOWN *)tunDevice::mNetworkManagerConsolePath != &QArrayData::shared_null )
        {
          v41 = tunDevice::mNetworkManagerConsolePath;
          tunDevice::mNetworkManagerConsolePath = &QArrayData::shared_null;
          QString::~QString(&v41);
        }
        QString::~QString(&v32);
        QList<QString>::~QList(&v33, v14);
      }
    }
  }
  v40[0] = QListData::shared_null;
  v41 = QString::fromAscii_helper((QString *)"resolvconf", (const char *)0xA, v11);
  QStandardPaths::findExecutable((QFileInfo *)&v39, (QString *)&v41);
  v15 = (_DWORD *)tunDevice::mResolvConfPath;
  tunDevice::mResolvConfPath = v39;
  v39 = v15;
  QString::~QString(&v39);
  QString::~QString(&v41);
  QList<QString>::~QList(v40, &v41);
  if ( !*(_DWORD *)(tunDevice::mResolvConfPath + 4LL) )
  {
    QString::QString((QString *)&v41, "/usr/sbin");
    QString::QString((QString *)&v42, "/usr/bin");
    QString::QString((QString *)&v43, "/sbin");
    QString::QString((QString *)&v44, "/bin");
    v39 = QListData::shared_null;
    if ( QListData::shared_null[1] <= 3 )
    {
      if ( QListData::shared_null[0] <= 1u )
        QListData::realloc((QListData *)&v39, 4);
      else
        QList<QString>::detach_helper(&v39, 4);
    }
    v19 = &v41;
    do
      QList<QString>::append(&v39, v19++);
    while ( v19 != (__int64 *)v45 );
    QString::QString((QString *)v40, "resolvconf");
    QStandardPaths::findExecutable((QFileInfo *)&v38, (QString *)v40);
    v20 = (QtPrivate::RefCount *)tunDevice::mResolvConfPath;
    v21 = (__int64 *)v45;
    tunDevice::mResolvConfPath = v38;
    v38 = v20;
    QString::~QString(&v38);
    QString::~QString(v40);
    QList<QString>::~QList(&v39, v40);
    do
      QString::~QString(--v21);
    while ( v21 != &v41 );
  }
  if ( *(_DWORD *)(tunDevice::mIpRoute2Path + 4LL) )
  {
    v41 = 2;
    v42 = 0;
    v43 = 0;
    v44 = "default";
    QMessageLogger::debug((QMessageLogger *)v40);
    QDebug::operator<<(v40, "ipRoute2 support enabled");
    QDebug::~QDebug((QDebug *)v40);
  }
  if ( *(_DWORD *)(tunDevice::mNetworkManagerConsolePath + 4LL) )
  {
    v41 = 2;
    v42 = 0;
    v43 = 0;
    v44 = "default";
    QMessageLogger::debug((QMessageLogger *)v40);
    QDebug::operator<<(v40, "NetworkManager support enabled");
    QDebug::~QDebug((QDebug *)v40);
  }
  if ( *(_DWORD *)(tunDevice::mResolvConfPath + 4LL) )
  {
    v41 = 2;
    v42 = 0;
    v43 = 0;
    v44 = "default";
    QMessageLogger::debug((QMessageLogger *)v40);
    QDebug::operator<<(v40, "ResolvConf support enabled");
    QDebug::~QDebug((QDebug *)v40);
  }
}
