// EA 0x510fd0 _ZN13dynamicTunnel15interfaceClosedEP14tunnelResponse
__int64 __fastcall dynamicTunnel::interfaceClosed(dynamicTunnel *this, tunnelResponse *a2)
{
  bool v3; // zf
  int v4; // edx
  __int64 v5; // rax
  char *v6; // rsi
  void (__fastcall *v7)(tunnelResponse *, QMapNodeBase *); // rax
  __int64 v8; // r13
  __int64 result; // rax
  void **v10; // r8
  _QWORD *v11; // r14
  _QWORD *v12; // r15
  _QWORD *v13; // r14
  int v14; // edx
  __int64 v15; // rax
  __int64 v16; // rax
  __int64 v17; // [rsp+8h] [rbp-60h] BYREF
  __int64 v18; // [rsp+10h] [rbp-58h] BYREF
  _QWORD v19[10]; // [rsp+18h] [rbp-50h] BYREF

  *((_BYTE *)this + 220) = 0;
  v3 = *((_BYTE *)a2 + 9) == 1;
  v19[4] = "default";
  v19[1] = 2;
  v19[2] = 0;
  v19[3] = 0;
  if ( v3 )
  {
    QMessageLogger::debug((QMessageLogger *)&v17);
    v15 = v17;
    if ( *(int *)(v17 + 40) > 1 )
      *(_DWORD *)(v17 + 72) |= 1u;
    *(_BYTE *)(v15 + 32) = 0;
    v19[0] = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v14);
    QString::arg(&v18, v19, this, 16, 16, 48);
    v16 = QDebug::operator<<(&v17, &v18);
    v6 = "TUN device closed";
    QDebug::operator<<(v16, "TUN device closed");
  }
  else
  {
    QMessageLogger::critical((QMessageLogger *)&v17);
    v5 = v17;
    if ( *(int *)(v17 + 40) > 1 )
      *(_DWORD *)(v17 + 72) |= 1u;
    *(_BYTE *)(v5 + 32) = 0;
    v19[0] = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v4);
    QString::arg(&v18, v19, this, 16, 16, 48);
    QDebug::putString((QDebug *)&v17, (const QChar *)(*(_QWORD *)(v18 + 16) + v18), *(unsigned int *)(v18 + 4));
    if ( *(_BYTE *)(v17 + 32) )
      QTextStream::operator<<(v17, 32);
    v6 = "TUN device failed to close";
    QDebug::operator<<(&v17, "TUN device failed to close");
  }
  QString::~QString(&v18);
  QString::~QString(v19);
  QDebug::~QDebug((QDebug *)&v17);
  v7 = *(void (__fastcall **)(tunnelResponse *, QMapNodeBase *))(*(_QWORD *)a2 + 8LL);
  if ( v7 == tunnelResponse::~tunnelResponse )
  {
    v8 = *((_QWORD *)a2 + 2);
    *(_QWORD *)a2 = off_DD7178;
    if ( *(_DWORD *)v8 )
    {
      if ( *(_DWORD *)v8 == -1 || _InterlockedSub((volatile signed __int32 *)v8, 1u) )
      {
LABEL_11:
        operator delete(a2);
        goto LABEL_12;
      }
      v8 = *((_QWORD *)a2 + 2);
    }
    v11 = *(_QWORD **)(v8 + 16);
    if ( v11 )
    {
      QString::~QString(v11 + 3);
      QVariant::~QVariant((QVariant *)(v11 + 4));
      v12 = (_QWORD *)v11[1];
      if ( v12 )
      {
        QString::~QString(v12 + 3);
        QVariant::~QVariant((QVariant *)(v12 + 4));
        if ( v12[1] )
          QMapNode<QString,QVariant>::destroySubTree();
        if ( v12[2] )
          QMapNode<QString,QVariant>::destroySubTree();
      }
      v13 = (_QWORD *)v11[2];
      if ( v13 )
      {
        QString::~QString(v13 + 3);
        QVariant::~QVariant((QVariant *)(v13 + 4));
        if ( v13[1] )
          QMapNode<QString,QVariant>::destroySubTree();
        if ( v13[2] )
          QMapNode<QString,QVariant>::destroySubTree();
      }
      v6 = *(char **)(v8 + 16);
      QMapDataBase::freeTree((QMapDataBase *)v8, (QMapNodeBase *)v6, 8);
    }
    QMapDataBase::freeData((QMapDataBase *)v8, (QMapDataBase *)v6);
    goto LABEL_11;
  }
  ((void (__fastcall *)(tunnelResponse *))v7)(a2);
LABEL_12:
  *((_DWORD *)this + 54) = 0;
  result = QWebSocket::state(*((QWebSocket **)this + 25));
  if ( !(_DWORD)result )
  {
    _InterlockedExchange((volatile __int32 *)this + 10, 0);
    return QMetaObject::activate(this, (QObject *)&tunnel::staticMetaObject, nullptr, 0, v10);
  }
  return result;
}
