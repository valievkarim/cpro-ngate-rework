// EA 0x51df80 _ZN13gatewayConfig26parseRefreshCookieFromJSonER10QByteArray
gatewayConfig *__fastcall gatewayConfig::parseRefreshCookieFromJSon(gatewayConfig *this, QByteArray *a2)
{
  __int64 v3; // rdx
  int v4; // edx
  __int64 v5; // rdx
  __int64 v6; // [rsp+0h] [rbp-88h] BYREF
  __int64 v7; // [rsp+8h] [rbp-80h] BYREF
  __int64 v8; // [rsp+10h] [rbp-78h] BYREF
  _BYTE v9[4]; // [rsp+18h] [rbp-70h] BYREF
  int v10; // [rsp+1Ch] [rbp-6Ch]
  _BYTE v11[16]; // [rsp+20h] [rbp-68h] BYREF
  __int64 v12; // [rsp+30h] [rbp-58h] BYREF
  __int64 v13; // [rsp+38h] [rbp-50h]
  __int64 v14; // [rsp+40h] [rbp-48h]
  char *v15; // [rsp+48h] [rbp-40h]

  QJsonDocument::fromJson(&v6, a2, v9);
  QJsonDocument::object((QJsonDocument *)v11);
  if ( v10 )
  {
    v12 = 2;
    v13 = 0;
    v14 = 0;
    v15 = "default";
    QMessageLogger::critical((QMessageLogger *)&v8);
    QDebug::operator<<(&v8, "Error while parsing JSon refresh file");
  }
  else
  {
    QJsonObject::keys((QJsonObject *)&v7);
    if ( *(_DWORD *)(v7 + 12) - *(_DWORD *)(v7 + 8) == 1 )
    {
      QString::QString((QString *)&v8, "AuthCookie");
      v12 = QJsonObject::operator[](v11, &v8);
      v13 = v3;
      if ( (unsigned int)QJsonValueRef::type((QJsonValueRef *)&v12) == 3 )
      {
        QString::~QString(&v8);
        QList<QString>::~QList(&v7);
        v8 = QString::fromAscii_helper((QString *)"AuthCookie", (const char *)0xA, v4);
        v12 = QJsonObject::operator[](v11, &v8);
        v13 = v5;
        QJsonValueRef::toString(this);
        QString::~QString(&v8);
        goto LABEL_4;
      }
      QString::~QString(&v8);
      QList<QString>::~QList(&v7);
    }
    else
    {
      QList<QString>::~QList(&v7);
    }
    v12 = 2;
    v13 = 0;
    v14 = 0;
    v15 = "default";
    QMessageLogger::critical((QMessageLogger *)&v8);
    QDebug::operator<<(&v8, "JSon file doesn't look like a refreshed status");
  }
  QDebug::~QDebug((QDebug *)&v8);
  *(_QWORD *)this = QArrayData::shared_null;
LABEL_4:
  QJsonObject::~QJsonObject((QJsonObject *)v11);
  QJsonDocument::~QJsonDocument((QJsonDocument *)&v6);
  return this;
}
