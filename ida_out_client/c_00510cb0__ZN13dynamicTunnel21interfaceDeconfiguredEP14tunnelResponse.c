// EA 0x510cb0 _ZN13dynamicTunnel21interfaceDeconfiguredEP14tunnelResponse
__int64 __fastcall dynamicTunnel::interfaceDeconfigured(dynamicTunnel *this, tunnelResponse *a2)
{
  bool v4; // zf
  int v5; // edx
  __int64 v6; // rax
  __int64 v7; // rax
  char *v8; // rsi
  void (__fastcall *v9)(tunnelResponse *, QMapNodeBase *); // rax
  QMapDataBase *v10; // r12
  void **v11; // r8
  __int64 v12; // rax
  __int64 v13; // rdi
  __int64 result; // rax
  _QWORD *v15; // r13
  _QWORD *v16; // r14
  _QWORD *v17; // r13
  int v18; // edx
  __int64 v19; // rax
  __int64 v20; // rax
  __int64 v21; // [rsp+8h] [rbp-60h] BYREF
  _BYTE v22[8]; // [rsp+10h] [rbp-58h] BYREF
  _QWORD v23[10]; // [rsp+18h] [rbp-50h] BYREF

  *((_BYTE *)this + 220) = 0;
  v4 = *((_BYTE *)a2 + 9) == 1;
  v23[4] = "default";
  v23[1] = 2;
  v23[2] = 0;
  v23[3] = 0;
  if ( v4 )
  {
    QMessageLogger::debug((QMessageLogger *)&v21);
    v19 = v21;
    if ( *(int *)(v21 + 40) > 1 )
      *(_DWORD *)(v21 + 72) |= 1u;
    *(_BYTE *)(v19 + 32) = 0;
    v23[0] = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v18);
    QString::arg(v22, v23, this, 16, 16, 48);
    v20 = QDebug::operator<<(&v21, v22);
    v8 = "TUN device deconfigured";
    QDebug::operator<<(v20, "TUN device deconfigured");
  }
  else
  {
    QMessageLogger::critical((QMessageLogger *)&v21);
    v6 = v21;
    if ( *(int *)(v21 + 40) > 1 )
      *(_DWORD *)(v21 + 72) |= 1u;
    *(_BYTE *)(v6 + 32) = 0;
    v23[0] = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v5);
    QString::arg(v22, v23, this, 16, 16, 48);
    v7 = QDebug::operator<<(&v21, v22);
    v8 = "Unable to deconfigure tunnel device";
    QDebug::operator<<(v7, "Unable to deconfigure tunnel device");
  }
  QString::~QString(v22);
  QString::~QString(v23);
  QDebug::~QDebug((QDebug *)&v21);
  v9 = *(void (__fastcall **)(tunnelResponse *, QMapNodeBase *))(*(_QWORD *)a2 + 8LL);
  if ( v9 != tunnelResponse::~tunnelResponse )
  {
    ((void (__fastcall *)(tunnelResponse *))v9)(a2);
    goto LABEL_10;
  }
  v10 = *((QMapDataBase **)a2 + 2);
  *(_QWORD *)a2 = off_DD7178;
  if ( !*(_DWORD *)v10 )
    goto LABEL_12;
  if ( *(_DWORD *)v10 != -1 && !_InterlockedSub((volatile signed __int32 *)v10, 1u) )
  {
    v10 = *((QMapDataBase **)a2 + 2);
LABEL_12:
    v15 = *((_QWORD **)v10 + 2);
    if ( v15 )
    {
      QString::~QString(v15 + 3);
      QVariant::~QVariant((QVariant *)(v15 + 4));
      v16 = (_QWORD *)v15[1];
      if ( v16 )
      {
        QString::~QString(v16 + 3);
        QVariant::~QVariant((QVariant *)(v16 + 4));
        if ( v16[1] )
          QMapNode<QString,QVariant>::destroySubTree();
        if ( v16[2] )
          QMapNode<QString,QVariant>::destroySubTree();
      }
      v17 = (_QWORD *)v15[2];
      if ( v17 )
      {
        QString::~QString(v17 + 3);
        QVariant::~QVariant((QVariant *)(v17 + 4));
        if ( v17[1] )
          QMapNode<QString,QVariant>::destroySubTree();
        if ( v17[2] )
          QMapNode<QString,QVariant>::destroySubTree();
      }
      v8 = *((char **)v10 + 2);
      QMapDataBase::freeTree(v10, (QMapNodeBase *)v8, 8);
    }
    QMapDataBase::freeData(v10, (QMapDataBase *)v8);
  }
  operator delete(a2);
LABEL_10:
  *((_DWORD *)this + 54) = 1;
  QMetaObject::activate(this, (QObject *)&tunnel::staticMetaObject, nullptr, 0, v11);
  v12 = operator new(0x18u);
  v13 = *((_QWORD *)this + 26);
  *(_QWORD *)(v12 + 16) = QMapDataBase::shared_null;
  *(_QWORD *)v12 = off_DD7150;
  *(_WORD *)(v12 + 8) = 512;
  result = (*(__int64 (__fastcall **)(__int64, __int64, dynamicTunnel *, const char *))(*(_QWORD *)v13 + 96LL))(
             v13,
             v12,
             this,
             "interfaceClosed");
  *((_BYTE *)this + 220) = 1;
  return result;
}
