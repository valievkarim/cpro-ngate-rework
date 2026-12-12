// EA 0x51aa40 _ZN13gatewayConfig13parseFromJSonER10QByteArray
__int64 __fastcall gatewayConfig::parseFromJSon(gatewayConfig *this, QByteArray *a2)
{
  __int64 v2; // rax
  __int64 v3; // rdx
  __int64 v5; // rdx
  __int64 v6; // rdx
  __int64 v7; // rdx
  __int64 v8; // rax
  __int64 v9; // rdx
  __int64 v10; // rax
  __int64 v11; // rdx
  int v12; // edx
  __int64 v13; // rdx
  int v14; // ebx
  __int64 v15; // rdx
  int v16; // ebx
  __int64 v17; // rdx
  __int64 v18; // rdx
  int v19; // edx
  __int64 v20; // rdx
  int v21; // ebx
  __int64 v22; // rdx
  __int64 v23; // rdx
  __int64 v24; // rdx
  char isNull; // bl
  __int64 v26; // rdx
  __int64 v27; // rdx
  char v28; // bl
  __int64 v29; // rdx
  __int64 v30; // rdx
  __int64 v31; // rdx
  __int64 v32; // rdx
  __int64 v33; // rdx
  __int64 v34; // rdx
  __int64 v35; // rdx
  __int64 v36; // rax
  unsigned int v37; // ebx
  __int64 v38; // rdx
  __int64 v39; // rdx
  __int64 v40; // rdx
  __int64 v41; // rax
  __int64 v42; // rdx
  __int64 v43; // rdx
  __int64 v44; // rdx
  __int64 v45; // rdx
  __int64 v46; // rdx
  __int64 v47; // rdx
  __int64 v48; // rdx
  __int64 v49; // rdx
  __int64 v50; // rdx
  __int64 v51; // rdx
  __int64 v52; // rdx
  __int64 v53; // rdx
  __int64 v54; // rdx
  __int64 v55; // rdx
  __int64 v56; // rdx
  __int64 v57; // rdx
  __int64 v58; // rdx
  __int64 v59; // rdx
  QJsonArray *v60; // [rsp+8h] [rbp-150h]
  QJsonArray *v61; // [rsp+10h] [rbp-148h]
  int v62; // [rsp+10h] [rbp-148h]
  QJsonArray *v63; // [rsp+20h] [rbp-138h]
  int v64; // [rsp+20h] [rbp-138h]
  QJsonArray *v65; // [rsp+30h] [rbp-128h]
  char v66; // [rsp+38h] [rbp-120h]
  char v67; // [rsp+38h] [rbp-120h]
  char v68; // [rsp+38h] [rbp-120h]
  unsigned int v69; // [rsp+58h] [rbp-100h]
  char v70; // [rsp+5Fh] [rbp-F9h]
  _BYTE v71[8]; // [rsp+60h] [rbp-F8h] BYREF
  _BYTE v72[8]; // [rsp+68h] [rbp-F0h] BYREF
  _BYTE v73[8]; // [rsp+70h] [rbp-E8h] BYREF
  _BYTE v74[8]; // [rsp+78h] [rbp-E0h] BYREF
  __int64 v75; // [rsp+80h] [rbp-D8h] BYREF
  _BYTE v76[4]; // [rsp+88h] [rbp-D0h] BYREF
  int v77; // [rsp+8Ch] [rbp-CCh]
  _BYTE v78[8]; // [rsp+90h] [rbp-C8h] BYREF
  __int64 v79; // [rsp+98h] [rbp-C0h]
  _BYTE v80[8]; // [rsp+A0h] [rbp-B8h] BYREF
  __int64 v81; // [rsp+A8h] [rbp-B0h]
  _BYTE v82[16]; // [rsp+B0h] [rbp-A8h] BYREF
  _BYTE v83[16]; // [rsp+C0h] [rbp-98h] BYREF
  _QWORD v84[2]; // [rsp+D0h] [rbp-88h] BYREF
  __int64 v85; // [rsp+E0h] [rbp-78h] BYREF
  __int64 v86; // [rsp+E8h] [rbp-70h]
  __int64 v87; // [rsp+F0h] [rbp-68h] BYREF
  __int64 v88; // [rsp+F8h] [rbp-60h]
  __int64 v89; // [rsp+100h] [rbp-58h] BYREF
  __int64 v90; // [rsp+108h] [rbp-50h]
  __int64 v91; // [rsp+110h] [rbp-48h]
  char *v92; // [rsp+118h] [rbp-40h]

  QJsonDocument::fromJson(&v89, a2, v76);
  QJsonDocument::swap(this, (QJsonDocument *)&v89);
  QJsonDocument::~QJsonDocument((QJsonDocument *)&v89);
  QJsonDocument::object((QJsonDocument *)&v89);
  v2 = *((_QWORD *)this + 2);
  *((_QWORD *)this + 2) = v90;
  v90 = v2;
  QJsonObject::~QJsonObject((QJsonObject *)&v89);
  if ( v77 )
  {
    v89 = 2;
    v92 = "default";
    v90 = 0;
    v91 = 0;
    QMessageLogger::critical((QMessageLogger *)&v87);
    QDebug::operator<<(&v87, "Error while parsing json file");
    goto LABEL_5;
  }
  QString::QString((QString *)v82, "Version");
  v60 = (gatewayConfig *)((char *)this + 8);
  v87 = QJsonObject::operator[]((char *)this + 8, v82);
  v88 = v3;
  if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v87) == 128 )
  {
    QString::~QString(v82);
LABEL_4:
    v89 = 2;
    v90 = 0;
    v91 = 0;
    v92 = "default";
    QMessageLogger::critical((QMessageLogger *)&v87);
    QDebug::operator<<(&v87, "Error while parsing config version");
LABEL_5:
    QDebug::~QDebug((QDebug *)&v87);
    return 0;
  }
  QString::QString((QString *)v84, "Version");
  v89 = QJsonObject::operator[](v60, v84);
  v90 = v5;
  QJsonValueRef::toString((QJsonValueRef *)v83);
  QString::QString((QString *)&v85, "1");
  v69 = QString::compare(v83, &v85, 1);
  QString::~QString(&v85);
  QString::~QString(v83);
  QString::~QString(v84);
  QString::~QString(v82);
  if ( v69 )
    goto LABEL_4;
  v89 = 2;
  v90 = 0;
  v91 = 0;
  v92 = "default";
  QMessageLogger::debug((QMessageLogger *)v83);
  v61 = (QJsonArray *)QDebug::operator<<(v83, "Parsing JSON tunnels description file. File version");
  QString::QString((QString *)&v85, "Version");
  v87 = QJsonObject::operator[](v60, &v85);
  v88 = v6;
  QJsonValueRef::toString((QJsonValueRef *)v84);
  QDebug::operator<<(v61, v84);
  QString::~QString(v84);
  QString::~QString(&v85);
  QDebug::~QDebug((QDebug *)v83);
  QString::QString((QString *)&v85, "TCPTunnels");
  v89 = QJsonObject::operator[](v60, &v85);
  v90 = v7;
  QJsonValueRef::toArray((QJsonValueRef *)&v87);
  v63 = (gatewayConfig *)((char *)this + 24);
  v8 = *((_QWORD *)this + 4);
  *((_QWORD *)this + 4) = v88;
  v88 = v8;
  QJsonArray::~QJsonArray((QJsonArray *)&v87);
  QString::~QString(&v85);
  QString::QString((QString *)&v85, "IPTunnels");
  v89 = QJsonObject::operator[](v60, &v85);
  v90 = v9;
  QJsonValueRef::toArray((QJsonValueRef *)&v87);
  v10 = *((_QWORD *)this + 6);
  v65 = (gatewayConfig *)((char *)this + 40);
  *((_QWORD *)this + 6) = v88;
  v88 = v10;
  QJsonArray::~QJsonArray((QJsonArray *)&v87);
  QString::~QString(&v85);
  if ( !(unsigned int)QJsonArray::size((gatewayConfig *)((char *)this + 24)) && !(unsigned int)QJsonArray::size(v65) )
  {
    v89 = 2;
    v90 = 0;
    v91 = 0;
    v92 = "default";
    QMessageLogger::critical((QMessageLogger *)&v87);
    QDebug::operator<<(&v87, "There is no IP or TCP tunnels. Nothing to do.");
    goto LABEL_5;
  }
  v62 = 0;
  if ( (int)QJsonArray::size(v63) <= 0 )
    goto LABEL_22;
  do
  {
    v89 = QJsonArray::operator[](v63, (unsigned int)v62);
    v90 = v11;
    QJsonValueRef::toObject((QJsonValueRef *)v83);
    v75 = QString::fromAscii_helper((QString *)"Name", (const char *)4, v12);
    v84[0] = QJsonObject::operator[](v83, &v75);
    v84[1] = v13;
    QJsonValueRef::toValue((QJsonValueRef *)&v89);
    v14 = QJsonValue::type((QJsonValue *)&v89);
    QJsonValue::~QJsonValue((QJsonValue *)&v89);
    if ( v14 != 3 )
    {
      QString::~QString(&v75);
      goto LABEL_13;
    }
    QString::QString((QString *)v78, "Description");
    v85 = QJsonObject::operator[](v83, v78);
    v86 = v15;
    QJsonValueRef::toValue((QJsonValueRef *)&v89);
    v16 = QJsonValue::type((QJsonValue *)&v89);
    QJsonValue::~QJsonValue((QJsonValue *)&v89);
    if ( v16 != 3 )
    {
      QString::~QString(v78);
      QString::~QString(&v75);
      goto LABEL_13;
    }
    QString::QString((QString *)v80, "LocalPort");
    v87 = QJsonObject::operator[](v83, v80);
    v88 = v17;
    if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v87) != 2 )
      goto LABEL_12;
    QString::QString((QString *)v82, "RemoteURI");
    v89 = QJsonObject::operator[](v83, v82);
    v90 = v18;
    if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v89) != 3 )
    {
      QString::~QString(v82);
LABEL_12:
      QString::~QString(v80);
      QString::~QString(v78);
      QString::~QString(&v75);
LABEL_13:
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(&v87, "Error while parsing tcp tunnel entry");
      QDebug::~QDebug((QDebug *)&v87);
LABEL_14:
      QJsonObject::~QJsonObject((QJsonObject *)v83);
      return 0;
    }
    QString::~QString(v82);
    QString::~QString(v80);
    QString::~QString(v78);
    QString::~QString(&v75);
    v87 = QString::fromAscii_helper((QString *)"RemoteURI", (const char *)9, v19);
    v89 = QJsonObject::operator[](v83, &v87);
    v90 = v20;
    QJsonValueRef::toString((QJsonValueRef *)&v85);
    QUrl::QUrl(v84, &v85, 0);
    QString::~QString(&v85);
    QString::~QString(&v87);
    if ( !(unsigned __int8)QUrl::isValid((QUrl *)v84) )
    {
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(&v87, "Error while parsing URI from tcp tunnel entry");
LABEL_32:
      QDebug::~QDebug((QDebug *)&v87);
      QUrl::~QUrl((QUrl *)v84);
      goto LABEL_14;
    }
    QUrl::scheme((QUrl *)&v89);
    v21 = QString::compare_helper(*(_QWORD *)(v89 + 16) + v89, *(unsigned int *)(v89 + 4), "wss", 0xFFFFFFFFLL, 1);
    QString::~QString(&v89);
    if ( v21 )
    {
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(
        &v87,
        "Bad protocol scheme in supplied tcp tunnel URI entry. WSS (ssl based websocket) is expected");
      goto LABEL_32;
    }
    QUrl::~QUrl((QUrl *)v84);
    QJsonObject::~QJsonObject((QJsonObject *)v83);
    ++v62;
  }
  while ( v62 < (int)QJsonArray::size(v63) );
LABEL_22:
  while ( (int)v69 < (int)QJsonArray::size(v65) )
  {
    v89 = QJsonArray::operator[](v65, v69);
    v90 = v22;
    QJsonValueRef::toObject((QJsonValueRef *)v82);
    QJsonArray::QJsonArray((QJsonArray *)v80);
    QJsonArray::QJsonArray((QJsonArray *)v78);
    QString::QString((QString *)&v75, "ClientAddress");
    v87 = QJsonObject::operator[](v82, &v75);
    v88 = v23;
    if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v87) != 3 )
    {
      QString::~QString(&v75);
LABEL_25:
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(&v87, "Error while parsing 'ClientAddress' prop of 'IPTunnels'");
LABEL_26:
      QDebug::~QDebug((QDebug *)&v87);
      goto LABEL_27;
    }
    QString::QString((QString *)&v85, "ClientAddress");
    v89 = QJsonObject::operator[](v82, &v85);
    v90 = v24;
    QJsonValueRef::toString((QJsonValueRef *)v84);
    QHostAddress::QHostAddress((QHostAddress *)v83, (const QString *)v84);
    isNull = QHostAddress::isNull((QHostAddress *)v83);
    QHostAddress::~QHostAddress((QHostAddress *)v83);
    QString::~QString(v84);
    QString::~QString(&v85);
    QString::~QString(&v75);
    if ( isNull )
      goto LABEL_25;
    QString::QString((QString *)&v75, "Netmask");
    v87 = QJsonObject::operator[](v82, &v75);
    v88 = v26;
    if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v87) != 3 )
    {
      QString::~QString(&v75);
LABEL_37:
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(&v87, "Error while parsing 'Netmask' prop of 'IPTunnels'");
      goto LABEL_26;
    }
    QString::QString((QString *)&v85, "Netmask");
    v89 = QJsonObject::operator[](v82, &v85);
    v90 = v27;
    QJsonValueRef::toString((QJsonValueRef *)v84);
    QHostAddress::QHostAddress((QHostAddress *)v83, (const QString *)v84);
    v28 = QHostAddress::isNull((QHostAddress *)v83);
    QHostAddress::~QHostAddress((QHostAddress *)v83);
    QString::~QString(v84);
    QString::~QString(&v85);
    QString::~QString(&v75);
    if ( v28 )
      goto LABEL_37;
    QString::QString((QString *)&v75, "GatewayAddress");
    v87 = QJsonObject::operator[](v82, &v75);
    v88 = v29;
    if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v87) != 3 )
    {
      QString::~QString(&v75);
LABEL_41:
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(&v87, "Error while parsing 'GatewayAddress' prop of 'IPTunnels'");
      goto LABEL_26;
    }
    QString::QString((QString *)&v85, "GatewayAddress");
    v89 = QJsonObject::operator[](v82, &v85);
    v90 = v30;
    QJsonValueRef::toString((QJsonValueRef *)v84);
    QHostAddress::QHostAddress((QHostAddress *)v83, (const QString *)v84);
    v70 = QHostAddress::isNull((QHostAddress *)v83);
    QHostAddress::~QHostAddress((QHostAddress *)v83);
    QString::~QString(v84);
    QString::~QString(&v85);
    QString::~QString(&v75);
    if ( v70 )
      goto LABEL_41;
    QString::QString((QString *)&v87, "RemoteURI");
    v89 = QJsonObject::operator[](v82, &v87);
    v90 = v31;
    QJsonValueRef::toString((QJsonValueRef *)&v85);
    QUrl::QUrl(v71, &v85, 0);
    QString::~QString(&v85);
    QString::~QString(&v87);
    if ( !(unsigned __int8)QUrl::isValid((QUrl *)v71) )
    {
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(&v87, "Error while parsing URI from ip tunnel entry");
      goto LABEL_49;
    }
    QUrl::scheme((QUrl *)&v89);
    v64 = QString::compare_helper(*(_QWORD *)(v89 + 16) + v89, *(unsigned int *)(v89 + 4), "wss", 0xFFFFFFFFLL, 1);
    QString::~QString(&v89);
    if ( v64 )
    {
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(
        &v87,
        "Bad protocol scheme in supplied ip tunnel URI entry. WSS (ssl based websocket) is expected");
      goto LABEL_49;
    }
    QString::QString((QString *)&v75, "MTU");
    v85 = QJsonObject::operator[](v82, &v75);
    v86 = v32;
    if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v85) != 2 )
    {
      QString::~QString(&v75);
      goto LABEL_48;
    }
    QString::QString((QString *)v83, "MTU");
    v87 = QJsonObject::operator[](v82, v83);
    v88 = v33;
    if ( (int)QJsonValueRef::toInt((QJsonValueRef *)&v87) <= 49 )
    {
      QString::~QString(v83);
      QString::~QString(&v75);
LABEL_48:
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(&v87, "Error while parsing 'MTU' prop of 'IPTunnels'");
LABEL_49:
      QDebug::~QDebug((QDebug *)&v87);
      goto LABEL_50;
    }
    QString::QString((QString *)v84, "MTU");
    v89 = QJsonObject::operator[](v82, v84);
    v90 = v34;
    if ( (int)QJsonValueRef::toInt((QJsonValueRef *)&v89) > 1500 )
    {
      QString::~QString(v84);
      QString::~QString(v83);
      QString::~QString(&v75);
      goto LABEL_48;
    }
    QString::~QString(v84);
    QString::~QString(v83);
    QString::~QString(&v75);
    QString::QString((QString *)&v85, "Metric");
    if ( (unsigned __int8)QJsonObject::contains((QJsonObject *)v82, (const QString *)&v85) )
    {
      QString::QString((QString *)&v87, "Metric");
      v89 = QJsonObject::operator[](v82, &v87);
      v90 = v47;
      if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v89) == 5 )
      {
        QString::~QString(&v87);
        QString::~QString(&v85);
        QString::QString((QString *)&v87, "Metric");
        v89 = QJsonObject::operator[](v82, &v87);
        v90 = v48;
        QJsonValueRef::toObject((QJsonValueRef *)v83);
        QString::~QString(&v87);
        QString::QString((QString *)&v85, "Interface");
        if ( (unsigned __int8)QJsonObject::contains((QJsonObject *)v83, (const QString *)&v85) )
        {
          QString::QString((QString *)&v87, "Interface");
          v89 = QJsonObject::operator[](v83, &v87);
          v90 = v52;
          if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v89) == 5 )
          {
            QString::~QString(&v87);
            QString::~QString(&v85);
            QString::QString((QString *)&v87, "Interface");
            v89 = QJsonObject::operator[](v82, &v87);
            v90 = v53;
            QJsonValueRef::toObject((QJsonValueRef *)v84);
            QString::~QString(&v87);
            QString::QString((QString *)v72, "Linux");
            if ( (unsigned __int8)QJsonObject::contains((QJsonObject *)v84, (const QString *)v72) )
            {
              QString::QString((QString *)v73, "Linux");
              v85 = QJsonObject::operator[](v84, v73);
              v86 = v56;
              if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v85) != 2 )
              {
                QString::~QString(v73);
                QString::~QString(v72);
                goto LABEL_100;
              }
              QString::QString((QString *)v74, "Linux");
              v87 = QJsonObject::operator[](v84, v74);
              v88 = v57;
              if ( (int)QJsonValueRef::toInt((QJsonValueRef *)&v87) < 0 )
                goto LABEL_99;
              QString::QString((QString *)&v75, "Linux");
              v89 = QJsonObject::operator[](v84, &v75);
              v90 = v58;
              if ( (int)QJsonValueRef::toInt((QJsonValueRef *)&v89) > 0xFFFF )
              {
                QString::~QString(&v75);
LABEL_99:
                QString::~QString(v74);
                QString::~QString(v73);
                QString::~QString(v72);
LABEL_100:
                v89 = 2;
                v90 = 0;
                v91 = 0;
                v92 = "default";
                QMessageLogger::critical((QMessageLogger *)&v87);
                QDebug::operator<<(&v87, "Error while parsing 'Metric/Interface/Linux' prop of 'IPTunnels'");
LABEL_96:
                QDebug::~QDebug((QDebug *)&v87);
                QJsonObject::~QJsonObject((QJsonObject *)v84);
                QJsonObject::~QJsonObject((QJsonObject *)v83);
LABEL_50:
                QUrl::~QUrl((QUrl *)v71);
LABEL_27:
                QJsonArray::~QJsonArray((QJsonArray *)v78);
                QJsonArray::~QJsonArray((QJsonArray *)v80);
                QJsonObject::~QJsonObject((QJsonObject *)v82);
                return 0;
              }
              QString::~QString(&v75);
              QString::~QString(v74);
              QString::~QString(v73);
              QString::~QString(v72);
            }
            else
            {
              QString::~QString(v72);
            }
            QJsonObject::~QJsonObject((QJsonObject *)v84);
          }
          else
          {
            QString::~QString(&v87);
            QString::~QString(&v85);
          }
        }
        else
        {
          QString::~QString(&v85);
        }
        QString::QString((QString *)&v85, "Route");
        if ( (unsigned __int8)QJsonObject::contains((QJsonObject *)v83, (const QString *)&v85) )
        {
          QString::QString((QString *)&v87, "Route");
          v89 = QJsonObject::operator[](v83, &v87);
          v90 = v50;
          if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v89) == 5 )
          {
            QString::~QString(&v87);
            QString::~QString(&v85);
            QString::QString((QString *)&v87, "Route");
            v89 = QJsonObject::operator[](v82, &v87);
            v90 = v51;
            QJsonValueRef::toObject((QJsonValueRef *)v84);
            QString::~QString(&v87);
            QString::QString((QString *)v72, "Linux");
            if ( (unsigned __int8)QJsonObject::contains((QJsonObject *)v84, (const QString *)v72) )
            {
              QString::QString((QString *)v73, "Linux");
              v85 = QJsonObject::operator[](v84, v73);
              v86 = v54;
              if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v85) != 2 )
              {
                QString::~QString(v73);
                QString::~QString(v72);
LABEL_95:
                v89 = 2;
                v90 = 0;
                v91 = 0;
                v92 = "default";
                QMessageLogger::critical((QMessageLogger *)&v87);
                QDebug::operator<<(&v87, "Error while parsing 'Metric/Route/Linux' prop of 'IPTunnels'");
                goto LABEL_96;
              }
              QString::QString((QString *)v74, "Linux");
              v87 = QJsonObject::operator[](v84, v74);
              v88 = v55;
              if ( (int)QJsonValueRef::toInt((QJsonValueRef *)&v87) < 0 )
                goto LABEL_94;
              QString::QString((QString *)&v75, "Linux");
              v89 = QJsonObject::operator[](v84, &v75);
              v90 = v59;
              if ( (int)QJsonValueRef::toInt((QJsonValueRef *)&v89) > 0xFFFF )
              {
                QString::~QString(&v75);
LABEL_94:
                QString::~QString(v74);
                QString::~QString(v73);
                QString::~QString(v72);
                goto LABEL_95;
              }
              QString::~QString(&v75);
              QString::~QString(v74);
              QString::~QString(v73);
              QString::~QString(v72);
            }
            else
            {
              QString::~QString(v72);
            }
            QJsonObject::~QJsonObject((QJsonObject *)v84);
          }
          else
          {
            QString::~QString(&v87);
            QString::~QString(&v85);
          }
        }
        else
        {
          QString::~QString(&v85);
        }
        QJsonObject::~QJsonObject((QJsonObject *)v83);
      }
      else
      {
        QString::~QString(&v87);
        QString::~QString(&v85);
      }
    }
    else
    {
      QString::~QString(&v85);
    }
    QString::QString((QString *)&v87, "DNSs");
    v89 = QJsonObject::operator[](v82, &v87);
    v90 = v35;
    QJsonValueRef::toArray((QJsonValueRef *)&v85);
    v36 = v81;
    v37 = 0;
    v81 = v86;
    v86 = v36;
    QJsonArray::~QJsonArray((QJsonArray *)&v85);
    QString::~QString(&v87);
    while ( (int)v37 < (int)QJsonArray::size((QJsonArray *)v80) )
    {
      v87 = QJsonArray::operator[](v80, v37);
      v88 = v38;
      if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v87) != 3
        || (v89 = QJsonArray::operator[](v80, v37),
            v90 = v39,
            QJsonValueRef::toString((QJsonValueRef *)&v85),
            QHostAddress::QHostAddress((QHostAddress *)v84, (const QString *)&v85),
            v66 = QHostAddress::isNull((QHostAddress *)v84),
            QHostAddress::~QHostAddress((QHostAddress *)v84),
            QString::~QString(&v85),
            v66) )
      {
        v89 = 2;
        v90 = 0;
        v91 = 0;
        v92 = "default";
        QMessageLogger::critical((QMessageLogger *)&v87);
        QDebug::operator<<(&v87, "Error while parsing DNS entry of 'IPTunnels'");
        goto LABEL_49;
      }
      ++v37;
    }
    QString::QString((QString *)&v85, "Subnets");
    v89 = QJsonObject::operator[](v82, &v85);
    v90 = v40;
    QJsonValueRef::toArray((QJsonValueRef *)&v87);
    v41 = v79;
    v79 = v88;
    v88 = v41;
    QJsonArray::~QJsonArray((QJsonArray *)&v87);
    QString::~QString(&v85);
    if ( !(unsigned int)QJsonArray::size((QJsonArray *)v78) )
    {
      v89 = 2;
      v90 = 0;
      v91 = 0;
      v92 = "default";
      QMessageLogger::critical((QMessageLogger *)&v87);
      QDebug::operator<<(&v87, "There is no defined subnets (resources) IP tunnel.");
      goto LABEL_49;
    }
    while ( v64 < (int)QJsonArray::size((QJsonArray *)v78) )
    {
      v89 = QJsonArray::operator[](v78, (unsigned int)v64);
      v90 = v42;
      QJsonValueRef::toObject((QJsonValueRef *)&v85);
      QString::QString((QString *)v74, "Network");
      v87 = QJsonObject::operator[](&v85, v74);
      v88 = v43;
      if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v87) != 3 )
      {
        QString::~QString(v74);
LABEL_66:
        v89 = 2;
        v90 = 0;
        v91 = 0;
        v92 = "default";
        QMessageLogger::critical((QMessageLogger *)&v87);
        QDebug::operator<<(&v87, "Error while parsing 'Network' prop of 'IpTunnel' subnet (resource)");
        goto LABEL_67;
      }
      QString::QString((QString *)v84, "Network");
      v89 = QJsonObject::operator[](&v85, v84);
      v90 = v44;
      QJsonValueRef::toString((QJsonValueRef *)v83);
      QHostAddress::QHostAddress((QHostAddress *)&v75, (const QString *)v83);
      v67 = QHostAddress::isNull((QHostAddress *)&v75);
      QHostAddress::~QHostAddress((QHostAddress *)&v75);
      QString::~QString(v83);
      QString::~QString(v84);
      QString::~QString(v74);
      if ( v67 )
        goto LABEL_66;
      QString::QString((QString *)v74, "Netmask");
      v87 = QJsonObject::operator[](&v85, v74);
      v88 = v45;
      if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v87) != 3 )
      {
        QString::~QString(v74);
LABEL_71:
        v89 = 2;
        v90 = 0;
        v91 = 0;
        v92 = "default";
        QMessageLogger::critical((QMessageLogger *)&v87);
        QDebug::operator<<(&v87, "Error while parsing 'Netmask' prop of 'IpTunnel' subnet (resource)");
LABEL_67:
        QDebug::~QDebug((QDebug *)&v87);
        QJsonObject::~QJsonObject((QJsonObject *)&v85);
        goto LABEL_50;
      }
      QString::QString((QString *)v84, "Netmask");
      v89 = QJsonObject::operator[](&v85, v84);
      v90 = v46;
      QJsonValueRef::toString((QJsonValueRef *)v83);
      QHostAddress::QHostAddress((QHostAddress *)&v75, (const QString *)v83);
      v68 = QHostAddress::isNull((QHostAddress *)&v75);
      QHostAddress::~QHostAddress((QHostAddress *)&v75);
      QString::~QString(v83);
      QString::~QString(v84);
      QString::~QString(v74);
      if ( v68 )
        goto LABEL_71;
      QJsonObject::~QJsonObject((QJsonObject *)&v85);
      ++v64;
    }
    QJsonValue::QJsonValue((QJsonValue *)&v89, (const QJsonObject *)v82);
    v87 = QJsonArray::operator[](v65, v69);
    v88 = v49;
    QJsonValueRef::operator=(&v87, &v89);
    QJsonValue::~QJsonValue((QJsonValue *)&v89);
    QUrl::~QUrl((QUrl *)v71);
    QJsonArray::~QJsonArray((QJsonArray *)v78);
    QJsonArray::~QJsonArray((QJsonArray *)v80);
    QJsonObject::~QJsonObject((QJsonObject *)v82);
    ++v69;
  }
  return 1;
}
