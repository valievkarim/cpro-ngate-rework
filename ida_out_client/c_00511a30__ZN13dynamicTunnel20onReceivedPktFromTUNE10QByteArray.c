// EA 0x511a30 _ZN13dynamicTunnel20onReceivedPktFromTUNE10QByteArray
void __fastcall dynamicTunnel::onReceivedPktFromTUN(Logger *a1, const QByteArray *a2)
{
  QWebSocket *v3; // rdi
  int v4; // edx
  __int64 v5; // rax
  QWebSocket *v6; // rdi
  __int64 v7; // [rsp+8h] [rbp-80h]
  __int64 v8; // [rsp+10h] [rbp-78h] BYREF
  __int64 v9; // [rsp+18h] [rbp-70h] BYREF
  __int64 v10; // [rsp+20h] [rbp-68h] BYREF
  _BYTE v11[8]; // [rsp+28h] [rbp-60h] BYREF
  __int64 v12; // [rsp+30h] [rbp-58h]
  __int64 v13; // [rsp+38h] [rbp-50h]
  __int64 v14; // [rsp+40h] [rbp-48h]
  char *v15; // [rsp+48h] [rbp-40h]

  if ( *(_BYTE *)(Logger::globalInstance(a1) + 48) )
  {
    v12 = 2;
    v15 = "default";
    v13 = 0;
    v14 = 0;
    QMessageLogger::debug((QMessageLogger *)&v8);
    v5 = v8;
    if ( *(int *)(v8 + 40) > 1 )
      *(_DWORD *)(v8 + 72) |= 1u;
    *(_BYTE *)(v5 + 32) = 0;
    v10 = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v4);
    QString::arg(&v9, &v10, a1, 16, 16, 48);
    QDebug::putString((QDebug *)&v8, (const QChar *)(*(_QWORD *)(v9 + 16) + v9), *(unsigned int *)(v9 + 4));
    if ( *(_BYTE *)(v8 + 32) )
      QTextStream::operator<<(v8, 32);
    v7 = QDebug::operator<<(&v8, "Received packet from TUN device:\n");
    hexDump((QByteArray *)v11);
    QDebug::operator<<(v7, v11);
    QString::~QString(v11);
    QString::~QString(&v9);
    QString::~QString(&v10);
    QDebug::~QDebug((QDebug *)&v8);
  }
  v3 = *((QWebSocket **)a1 + 25);
  if ( v3 )
  {
    if ( (unsigned int)QWebSocket::state(v3) == 3 )
    {
      v6 = *((QWebSocket **)a1 + 25);
      *((_QWORD *)a1 + 7) += *(int *)(*(_QWORD *)a2 + 4LL);
      QWebSocket::sendBinaryMessage(v6, a2);
    }
    else
    {
      QList<QByteArray>::append((char *)a1 + 224);
    }
  }
}
