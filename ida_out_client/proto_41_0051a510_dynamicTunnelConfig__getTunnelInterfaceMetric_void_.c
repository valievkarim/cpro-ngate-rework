// EA 0x51a510 dynamicTunnelConfig::getTunnelInterfaceMetric(void)
__int64 __fastcall dynamicTunnelConfig::getTunnelInterfaceMetric(dynamicTunnelConfig *this, __int64 a2, int a3)
{
  char v3; // bl
  unsigned int v4; // r14d
  int v5; // edx
  __int64 v7; // rdx
  int v8; // edx
  __int64 v9; // rdx
  char isEmpty; // bl
  int v11; // edx
  __int64 v12; // rdx
  int v13; // edx
  char v14; // bl
  __int64 v15; // rdx
  _BYTE v16[8]; // [rsp+8h] [rbp-90h] BYREF
  _QWORD v17[2]; // [rsp+10h] [rbp-88h] BYREF
  _BYTE v18[16]; // [rsp+20h] [rbp-78h] BYREF
  _QWORD v19[2]; // [rsp+30h] [rbp-68h] BYREF
  __int64 v20; // [rsp+40h] [rbp-58h] BYREF
  __int64 v21; // [rsp+48h] [rbp-50h]

  v20 = QString::fromAscii_helper((QString *)"Metric", (const char *)6, a3);
  v3 = QJsonObject::contains(this, (const QString *)&v20);
  v4 = 0;
  QString::~QString(&v20);
  if ( v3 )
  {
    v19[0] = QString::fromAscii_helper((QString *)"Metric", (const char *)6, v5);
    v20 = QJsonObject::operator[](this, v19);
    v21 = v7;
    QJsonValueRef::toObject((QJsonValueRef *)v18);
    QString::~QString(v19);
    v17[0] = QString::fromAscii_helper((QString *)"Interface", (const char *)9, v8);
    v20 = QJsonObject::operator[](v18, v17);
    v21 = v9;
    QJsonValueRef::toObject((QJsonValueRef *)v19);
    isEmpty = QJsonObject::isEmpty((QJsonObject *)v19);
    QJsonObject::~QJsonObject((QJsonObject *)v19);
    QString::~QString(v17);
    if ( !isEmpty )
    {
      v19[0] = QString::fromAscii_helper((QString *)"Interface", (const char *)9, v11);
      v20 = QJsonObject::operator[](v18, v19);
      v21 = v12;
      QJsonValueRef::toObject((QJsonValueRef *)v17);
      QString::~QString(v19);
      v20 = QString::fromAscii_helper((QString *)"Linux", (const char *)5, v13);
      v14 = QJsonObject::contains((QJsonObject *)v17, (const QString *)&v20);
      QString::~QString(&v20);
      if ( !v14 )
      {
        v4 = 0;
        QJsonObject::~QJsonObject((QJsonObject *)v17);
        QJsonObject::~QJsonObject((QJsonObject *)v18);
        return v4;
      }
      QString::QString((QString *)v16, "Linux");
      v19[0] = QJsonObject::operator[](v17, v16);
      v19[1] = v15;
      QJsonValueRef::toValue((QJsonValueRef *)&v20);
      v4 = QJsonValue::toInt((QJsonValue *)&v20, 0);
      QJsonValue::~QJsonValue((QJsonValue *)&v20);
      QString::~QString(v16);
      QJsonObject::~QJsonObject((QJsonObject *)v17);
    }
    QJsonObject::~QJsonObject((QJsonObject *)v18);
  }
  return v4;
}
