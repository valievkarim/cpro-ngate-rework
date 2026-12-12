// EA 0x512520 _ZN13dynamicTunnel19interfaceConfiguredEP14tunnelResponse
_DWORD *__fastcall dynamicTunnel::interfaceConfigured(dynamicTunnel *this, tunnelResponse *ptr)
{
  void (__fastcall *v3)(tunnelResponse *, QMapNodeBase *); // rax
  int v4; // edx
  __int64 v5; // rax
  __int64 v6; // rax
  QWebSocket *v7; // rdi
  __int64 v8; // rax
  __int64 v9; // rax
  _DWORD *result; // rax
  _DWORD *v11; // rax
  volatile signed __int32 **v12; // r8
  volatile signed __int32 v13; // edx
  __int64 v14; // rdi
  signed __int32 v15; // et0
  __int64 v16; // r12
  void (__fastcall *v17)(__int64, __int64 *); // r13
  __int64 *v18; // rax
  _DWORD *v19; // rax
  int v20; // eax
  const char *v21; // rcx
  __int64 v22; // rax
  __int64 v23; // rax
  __int64 v24; // rax
  __int64 v25; // rax
  volatile signed __int32 **v26; // [rsp+8h] [rbp-80h]
  __int64 v27; // [rsp+18h] [rbp-70h] BYREF
  _BYTE v28[8]; // [rsp+20h] [rbp-68h] BYREF
  __int64 v29; // [rsp+28h] [rbp-60h] BYREF
  __int64 v30; // [rsp+30h] [rbp-58h] BYREF
  __int64 v31; // [rsp+38h] [rbp-50h]
  __int64 v32; // [rsp+40h] [rbp-48h]
  char *v33; // [rsp+48h] [rbp-40h]

  *((_BYTE *)this + 220) = 0;
  if ( *((_BYTE *)ptr + 9) == 1 )
  {
    v3 = *(void (__fastcall **)(tunnelResponse *, QMapNodeBase *))(*(_QWORD *)ptr + 8LL);
    if ( v3 == tunnelResponse::~tunnelResponse )
    {
      *(_QWORD *)ptr = off_DD7178;
      QMap<QString,QVariant>::~QMap((char *)ptr + 16, ptr);
      operator delete(ptr);
    }
    else
    {
      ((void (__fastcall *)(tunnelResponse *))v3)(ptr);
    }
    v30 = 2;
    v31 = 0;
    v32 = 0;
    v33 = "default";
    QMessageLogger::debug((QMessageLogger *)&v27);
    v5 = v27;
    if ( *(int *)(v27 + 40) > 1 )
      *(_DWORD *)(v27 + 72) |= 1u;
    *(_BYTE *)(v5 + 32) = 0;
    v29 = QString::fromAscii_helper((QString *)" DTx%1 ", (const char *)7, v4);
    QString::arg(v28, &v29, this, 16, 16, 48);
    v6 = QDebug::operator<<(&v27, v28);
    QDebug::operator<<(v6, "TUN device configured");
    QString::~QString(v28);
    QString::~QString(&v29);
    QDebug::~QDebug((QDebug *)&v27);
    v7 = *((QWebSocket **)this + 25);
    *((_DWORD *)this + 54) = 2;
    if ( (unsigned int)QWebSocket::state(v7) == 3 )
    {
      _InterlockedExchange((volatile __int32 *)this + 10, 3);
      v20 = QMetaObject::cast((QMetaObject *)&tunnel::staticMetaObject, this);
      QTimer::singleShot((QTimer *)0xBB8, v20, (const QObject *)"1startActions()", v21);
    }
    else
    {
      v30 = 2;
      v31 = 0;
      v32 = 0;
      v33 = "default";
      QMessageLogger::critical((QMessageLogger *)&v27);
      v8 = v27;
      if ( *(int *)(v27 + 40) > 1 )
        *(_DWORD *)(v27 + 72) |= 1u;
      *(_BYTE *)(v8 + 32) = 0;
      QString::QString((QString *)&v29, " DTx%1 ");
      QString::arg(v28, &v29, this, 16, 16, 48);
      v9 = QDebug::operator<<(&v27, v28);
      QDebug::operator<<(v9, "Tunnel device configured but websocket connection not in connected at this moment");
      QString::~QString(v28);
      QString::~QString(&v29);
      QDebug::~QDebug((QDebug *)&v27);
    }
    QMetaObject::activate(this, (QObject *)&tunnel::staticMetaObject, nullptr, 0, (void **)&tunnel::staticMetaObject);
    if ( *((_BYTE *)this + 221) )
    {
      v30 = 2;
      v31 = 0;
      v32 = 0;
      v33 = "default";
      QMessageLogger::debug((QMessageLogger *)&v27);
      v24 = v27;
      if ( *(int *)(v27 + 40) > 1 )
        *(_DWORD *)(v27 + 72) |= 1u;
      *(_BYTE *)(v24 + 32) = 0;
      QString::QString((QString *)&v29, " DTx%1 ");
      QString::arg(v28, &v29, this, 16, 16, 48);
      v25 = QDebug::operator<<(&v27, v28);
      QDebug::operator<<(v25, "Previously deffered tunnel stop enforced");
      QString::~QString(v28);
      QString::~QString(&v29);
      QDebug::~QDebug((QDebug *)&v27);
      return (_DWORD *)(*(__int64 (__fastcall **)(dynamicTunnel *))(*(_QWORD *)this + 136LL))(this);
    }
    else
    {
      for ( result = *((_DWORD **)this + 29); result[3] != result[2]; result = *((_DWORD **)this + 29) )
      {
        while ( 1 )
        {
          v16 = *((_QWORD *)this + 26);
          v17 = *(void (__fastcall **)(__int64, __int64 *))(*(_QWORD *)v16 + 104LL);
          if ( *result > 1u )
          {
            QList<QByteArray>::detach_helper((char *)this + 232, *(unsigned int *)(*((_QWORD *)this + 29) + 4LL));
            result = *((_DWORD **)this + 29);
          }
          v18 = (__int64 *)&result[2 * result[2] + 4];
          v30 = *v18;
          *v18 = (__int64)QArrayData::shared_null;
          v19 = *((_DWORD **)this + 29);
          if ( *v19 > 1u )
            QList<QByteArray>::detach_helper((char *)this + 232, (unsigned int)v19[1]);
          v11 = *((_DWORD **)this + 29);
          v12 = (volatile signed __int32 **)&v11[2 * v11[2] + 4];
          if ( *v11 > 1u )
          {
            QList<QByteArray>::detach_helper((char *)this + 232, (unsigned int)v11[1]);
            v12 = (volatile signed __int32 **)(*((_QWORD *)this + 29) + 8LL * *(int *)(*((_QWORD *)this + 29) + 8LL) + 16);
          }
          v13 = **v12;
          if ( !v13 || v13 != -1 && !_InterlockedSub(*v12, 1u) )
          {
            v26 = v12;
            QArrayData::deallocate(*v12, 1, 8);
            v12 = v26;
          }
          QListData::erase((dynamicTunnel *)((char *)this + 232), (void **)v12);
          v17(v16, &v30);
          v14 = v30;
          if ( !*(_DWORD *)v30 )
            break;
          if ( *(_DWORD *)v30 != -1 )
          {
            v15 = _InterlockedSub((volatile signed __int32 *)v30, 1u);
            v14 = v30;
            if ( !v15 )
              break;
          }
          result = *((_DWORD **)this + 29);
          if ( result[3] == result[2] )
            return result;
        }
        QArrayData::deallocate(v14, 1, 8);
      }
    }
  }
  else
  {
    v30 = 2;
    v33 = "default";
    v31 = 0;
    v32 = 0;
    QMessageLogger::critical((QMessageLogger *)&v27);
    v22 = v27;
    if ( *(int *)(v27 + 40) > 1 )
      *(_DWORD *)(v27 + 72) |= 1u;
    *(_BYTE *)(v22 + 32) = 0;
    QString::QString((QString *)&v29, " DTx%1 ");
    QString::arg(v28, &v29, this, 16, 16, 48);
    v23 = QDebug::operator<<(&v27, v28);
    QDebug::operator<<(v23, "Unable to configure tunnel device");
    QString::~QString(v28);
    QString::~QString(&v29);
    QDebug::~QDebug((QDebug *)&v27);
    (*(void (__fastcall **)(dynamicTunnel *))(*(_QWORD *)this + 136LL))(this);
    return (_DWORD *)(*(__int64 (__fastcall **)(tunnelResponse *))(*(_QWORD *)ptr + 8LL))(ptr);
  }
  return result;
}
