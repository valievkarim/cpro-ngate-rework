// 0x4e28bf
int __fastcall main(int argc, const char **argv, const char **envp)
{
  __int64 v3; // rbx
  QtPrivate::RefCount *v4; // rax
  _DWORD *v5; // rax
  __int64 v6; // rax
  _DWORD *v7; // rax
  __int64 v8; // rax
  _DWORD *v9; // rax
  char v10; // bl
  _DWORD *v11; // rax
  int v12; // ebx
  char v13; // bl
  char v14; // bl
  __int64 v15; // rcx
  _DWORD *v16; // rax
  _DWORD *v17; // rax
  __int64 v18; // rax
  int v19; // ebx
  __int64 v20; // rax
  __int64 v21; // rax
  __int64 v22; // rax
  _DWORD *v23; // rax
  __int64 v24; // rax
  __int64 v25; // rax
  char v26; // bl
  char v27; // bl
  char v28; // bl
  char v29; // bl
  char v30; // bl
  char v31; // bl
  char v32; // bl
  char v33; // bl
  unsigned int v34; // ebx
  int v35; // r12d
  char v37; // bl
  __int64 v38; // rax
  char v39; // bl
  __int64 v40; // rax
  char v41; // bl
  _DWORD *v42; // rax
  char v43; // bl
  __int64 v44; // rax
  char v45; // bl
  __int64 v46; // rax
  char v47; // bl
  __int64 v48; // rax
  int v49; // ebx
  __int64 v50; // rax
  int v51; // ebx
  _DWORD *v52; // rax
  char v53; // bl
  char v54; // bl
  char v55; // bl
  char v56; // bl
  __int64 v57; // rax
  __int64 v58; // rax
  __int64 v59; // rax
  QUrl *v60; // [rsp+28h] [rbp-2E0h]
  char v61; // [rsp+FAh] [rbp-20Eh]
  char v62; // [rsp+FBh] [rbp-20Dh]
  char v63; // [rsp+FBh] [rbp-20Dh]
  int v64[4]; // [rsp+FCh] [rbp-20Ch] BYREF
  bool v65; // [rsp+10Fh] [rbp-1F9h] BYREF
  __int64 v66; // [rsp+110h] [rbp-1F8h] BYREF
  _DWORD *v67; // [rsp+118h] [rbp-1F0h] BYREF
  _DWORD *v68; // [rsp+120h] [rbp-1E8h] BYREF
  _BYTE v69[8]; // [rsp+128h] [rbp-1E0h] BYREF
  QtPrivate::RefCount *v70; // [rsp+130h] [rbp-1D8h] BYREF
  _DWORD *v71; // [rsp+138h] [rbp-1D0h] BYREF
  _DWORD *v72; // [rsp+140h] [rbp-1C8h] BYREF
  _BYTE v73[8]; // [rsp+148h] [rbp-1C0h] BYREF
  _BYTE v74[8]; // [rsp+150h] [rbp-1B8h] BYREF
  _BYTE v75[8]; // [rsp+158h] [rbp-1B0h] BYREF
  _BYTE v76[8]; // [rsp+160h] [rbp-1A8h] BYREF
  _BYTE v77[8]; // [rsp+168h] [rbp-1A0h] BYREF
  _BYTE v78[8]; // [rsp+170h] [rbp-198h] BYREF
  _BYTE v79[8]; // [rsp+178h] [rbp-190h] BYREF
  _BYTE v80[8]; // [rsp+180h] [rbp-188h] BYREF
  _BYTE v81[8]; // [rsp+188h] [rbp-180h] BYREF
  _BYTE v82[8]; // [rsp+190h] [rbp-178h] BYREF
  _BYTE v83[8]; // [rsp+198h] [rbp-170h] BYREF
  _BYTE v84[8]; // [rsp+1A0h] [rbp-168h] BYREF
  _BYTE v85[8]; // [rsp+1A8h] [rbp-160h] BYREF
  _BYTE v86[8]; // [rsp+1B0h] [rbp-158h] BYREF
  _BYTE v87[8]; // [rsp+1B8h] [rbp-150h] BYREF
  _BYTE v88[8]; // [rsp+1C0h] [rbp-148h] BYREF
  _BYTE v89[8]; // [rsp+1C8h] [rbp-140h] BYREF
  _BYTE v90[8]; // [rsp+1D0h] [rbp-138h] BYREF
  QtPrivate::RefCount *v91; // [rsp+1D8h] [rbp-130h] BYREF
  _DWORD *v92; // [rsp+1E0h] [rbp-128h] BYREF
  __int64 v93; // [rsp+1E8h] [rbp-120h] BYREF
  _DWORD *v94; // [rsp+1F0h] [rbp-118h] BYREF
  _DWORD *v95; // [rsp+1F8h] [rbp-110h] BYREF
  _DWORD *v96; // [rsp+200h] [rbp-108h] BYREF
  _DWORD *v97; // [rsp+208h] [rbp-100h] BYREF
  _DWORD *v98; // [rsp+210h] [rbp-F8h] BYREF
  _BYTE v99[8]; // [rsp+218h] [rbp-F0h] BYREF
  __int64 v100; // [rsp+220h] [rbp-E8h] BYREF
  __int64 v101; // [rsp+228h] [rbp-E0h] BYREF
  __int64 v102; // [rsp+230h] [rbp-D8h] BYREF
  __int64 v103; // [rsp+238h] [rbp-D0h] BYREF
  __int64 v104; // [rsp+240h] [rbp-C8h] BYREF
  __int64 v105; // [rsp+248h] [rbp-C0h] BYREF
  __int64 v106; // [rsp+250h] [rbp-B8h] BYREF
  __int64 v107; // [rsp+258h] [rbp-B0h] BYREF
  __int64 v108; // [rsp+260h] [rbp-A8h] BYREF
  _DWORD *v109; // [rsp+268h] [rbp-A0h] BYREF
  _QWORD v110[2]; // [rsp+270h] [rbp-98h] BYREF
  _QWORD v111[2]; // [rsp+280h] [rbp-88h] BYREF
  _DWORD *v112; // [rsp+290h] [rbp-78h] BYREF
  __int64 v113; // [rsp+298h] [rbp-70h]
  _QWORD v114[2]; // [rsp+2A0h] [rbp-68h] BYREF
  __int64 v115; // [rsp+2B0h] [rbp-58h] BYREF
  __int64 v116; // [rsp+2B8h] [rbp-50h]
  __int64 v117; // [rsp+2C0h] [rbp-48h]
  char *v118; // [rsp+2C8h] [rbp-40h]

  v64[0] = argc;
  QCommandLineParser::QCommandLineParser((QCommandLineParser *)v90);
  QString::QString((QString *)&v115, "NGate console client");
  QCommandLineParser::setApplicationDescription((QCommandLineParser *)v90, (const QString *)&v115);
  QString::~QString(&v115);
  QCommandLineParser::addHelpOption((QCommandLineParser *)v89);
  v109 = QArrayData::shared_null;
  v110[0] = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v111, "main", "Prints version and exit", nullptr, -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "V");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "version");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v88);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v88);
  v110[0] = QArrayData::shared_null;
  v111[0] = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)&v112, "main", "Disable platform-specific proxy", nullptr, -1);
  v114[0] = QListData::shared_null;
  QString::QString((QString *)&v115, "disable-proxy");
  QList<QString>::append(v114, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v87);
  QString::~QString(&v115);
  QList<QString>::~QList(v114);
  QString::~QString(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v87);
  v109 = QArrayData::shared_null;
  v110[0] = QArrayData::shared_null;
  QCoreApplication::translate(
    (QCoreApplication *)v111,
    "main",
    "Be verbose. Prints out more information on stdout. Can be used multiple times to increase logging level.",
    nullptr,
    -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "v");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "verbose");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v86);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v86);
  v109 = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v110, "main", "filename", nullptr, -1);
  QCoreApplication::translate((QCoreApplication *)v111, "main", "Set configuration file name", nullptr, -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "c");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "config");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v85);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v85);
  v109 = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v110, "main", "filename", nullptr, -1);
  QCoreApplication::translate((QCoreApplication *)v111, "main", "Set journal file name", nullptr, -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "l");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "log");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v84);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v84);
  v109 = QArrayData::shared_null;
  v110[0] = QArrayData::shared_null;
  QCoreApplication::translate(
    (QCoreApplication *)v111,
    "main",
    "Do not request missed parameters interactively",
    nullptr,
    -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "N");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "non-interactive");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v83);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v83);
  v110[0] = QArrayData::shared_null;
  v111[0] = QArrayData::shared_null;
  QCoreApplication::translate(
    (QCoreApplication *)&v112,
    "debug",
    "Show certificate detecting errors and messages",
    nullptr,
    -1);
  v114[0] = QListData::shared_null;
  QString::QString((QString *)&v115, "certsdebug");
  QList<QString>::append(v114, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v82);
  QString::~QString(&v115);
  QList<QString>::~QList(v114);
  QString::~QString(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v82);
  v109 = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v110, "main", "CN", nullptr, -1);
  QCoreApplication::translate(
    (QCoreApplication *)v111,
    "main",
    "Identify certificate for vpn authentication by CommonName",
    nullptr,
    -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "C");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "certificatecname");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v81);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v81);
  v109 = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v110, "main", "hash", nullptr, -1);
  QCoreApplication::translate(
    (QCoreApplication *)v111,
    "main",
    "Identify certificate for vpn authentication by SHA1 hash",
    nullptr,
    -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "H");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "certificatehash");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v80);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v80);
  v110[0] = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v111, "main", "path", nullptr, -1);
  QCoreApplication::translate(
    (QCoreApplication *)&v112,
    "main",
    "Identify certificate for vpn authentication by container path",
    nullptr,
    -1);
  v114[0] = QListData::shared_null;
  QString::QString((QString *)&v115, "containerpath");
  QList<QString>::append(v114, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v79);
  QString::~QString(&v115);
  QList<QString>::~QList(v114);
  QString::~QString(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v79);
  v109 = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v110, "main", "PIN", nullptr, -1);
  QCoreApplication::translate(
    (QCoreApplication *)v111,
    "main",
    "PIN for certificate for vpn authentication",
    nullptr,
    -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "P");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "containerpin");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v78);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v78);
  v109 = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v110, "main", "username", nullptr, -1);
  QCoreApplication::translate((QCoreApplication *)v111, "main", "User name for vpn authentication", nullptr, -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "u");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "username");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v77);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v77);
  v109 = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v110, "main", "password", nullptr, -1);
  QCoreApplication::translate((QCoreApplication *)v111, "main", "Password for vpn authentication", nullptr, -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "p");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "password");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v76);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v76);
  v109 = QArrayData::shared_null;
  v110[0] = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v111, "main", "Ignore CRL errors", nullptr, -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "I");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "ignore");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v75);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v75);
  v109 = QArrayData::shared_null;
  v110[0] = QArrayData::shared_null;
  QCoreApplication::translate(
    (QCoreApplication *)v111,
    "main",
    "Create new VPN session if old one was finished",
    nullptr,
    -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "K");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "keepsession");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v74);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v74);
  v109 = QArrayData::shared_null;
  v110[0] = QArrayData::shared_null;
  QCoreApplication::translate((QCoreApplication *)v111, "main", "Daemon mode. Run in the background.", nullptr, -1);
  v112 = QListData::shared_null;
  QString::QString((QString *)v114, "D");
  QList<QString>::append(&v112, v114);
  QString::QString((QString *)&v115, "daemon");
  QList<QString>::append(&v112, &v115);
  QCommandLineOption::QCommandLineOption((QCommandLineOption *)v73);
  QString::~QString(&v115);
  QString::~QString(v114);
  QList<QString>::~QList(&v112);
  QString::~QString(v111);
  QString::~QString(v110);
  QString::~QString(&v109);
  QCommandLineParser::addOption((QCommandLineParser *)v90, (const QCommandLineOption *)v73);
  v72 = QListData::shared_null;
  if ( argc > 0 )
  {
    v3 = 0;
    do
    {
      QString::QString((QString *)&v115, argv[v3]);
      QList<QString>::append(&v72, &v115);
      ++v3;
      QString::~QString(&v115);
    }
    while ( v64[0] > (int)v3 );
  }
  if ( !(unsigned __int8)QCommandLineParser::parse(v90, &v72) )
  {
    QCoreApplication::QCoreApplication((QCoreApplication *)v114, v64, (char **)argv, 331522);
    v115 = 2;
    v116 = 0;
    v117 = 0;
    v118 = "default";
    QMessageLogger::critical((QMessageLogger *)v111);
    v57 = v111[0];
    if ( *(int *)(v111[0] + 40LL) > 1 )
      *(_DWORD *)(v111[0] + 72LL) |= 1u;
    *(_BYTE *)(v57 + 32) = 0;
    QCommandLineParser::errorText((QCommandLineParser *)&v112);
    QDebug::operator<<(v111, &v112);
    QString::~QString(&v112);
    QDebug::~QDebug((QDebug *)v111);
    v115 = 2;
    v116 = 0;
    v117 = 0;
    v118 = "default";
    QMessageLogger::critical((QMessageLogger *)v111);
    v58 = v111[0];
    if ( *(int *)(v111[0] + 40LL) > 1 )
      *(_DWORD *)(v111[0] + 72LL) |= 1u;
    *(_BYTE *)(v58 + 32) = 0;
    QCommandLineParser::helpText((QCommandLineParser *)&v112);
    QDebug::operator<<(v111, &v112);
    QString::~QString(&v112);
    QDebug::~QDebug((QDebug *)v111);
    exit(1);
  }
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v89) )
  {
    QCoreApplication::QCoreApplication((QCoreApplication *)v114, v64, (char **)argv, 331522);
    v115 = 2;
    v116 = 0;
    v117 = 0;
    v118 = "default";
    QMessageLogger::critical((QMessageLogger *)v111);
    v8 = v111[0];
    if ( *(int *)(v111[0] + 40LL) > 1 )
      *(_DWORD *)(v111[0] + 72LL) |= 1u;
    *(_BYTE *)(v8 + 32) = 0;
    QCommandLineParser::helpText((QCommandLineParser *)&v112);
    QDebug::operator<<(v111, &v112);
    QString::~QString(&v112);
    QDebug::~QDebug((QDebug *)v111);
    exit(0);
  }
  v71 = QArrayData::shared_null;
  v70 = (QtPrivate::RefCount *)QArrayData::shared_null;
  QString::QString((QString *)&v115, *argv);
  QFileInfo::QFileInfo((QFileInfo *)v69, (const QString *)&v115);
  QString::~QString(&v115);
  QFileInfo::fileName((QFileInfo *)&v91);
  v4 = v70;
  v70 = v91;
  v91 = v4;
  QString::~QString(&v91);
  QFileInfo::absoluteFilePath((QFileInfo *)&v92);
  v5 = v71;
  v71 = v92;
  v92 = v5;
  QString::~QString(&v92);
  QFileInfo::absoluteDir((QFileInfo *)&v93);
  v6 = gAppDirectory[0];
  gAppDirectory[0] = v93;
  v93 = v6;
  QDir::~QDir(&v93);
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v88) )
  {
    QCoreApplication::QCoreApplication((QCoreApplication *)v114, v64, (char **)argv, 331522);
    v115 = 2;
    v116 = 0;
    v117 = 0;
    v118 = "default";
    QMessageLogger::debug((QMessageLogger *)&v112);
    v7 = v112;
    if ( (int)v112[10] > 1 )
      v112[18] |= 1u;
    *((_BYTE *)v7 + 32) = 0;
    QDebug::operator<<(&v112, "1.0.20-98-lin-64bit");
    QDebug::~QDebug((QDebug *)&v112);
    exit(0);
  }
  gIsDaemon[0] = 0;
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v73) )
  {
    v115 = (__int64)v70;
    QtPrivate::RefCount::ref(v70);
    daemonize(&v115);
    QString::~QString(&v115);
    gIsDaemon[0] = 1;
  }
  v68 = QArrayData::shared_null;
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v85) )
  {
    QCommandLineParser::value((QCommandLineParser *)&v94, (const QCommandLineOption *)v90);
    v16 = v68;
    v68 = v94;
    v94 = v16;
    QString::~QString(&v94);
  }
  else
  {
    QString::QString((QString *)&v115, "console_client.ini");
    QDir::filePath((QDir *)&v95, (const QString *)gAppDirectory);
    v9 = v68;
    v68 = v95;
    v95 = v9;
    QString::~QString(&v95);
    QString::~QString(&v115);
  }
  QSettings::QSettings((QObject *)v110, (QConfFile *)&v68);
  QSettings::setIniCodec((QSettings *)v110, "UTF-8");
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v88) )
    QCommandLineParser::showVersion((QCommandLineParser *)v90);
  v67 = QArrayData::shared_null;
  QString::QString((QString *)&v115, "journal");
  v10 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( v10 )
  {
    v115 = 0;
    v116 = 0x80000000LL;
    QString::QString((QString *)&v112, "journal");
    QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
    QVariant::toString((QVariant *)&v96);
    v11 = v67;
    v67 = v96;
    v96 = v11;
    QString::~QString(&v96);
    QVariant::~QVariant((QVariant *)v114);
    QString::~QString(&v112);
    QVariant::~QVariant((QVariant *)&v115);
  }
  else if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v84) )
  {
    QCommandLineParser::value((QCommandLineParser *)&v97, (const QCommandLineOption *)v90);
    v17 = v67;
    v67 = v97;
    v97 = v17;
    QString::~QString(&v97);
  }
  else
  {
    QString::QString((QString *)&v115, "ngate_console_client.log");
    QDir::absoluteFilePath((QDir *)&v98, (const QString *)gAppDirectory);
    v52 = v67;
    v67 = v98;
    v98 = v52;
    QString::~QString(&v98);
    QString::~QString(&v115);
  }
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v112, "verbose");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
  v12 = QVariant::toInt((QVariant *)v114, nullptr);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v112);
  QVariant::~QVariant((QVariant *)&v115);
  if ( !v12 )
  {
    QCommandLineParser::optionNames((QCommandLineParser *)&v112);
    QString::QString((QString *)v114, "v");
    v49 = QList<QString>::count_impl(&v112, v114);
    QCommandLineParser::optionNames((QCommandLineParser *)&v115);
    QString::QString((QString *)v99, "verbose");
    v12 = QList<QString>::count_impl(&v115, v99) + v49;
    QString::~QString(v99);
    QList<QString>::~QList(&v115);
    QString::~QString(v114);
    QList<QString>::~QList(&v112);
  }
  if ( v12 == 2 )
  {
    gStdoutLogLevel = 1;
  }
  else
  {
    if ( v12 > 2 )
    {
      if ( v12 == 3 )
      {
        gStdoutLogLevel = 4;
        goto LABEL_27;
      }
      goto LABEL_128;
    }
    if ( v12 )
    {
      if ( v12 == 1 )
      {
        gStdoutLogLevel = 2;
        goto LABEL_27;
      }
LABEL_128:
      gStdoutLogLevel = 0;
      goto LABEL_27;
    }
    gStdoutLogLevel = 3;
  }
LABEL_27:
  QString::QString((QString *)&v115, "journalVerbose");
  v13 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( !v13 )
  {
LABEL_28:
    gJournalLogLevel = 2;
    goto LABEL_29;
  }
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v112, "journalVerbose");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
  v51 = QVariant::toInt((QVariant *)v114, nullptr);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v112);
  QVariant::~QVariant((QVariant *)&v115);
  if ( v51 == 2 )
  {
    gJournalLogLevel = 1;
  }
  else if ( v51 > 2 )
  {
    if ( v51 != 3 )
    {
LABEL_123:
      gJournalLogLevel = 0;
      goto LABEL_29;
    }
    gJournalLogLevel = 4;
  }
  else
  {
    if ( v51 )
    {
      if ( v51 == 1 )
        goto LABEL_28;
      goto LABEL_123;
    }
    gJournalLogLevel = 3;
  }
LABEL_29:
  gIsEnabledPacketDebug = 0;
  gIsEnabledCertificateDebug = QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v82);
  QCommandLineParser::positionalArguments((QCommandLineParser *)&v66);
  if ( *(_DWORD *)(v66 + 12) - *(_DWORD *)(v66 + 8) > 1 )
  {
    QCoreApplication::QCoreApplication((QCoreApplication *)v114, v64, (char **)argv, 331522);
    v115 = 2;
    v116 = 0;
    v117 = 0;
    v118 = "default";
    QMessageLogger::critical((QMessageLogger *)&v112);
    QDebug::operator<<(&v112, "Too many arguments");
    QDebug::~QDebug((QDebug *)&v112);
    QCommandLineParser::showHelp((QCommandLineParser *)v90, 1);
  }
  QString::QString((QString *)&v115, "url");
  v14 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( v14 )
  {
    v115 = 0;
    v116 = 0x80000000LL;
    QString::QString((QString *)&v112, "url");
    QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
    QVariant::toUrl((QVariant *)&v100);
    v50 = gSessionConfig[0];
    gSessionConfig[0] = v100;
    v100 = v50;
    QUrl::~QUrl((QUrl *)&v100);
    QVariant::~QVariant((QVariant *)v114);
    QString::~QString(&v112);
    QVariant::~QVariant((QVariant *)&v115);
    if ( !(unsigned __int8)QUrl::isValid((QUrl *)gSessionConfig) )
    {
      QCoreApplication::QCoreApplication((QCoreApplication *)v114, v64, (char **)argv, 331522);
      v115 = 2;
      v116 = 0;
      v117 = 0;
      v118 = "default";
      QMessageLogger::critical((QMessageLogger *)&v112);
      QDebug::operator<<(&v112, "Invalid URL in configuration file");
      QDebug::~QDebug((QDebug *)&v112);
      QCommandLineParser::showHelp((QCommandLineParser *)v90, 1);
    }
  }
  v15 = *(int *)(v66 + 8);
  if ( *(_DWORD *)(v66 + 12) - (_DWORD)v15 == 1 )
  {
    QUrl::QUrl(&v101, v66 + 8 * v15 + 16, 0);
    v18 = gSessionConfig[0];
    gSessionConfig[0] = v101;
    v101 = v18;
    QUrl::~QUrl((QUrl *)&v101);
    if ( !(unsigned __int8)QUrl::isValid((QUrl *)gSessionConfig) )
    {
      QCoreApplication::QCoreApplication((QCoreApplication *)v114, v64, (char **)argv, 331522);
      v115 = 2;
      v116 = 0;
      v117 = 0;
      v118 = "default";
      QMessageLogger::critical((QMessageLogger *)&v112);
      QDebug::operator<<(&v112, "Bad gateway URL");
      QDebug::~QDebug((QDebug *)&v112);
      QCommandLineParser::showHelp((QCommandLineParser *)v90, 1);
    }
  }
  else if ( !(unsigned __int8)QUrl::isValid((QUrl *)gSessionConfig) )
  {
    QCoreApplication::QCoreApplication((QCoreApplication *)v114, v64, (char **)argv, 331522);
    v115 = 2;
    v116 = 0;
    v117 = 0;
    v118 = "default";
    QMessageLogger::critical((QMessageLogger *)&v112);
    QDebug::operator<<(&v112, "No valid URL found");
    QDebug::~QDebug((QDebug *)&v112);
    QCommandLineParser::showHelp((QCommandLineParser *)v90, 1);
  }
  QUrl::scheme((QUrl *)v114);
  if ( !*(_DWORD *)(v114[0] + 4LL) )
  {
    QString::~QString(v114);
    goto LABEL_35;
  }
  QUrl::scheme((QUrl *)&v115);
  v19 = QString::compare_helper(*(_QWORD *)(v115 + 16) + v115, *(unsigned int *)(v115 + 4), "https", 0xFFFFFFFFLL, 1);
  QString::~QString(&v115);
  QString::~QString(v114);
  if ( v19 )
  {
LABEL_35:
    QCoreApplication::QCoreApplication((QCoreApplication *)v114, v64, (char **)argv, 331522);
    v115 = 2;
    v116 = 0;
    v117 = 0;
    v118 = "default";
    QMessageLogger::critical((QMessageLogger *)&v112);
    QDebug::operator<<(&v112, "Wrong or missed URL scheme for gate (only HTTPS allowed)");
    QDebug::~QDebug((QDebug *)&v112);
    QCommandLineParser::showHelp((QCommandLineParser *)v90, 1);
  }
  gInteractiveRequests = 1;
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v83) )
    goto LABEL_46;
  QString::QString((QString *)&v115, "nonInteractive");
  v61 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( v61 )
  {
    v112 = nullptr;
    v113 = 0x80000000LL;
    QString::QString((QString *)&v107, "nonInteractive");
    QSettings::value((QSettings *)v111, (const QString *)v110, (const QVariant *)&v107);
    QVariant::toString((QVariant *)&v106);
    if ( (unsigned __int8)QString::operator==(v106, "true") )
    {
      QString::~QString(&v106);
      QVariant::~QVariant((QVariant *)v111);
      QString::~QString(&v107);
      QVariant::~QVariant((QVariant *)&v112);
    }
    else
    {
      v115 = 0;
      v116 = 0x80000000LL;
      QString::QString((QString *)&v109, "nonInteractive");
      QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v109);
      QVariant::toString((QVariant *)&v108);
      v55 = QString::operator==(v108, "1");
      QString::~QString(&v108);
      QVariant::~QVariant((QVariant *)v114);
      QString::~QString(&v109);
      QVariant::~QVariant((QVariant *)&v115);
      QString::~QString(&v106);
      QVariant::~QVariant((QVariant *)v111);
      QString::~QString(&v107);
      QVariant::~QVariant((QVariant *)&v112);
      if ( !v55 )
        goto LABEL_47;
    }
LABEL_46:
    gInteractiveRequests = 0;
    goto LABEL_47;
  }
  if ( gIsDaemon[0] )
    goto LABEL_46;
LABEL_47:
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v77) )
  {
    QCommandLineParser::value((QCommandLineParser *)&v102, (const QCommandLineOption *)v90);
    v20 = gSessionConfig[1];
    gSessionConfig[1] = v102;
    v102 = v20;
    QString::~QString(&v102);
  }
  else
  {
    QString::QString((QString *)&v115, "username");
    v37 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
    QString::~QString(&v115);
    if ( v37 )
    {
      v115 = 0;
      v116 = 0x80000000LL;
      QString::QString((QString *)&v112, "username");
      QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
      QVariant::toString((QVariant *)&v103);
      v38 = gSessionConfig[1];
      gSessionConfig[1] = v103;
      v103 = v38;
      QString::~QString(&v103);
      QVariant::~QVariant((QVariant *)v114);
      QString::~QString(&v112);
      QVariant::~QVariant((QVariant *)&v115);
    }
  }
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v76) )
  {
    QCommandLineParser::value((QCommandLineParser *)&v104, (const QCommandLineOption *)v90);
    v21 = gSessionConfig[2];
    gSessionConfig[2] = v104;
    v104 = v21;
    QString::~QString(&v104);
  }
  else
  {
    QString::QString((QString *)&v115, "password");
    v47 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
    QString::~QString(&v115);
    if ( v47 )
    {
      v115 = 0;
      v116 = 0x80000000LL;
      QString::QString((QString *)&v112, "password");
      QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
      QVariant::toString((QVariant *)&v105);
      v48 = gSessionConfig[2];
      gSessionConfig[2] = v105;
      v105 = v48;
      QString::~QString(&v105);
      QVariant::~QVariant((QVariant *)v114);
      QString::~QString(&v112);
      QVariant::~QVariant((QVariant *)&v115);
    }
  }
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v81) )
  {
    QCommandLineParser::value((QCommandLineParser *)&v106, (const QCommandLineOption *)v90);
    v22 = gSessionConfig[3];
    gSessionConfig[3] = v106;
    v106 = v22;
    QString::~QString(&v106);
  }
  else
  {
    QString::QString((QString *)&v115, "certificateCommonName");
    v45 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
    QString::~QString(&v115);
    if ( v45 )
    {
      v115 = 0;
      v116 = 0x80000000LL;
      QString::QString((QString *)&v112, "certificateCommonName");
      QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
      QVariant::toString((QVariant *)&v107);
      v46 = gSessionConfig[3];
      gSessionConfig[3] = v107;
      v107 = v46;
      QString::~QString(&v107);
      QVariant::~QVariant((QVariant *)v114);
      QString::~QString(&v112);
      QVariant::~QVariant((QVariant *)&v115);
    }
  }
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v80) )
  {
    QCommandLineParser::value((QCommandLineParser *)&v115, (const QCommandLineOption *)v90);
    QString::toLatin1_helper_inplace((QString *)v114, (QString *)&v115);
    QByteArray::fromHex((QByteArray *)&v112, (const QByteArray *)v114);
    v23 = (_DWORD *)gSessionConfig[4];
    gSessionConfig[4] = v112;
    v112 = v23;
    QByteArray::~QByteArray(&v112);
    QByteArray::~QByteArray(v114);
    QString::~QString(&v115);
  }
  else
  {
    QString::QString((QString *)&v115, "certificateSha1");
    v43 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
    QString::~QString(&v115);
    if ( v43 )
    {
      v115 = 0;
      v116 = 0x80000000LL;
      QString::QString((QString *)&v112, "certificateSha1");
      QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
      QVariant::toByteArray((QVariant *)v111);
      QByteArray::fromHex((QByteArray *)&v108, (const QByteArray *)v111);
      v44 = gSessionConfig[4];
      gSessionConfig[4] = v108;
      v108 = v44;
      QByteArray::~QByteArray(&v108);
      QByteArray::~QByteArray(v111);
      QVariant::~QVariant((QVariant *)v114);
      QString::~QString(&v112);
      QVariant::~QVariant((QVariant *)&v115);
    }
  }
  if ( *(_DWORD *)(gSessionConfig[4] + 4LL) != 0 && *(_DWORD *)(gSessionConfig[4] + 4LL) != 20 )
  {
    QCoreApplication::QCoreApplication((QCoreApplication *)v114, v64, (char **)argv, 331522);
    v115 = 2;
    v116 = 0;
    v117 = 0;
    v118 = "default";
    QMessageLogger::critical((QMessageLogger *)v111);
    v59 = v111[0];
    if ( *(int *)(v111[0] + 40LL) > 1 )
      *(_DWORD *)(v111[0] + 72LL) |= 1u;
    *(_BYTE *)(v59 + 32) = 0;
    QCoreApplication::translate(
      (QCoreApplication *)&v112,
      "main",
      "Provided SHA1 data doesn't looks like valid hash",
      nullptr,
      -1);
    QDebug::operator<<(v111, &v112);
    QString::~QString(&v112);
    QDebug::~QDebug((QDebug *)v111);
    QCommandLineParser::showHelp((QCommandLineParser *)v90, 1);
  }
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v79) )
  {
    QCommandLineParser::value((QCommandLineParser *)v114, (const QCommandLineOption *)v90);
    v24 = gSessionConfig[5];
    gSessionConfig[5] = v114[0];
    v114[0] = v24;
    QString::~QString(v114);
  }
  else
  {
    QString::QString((QString *)&v115, "certificateContainerPath");
    v41 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
    QString::~QString(&v115);
    if ( v41 )
    {
      v115 = 0;
      v116 = 0x80000000LL;
      QString::QString((QString *)&v112, "certificateContainerPath");
      QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
      QVariant::toString((QVariant *)&v109);
      v42 = (_DWORD *)gSessionConfig[5];
      gSessionConfig[5] = v109;
      v109 = v42;
      QString::~QString(&v109);
      QVariant::~QVariant((QVariant *)v114);
      QString::~QString(&v112);
      QVariant::~QVariant((QVariant *)&v115);
    }
  }
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v78) )
  {
    QCommandLineParser::value((QCommandLineParser *)&v115, (const QCommandLineOption *)v90);
    v25 = gSessionConfig[6];
    gSessionConfig[6] = v115;
    v115 = v25;
    QString::~QString(&v115);
  }
  else
  {
    QString::QString((QString *)&v115, "certificateContainerPIN");
    v39 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
    QString::~QString(&v115);
    if ( v39 )
    {
      v115 = 0;
      v116 = 0x80000000LL;
      QString::QString((QString *)&v112, "certificateContainerPIN");
      QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
      QVariant::toString((QVariant *)v111);
      v40 = gSessionConfig[6];
      gSessionConfig[6] = v111[0];
      v111[0] = v40;
      QString::~QString(v111);
      QVariant::~QVariant((QVariant *)v114);
      QString::~QString(&v112);
      QVariant::~QVariant((QVariant *)&v115);
    }
  }
  if ( (unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v75) )
    goto LABEL_61;
  QString::QString((QString *)&v115, "ignoreCrlErrors");
  v62 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( v62 )
  {
    v112 = nullptr;
    v113 = 0x80000000LL;
    QString::QString((QString *)&v107, "ignoreCrlErrors");
    QSettings::value((QSettings *)v111, (const QString *)v110, (const QVariant *)&v107);
    QVariant::toString((QVariant *)&v106);
    if ( (unsigned __int8)QString::operator==(v106, "true") )
    {
      QString::~QString(&v106);
      QVariant::~QVariant((QVariant *)v111);
      QString::~QString(&v107);
      QVariant::~QVariant((QVariant *)&v112);
    }
    else
    {
      v115 = 0;
      v116 = 0x80000000LL;
      QString::QString((QString *)&v109, "ignoreCrlErrors");
      QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v109);
      QVariant::toString((QVariant *)&v108);
      v56 = QString::operator==(v108, "1");
      QString::~QString(&v108);
      QVariant::~QVariant((QVariant *)v114);
      QString::~QString(&v109);
      QVariant::~QVariant((QVariant *)&v115);
      QString::~QString(&v106);
      QVariant::~QVariant((QVariant *)v111);
      QString::~QString(&v107);
      QVariant::~QVariant((QVariant *)&v112);
      if ( !v56 )
        goto LABEL_94;
    }
LABEL_61:
    LOBYTE(gSessionConfig[7]) = 1;
    goto LABEL_62;
  }
LABEL_94:
  LOBYTE(gSessionConfig[7]) = 0;
LABEL_62:
  if ( !(unsigned __int8)QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v74) )
  {
    QString::QString((QString *)&v115, "keepSession");
    v63 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
    QString::~QString(&v115);
    if ( v63 )
    {
      v112 = nullptr;
      v113 = 0x80000000LL;
      QString::QString((QString *)&v107, "keepSession");
      QSettings::value((QSettings *)v111, (const QString *)v110, (const QVariant *)&v107);
      QVariant::toString((QVariant *)&v106);
      if ( (unsigned __int8)QString::operator==(v106, "true") )
      {
        QString::~QString(&v106);
        QVariant::~QVariant((QVariant *)v111);
        QString::~QString(&v107);
        QVariant::~QVariant((QVariant *)&v112);
        goto LABEL_63;
      }
      v115 = 0;
      v116 = 0x80000000LL;
      QString::QString((QString *)&v109, "keepSession");
      QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v109);
      QVariant::toString((QVariant *)&v108);
      v54 = QString::operator==(v108, "1");
      QString::~QString(&v108);
      QVariant::~QVariant((QVariant *)v114);
      QString::~QString(&v109);
      QVariant::~QVariant((QVariant *)&v115);
      QString::~QString(&v106);
      QVariant::~QVariant((QVariant *)v111);
      QString::~QString(&v107);
      QVariant::~QVariant((QVariant *)&v112);
      if ( v54 )
        goto LABEL_63;
    }
    BYTE1(gSessionConfig[7]) = 0;
    goto LABEL_64;
  }
LABEL_63:
  BYTE1(gSessionConfig[7]) = 1;
LABEL_64:
  QString::QString((QString *)&v115, "operationsTimeout");
  v26 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( !v26 )
    goto LABEL_65;
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v112, "operationsTimeout");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
  HIDWORD(gSessionConfig[7]) = QVariant::toInt((QVariant *)v114, &v65);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v112);
  QVariant::~QVariant((QVariant *)&v115);
  if ( !v65 )
LABEL_65:
    HIDWORD(gSessionConfig[7]) = 150000;
  QString::QString((QString *)&v115, "refreshCount");
  v27 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( !v27 )
    goto LABEL_67;
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v112, "refreshCount");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
  LOWORD(gSessionConfig[8]) = QVariant::toInt((QVariant *)v114, &v65);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v112);
  QVariant::~QVariant((QVariant *)&v115);
  if ( !v65 )
LABEL_67:
    LOWORD(gSessionConfig[8]) = 5;
  QString::QString((QString *)&v115, "refreshInterval");
  v28 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( !v28 )
    goto LABEL_69;
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v112, "refreshInterval");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
  HIDWORD(gSessionConfig[8]) = QVariant::toInt((QVariant *)v114, &v65);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v112);
  QVariant::~QVariant((QVariant *)&v115);
  if ( !v65 )
LABEL_69:
    HIDWORD(gSessionConfig[8]) = 5000;
  QString::QString((QString *)&v115, "reconnectInterval");
  v29 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( !v29 )
    goto LABEL_71;
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v112, "reconnectInterval");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
  LODWORD(gSessionConfig[9]) = QVariant::toInt((QVariant *)v114, &v65);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v112);
  QVariant::~QVariant((QVariant *)&v115);
  if ( !v65 )
LABEL_71:
    LODWORD(gSessionConfig[9]) = 10;
  QString::QString((QString *)&v115, "dynamicTunnelPingInterval");
  v30 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( !v30 )
    goto LABEL_73;
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v112, "dynamicTunnelPingInterval");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
  HIDWORD(gSessionConfig[9]) = QVariant::toInt((QVariant *)v114, &v65);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v112);
  QVariant::~QVariant((QVariant *)&v115);
  if ( !v65 )
LABEL_73:
    HIDWORD(gSessionConfig[9]) = 25000;
  QString::QString((QString *)&v115, "dynamicTunnelPingWatchdogTimeout");
  v31 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( !v31 )
    goto LABEL_75;
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v112, "dynamicTunnelPingWatchdogTimeout");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
  LODWORD(gSessionConfig[10]) = QVariant::toInt((QVariant *)v114, &v65);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v112);
  QVariant::~QVariant((QVariant *)&v115);
  if ( !v65 )
LABEL_75:
    LODWORD(gSessionConfig[10]) = 60000;
  QString::QString((QString *)&v115, "dynamicTunnelForceMTU");
  v32 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( !v32 )
    goto LABEL_77;
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v112, "dynamicTunnelForceMTU");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v112);
  WORD2(gSessionConfig[10]) = QVariant::toInt((QVariant *)v114, &v65);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v112);
  QVariant::~QVariant((QVariant *)&v115);
  if ( !v65 )
LABEL_77:
    WORD2(gSessionConfig[10]) = 0;
  QString::QString((QString *)&v115, "dynamicTunnelOverridePrimaryInterface");
  v33 = QSettings::contains((QSettings *)v110, (const QString *)&v115);
  QString::~QString(&v115);
  if ( !v33 )
    goto LABEL_79;
  v112 = nullptr;
  v113 = 0x80000000LL;
  QString::QString((QString *)&v107, "dynamicTunnelOverridePrimaryInterface");
  QSettings::value((QSettings *)v111, (const QString *)v110, (const QVariant *)&v107);
  QVariant::toString((QVariant *)&v106);
  if ( (unsigned __int8)QString::operator==(v106, "true") )
  {
    QString::~QString(&v106);
    QVariant::~QVariant((QVariant *)v111);
    QString::~QString(&v107);
    QVariant::~QVariant((QVariant *)&v112);
LABEL_104:
    BYTE6(gSessionConfig[10]) = 1;
    goto LABEL_80;
  }
  v115 = 0;
  v116 = 0x80000000LL;
  QString::QString((QString *)&v109, "dynamicTunnelOverridePrimaryInterface");
  QSettings::value((QSettings *)v114, (const QString *)v110, (const QVariant *)&v109);
  QVariant::toString((QVariant *)&v108);
  v53 = QString::operator==(v108, "1");
  QString::~QString(&v108);
  QVariant::~QVariant((QVariant *)v114);
  QString::~QString(&v109);
  QVariant::~QVariant((QVariant *)&v115);
  QString::~QString(&v106);
  QVariant::~QVariant((QVariant *)v111);
  QString::~QString(&v107);
  QVariant::~QVariant((QVariant *)&v112);
  if ( v53 )
    goto LABEL_104;
LABEL_79:
  BYTE6(gSessionConfig[10]) = 0;
LABEL_80:
  gDisableProxy = QCommandLineParser::isSet((QCommandLineParser *)v90, (const QCommandLineOption *)v87);
  gDisableGOST = 0;
  v60 = (QUrl *)Logger::globalInstance((Logger *)v90);
  v34 = gIsDaemon[0];
  QFileInfo::QFileInfo((QFileInfo *)v111, (const QString *)&v67);
  QFileInfo::fileName((QFileInfo *)&v109);
  QFileInfo::QFileInfo((QFileInfo *)&v115, (const QString *)&v67);
  QFileInfo::dir((QFileInfo *)v114);
  QDir::absolutePath((QDir *)&v112);
  Logger::open(v60, gJournalLogLevel, gStdoutLogLevel, &v112, &v109, v34);
  QString::~QString(&v112);
  QDir::~QDir(v114);
  QFileInfo::~QFileInfo((QFileInfo *)&v115);
  QString::~QString(&v109);
  QFileInfo::~QFileInfo((QFileInfo *)v111);
  v35 = application(v64[0], (char **)argv);
  QList<QString>::~QList(&v66);
  QString::~QString(&v67);
  QSettings::~QSettings((QSettings *)v110);
  QString::~QString(&v68);
  QFileInfo::~QFileInfo((QFileInfo *)v69);
  QString::~QString(&v70);
  QString::~QString(&v71);
  QList<QString>::~QList(&v72);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v73);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v74);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v75);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v76);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v77);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v78);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v79);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v80);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v81);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v82);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v83);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v84);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v85);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v86);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v87);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v88);
  QCommandLineOption::~QCommandLineOption((QCommandLineOption *)v89);
  QCommandLineParser::~QCommandLineParser((QCommandLineParser *)v90);
  return v35;
}
