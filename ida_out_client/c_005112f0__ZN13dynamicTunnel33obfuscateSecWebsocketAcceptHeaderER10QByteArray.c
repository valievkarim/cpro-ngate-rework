// EA 0x5112f0 _ZN13dynamicTunnel33obfuscateSecWebsocketAcceptHeaderER10QByteArray
void __fastcall dynamicTunnel::obfuscateSecWebsocketAcceptHeader(dynamicTunnel *this, QByteArray *a2, int a3)
{
  unsigned int v4; // edx
  _BYTE *v5; // rax
  unsigned __int64 v6; // rsi
  int v7; // r15d
  int v8; // esi
  int v9; // edx
  int v10; // eax
  __int64 v11; // [rsp+0h] [rbp-58h] BYREF
  _BYTE v12[8]; // [rsp+8h] [rbp-50h] BYREF
  __int64 v13; // [rsp+10h] [rbp-48h] BYREF
  _QWORD v14[8]; // [rsp+18h] [rbp-40h] BYREF

  v14[0] = QString::fromAscii_helper((QString *)"\\s*(\\S*)", (const char *)8, a3);
  QRegularExpression::QRegularExpression(v12, v14, 0);
  QString::~QString(v14);
  v4 = *(_DWORD *)(*(_QWORD *)a2 + 4LL);
  if ( v4 )
  {
    v5 = (_BYTE *)(*(_QWORD *)(*(_QWORD *)a2 + 16LL) + *(_QWORD *)a2);
    v6 = 0;
    while ( *v5 )
    {
      v6 = (unsigned int)(v6 + 1);
      ++v5;
      if ( v4 == (_DWORD)v6 )
      {
        v6 = v4;
        break;
      }
    }
  }
  else
  {
    v6 = 0;
  }
  v14[0] = QString::fromAscii_helper(
             (QString *)(*(_QWORD *)(*(_QWORD *)a2 + 16LL) + *(_QWORD *)a2),
             (const char *)v6,
             v4);
  QRegularExpression::match(&v11, v12, v14, 0, 0, 0);
  QString::~QString(v14);
  if ( (unsigned __int8)QRegularExpressionMatch::hasMatch((QRegularExpressionMatch *)&v11) )
  {
    v7 = QRegularExpressionMatch::capturedLength((QRegularExpressionMatch *)&v11, 1);
    QByteArray::QByteArray((QByteArray *)v14, v7, 42);
    QByteArray::QByteArray((QByteArray *)&v13, " hidden key ", -1);
    v8 = *(_DWORD *)(v14[0] + 4LL);
    v9 = *(_DWORD *)(v13 + 4);
    if ( v8 > v9 )
      QByteArray::replace((QByteArray *)v14, (v8 - v9) >> 1, v9, (const QByteArray *)&v13);
    v10 = QRegularExpressionMatch::capturedStart((QRegularExpressionMatch *)&v11, 1);
    QByteArray::replace(a2, v10, v7, (const QByteArray *)v14);
    QByteArray::~QByteArray(&v13);
    QByteArray::~QByteArray(v14);
  }
  QRegularExpressionMatch::~QRegularExpressionMatch((QRegularExpressionMatch *)&v11);
  QRegularExpression::~QRegularExpression(v12);
}
