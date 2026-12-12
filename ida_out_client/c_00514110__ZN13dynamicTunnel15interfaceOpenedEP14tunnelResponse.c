// EA 0x514110 _ZN13dynamicTunnel15interfaceOpenedEP14tunnelResponse
__int64 __fastcall dynamicTunnel::interfaceOpened(dynamicTunnel *this, tunnelResponse *a2)
{
  tunnelResponse *v2; // r12
  void (__fastcall *v3)(tunnelResponse *, QMapNodeBase *); // rax
  __int64 v4; // r13
  int v5; // edx
  __int64 v6; // rax
  __int64 v7; // rax
  void **v8; // r8
  __int64 v9; // rax
  __int64 result; // rax
  _QWORD *v11; // rbx
  _QWORD *v12; // r14
  _QWORD *v13; // rbx
  __int64 v14; // rax
  __int64 v15; // rax
  __int64 v16; // rax
  __int64 v17; // rax
  __int64 v18; // [rsp+8h] [rbp-70h] BYREF
  _BYTE v19[8]; // [rsp+10h] [rbp-68h] BYREF
  __int64 v20; // [rsp+18h] [rbp-60h] BYREF
  __int64 v21; // [rsp+20h] [rbp-58h]
  __int64 v22; // [rsp+28h] [rbp-50h]
  __int64 v23; // [rsp+30h] [rbp-48h]
  char *v24; // [rsp+38h] [rbp-40h]

  v2 = a2;
  *((_BYTE *)this + 220) = 0;
  if ( *((_BYTE *)a2 + 9) == 1 )
  {
    v3 = *(void (__fastcall **)(tunnelResponse *, QMapNodeBase *))(*(_QWORD *)a2 + 8LL);
    if ( v3 != tunnelResponse::~tunnelResponse )
    {
      ((void (__fastcall *)(tunnelResponse *))v3)(a2);
      goto LABEL_7;
    }
    v4 = *((_QWORD *)a2 + 2);
    *(_QWORD *)a2 = off_DD7178;
    if ( *(_DWORD *)v4 )
    {
      if ( *(_DWORD *)v4 == -1 || _InterlockedSub((volatile signed __int32 *)v4, 1u) )
      {
LABEL_6:
        operator delete(v2);
LABEL_7:
        v21 = 2;
        v22 = 0;
        v23 = 0;
        v24 = "default";
        QMessageLogger::debug((QMessageLogger *)&v18);
        v6 = v18;
        if ( *(int *)(v18 + 40) > 1 )
          *(_DWORD *)(v18 + 72) |= 1u;
        *(_BYTE *)(v6 + 32) = 0;
        v20 = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v5);
        QString::arg(v19, &v20, this, 16, 16, 48);
        v7 = QDebug::operator<<(&v18, v19);
        QDebug::operator<<(v7, "TUN device opened");
        QString::~QString(v19);
        QString::~QString(&v20);
        QDebug::~QDebug((QDebug *)&v18);
        *((_DWORD *)this + 54) = 1;
        QMetaObject::activate(this, (QObject *)&tunnel::staticMetaObject, nullptr, 0, v8);
        if ( *((_BYTE *)this + 221) )
        {
          v21 = 2;
          v22 = 0;
          v23 = 0;
          v24 = "default";
          QMessageLogger::debug((QMessageLogger *)&v18);
          v16 = v18;
          if ( *(int *)(v18 + 40) > 1 )
            *(_DWORD *)(v18 + 72) |= 1u;
          *(_BYTE *)(v16 + 32) = 0;
          QString::QString((QString *)&v20, " DTx%1 ");
          QString::arg(v19, &v20, this, 16, 16, 48);
          v17 = QDebug::operator<<(&v18, v19);
          QDebug::operator<<(v17, "Previously deffered tunnel stop enforced");
          QString::~QString(v19);
          QString::~QString(&v20);
          QDebug::~QDebug((QDebug *)&v18);
          return (*(__int64 (__fastcall **)(dynamicTunnel *))(*(_QWORD *)this + 136LL))(this);
        }
        else
        {
          v9 = dynamicTunnel::constructConfigurationCmd(this);
          result = (*(__int64 (__fastcall **)(_QWORD, __int64, dynamicTunnel *, const char *))(**((_QWORD **)this + 26)
                                                                                             + 96LL))(
                     *((_QWORD *)this + 26),
                     v9,
                     this,
                     "interfaceConfigured");
          *((_BYTE *)this + 220) = 1;
        }
        return result;
      }
      v4 = *((_QWORD *)a2 + 2);
    }
    v11 = *(_QWORD **)(v4 + 16);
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
      a2 = *(tunnelResponse **)(v4 + 16);
      QMapDataBase::freeTree((QMapDataBase *)v4, a2, 8);
    }
    QMapDataBase::freeData((QMapDataBase *)v4, a2);
    goto LABEL_6;
  }
  v21 = 2;
  v24 = "default";
  v22 = 0;
  v23 = 0;
  QMessageLogger::critical((QMessageLogger *)&v18);
  v14 = v18;
  if ( *(int *)(v18 + 40) > 1 )
    *(_DWORD *)(v18 + 72) |= 1u;
  *(_BYTE *)(v14 + 32) = 0;
  QString::QString((QString *)&v20, " DTx%1 ");
  QString::arg(v19, &v20, this, 16, 16, 48);
  v15 = QDebug::operator<<(&v18, v19);
  QDebug::operator<<(v15, "TUN device wasn't open");
  QString::~QString(v19);
  QString::~QString(&v20);
  QDebug::~QDebug((QDebug *)&v18);
  (*(void (__fastcall **)(dynamicTunnel *))(*(_QWORD *)this + 136LL))(this);
  return (*(__int64 (__fastcall **)(tunnelResponse *))(*(_QWORD *)a2 + 8LL))(a2);
}
