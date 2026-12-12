// EA 0x519af0 tunnelConfig::getTunnelStartCommand(void)
tunnelConfig *__fastcall tunnelConfig::getTunnelStartCommand(tunnelConfig *this, __int64 a2, int a3)
{
  __int64 v3; // rdx
  int v4; // edx
  __int64 v6; // rdx
  char isEmpty; // bl
  __int64 v8; // rdx
  __int64 v9; // rdx
  __int64 v10; // rdx
  _DWORD *v11; // rax
  char v12; // [rsp+8h] [rbp-A0h]
  _DWORD *v13; // [rsp+10h] [rbp-98h] BYREF
  _DWORD *v14; // [rsp+18h] [rbp-90h] BYREF
  _BYTE v15[8]; // [rsp+20h] [rbp-88h] BYREF
  _BYTE v16[8]; // [rsp+28h] [rbp-80h] BYREF
  _BYTE v17[16]; // [rsp+30h] [rbp-78h] BYREF
  _QWORD v18[2]; // [rsp+40h] [rbp-68h] BYREF
  _QWORD v19[2]; // [rsp+50h] [rbp-58h] BYREF
  __int64 v20; // [rsp+60h] [rbp-48h]
  __int64 v21; // [rsp+68h] [rbp-40h]

  v19[0] = QString::fromAscii_helper((QString *)"OnTunnelUp", (const char *)0xA, a3);
  v20 = QJsonObject::operator[](a2, v19);
  v21 = v3;
  QJsonValueRef::toObject((QJsonValueRef *)v17);
  QString::~QString(v19);
  if ( (unsigned __int8)QJsonObject::isEmpty((QJsonObject *)v17) )
  {
    *(_QWORD *)this = QArrayData::shared_null;
  }
  else
  {
    v18[0] = QString::fromAscii_helper((QString *)"StartCommand", (const char *)0xC, v4);
    v20 = QJsonObject::operator[](v17, v18);
    v21 = v6;
    QJsonValueRef::toObject((QJsonValueRef *)v19);
    isEmpty = QJsonObject::isEmpty((QJsonObject *)v19);
    QJsonObject::~QJsonObject((QJsonObject *)v19);
    QString::~QString(v18);
    if ( isEmpty )
    {
      *(_QWORD *)this = QArrayData::shared_null;
    }
    else
    {
      v13 = QArrayData::shared_null;
      QString::QString((QString *)v16, "StartCommand");
      v20 = QJsonObject::operator[](v17, v16);
      v21 = v8;
      QJsonValueRef::toObject((QJsonValueRef *)v19);
      QString::QString((QString *)v18, "Linux");
      v12 = QJsonObject::contains((QJsonObject *)v19, (const QString *)v18);
      QString::~QString(v18);
      QJsonObject::~QJsonObject((QJsonObject *)v19);
      QString::~QString(v16);
      if ( v12 )
      {
        QString::QString((QString *)v15, "Linux");
        QString::QString((QString *)v16, "StartCommand");
        v20 = QJsonObject::operator[](v17, v16);
        v21 = v9;
        QJsonValueRef::toObject((QJsonValueRef *)v19);
        v18[0] = QJsonObject::operator[](v19, v15);
        v18[1] = v10;
        QJsonValueRef::toString((QJsonValueRef *)&v14);
        v11 = v13;
        v13 = v14;
        v14 = v11;
        QString::~QString(&v14);
        QJsonObject::~QJsonObject((QJsonObject *)v19);
        QString::~QString(v16);
        QString::~QString(v15);
      }
      *(_QWORD *)this = v13;
      v13 = QArrayData::shared_null;
      QString::~QString(&v13);
    }
  }
  QJsonObject::~QJsonObject((QJsonObject *)v17);
  return this;
}
