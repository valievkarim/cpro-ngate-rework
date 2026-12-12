// EA 0x501740 vpnSession::obfuscateSessionIdHeader(QByteArray &)
void __fastcall vpnSession::obfuscateSessionIdHeader(vpnSession *this, QByteArray *a2, int a3)
{
  unsigned int v4; // edx
  _BYTE *v5; // rax
  unsigned __int64 v6; // rsi
  volatile signed __int32 *v7; // rdx
  volatile signed __int32 *v8; // rdi
  int v9; // eax
  signed __int32 v10; // et0
  int v11; // esi
  int v12; // edx
  int v13; // eax
  int v14; // [rsp+1Ch] [rbp-8Ch]
  int v15; // [rsp+28h] [rbp-80h] BYREF
  _BYTE v16[8]; // [rsp+30h] [rbp-78h] BYREF
  volatile signed __int32 *v17; // [rsp+38h] [rbp-70h] BYREF
  __int64 v18; // [rsp+40h] [rbp-68h] BYREF
  QtPrivate::RefCount *v19; // [rsp+48h] [rbp-60h] BYREF
  _BYTE v20[8]; // [rsp+50h] [rbp-58h] BYREF
  _BYTE v21[8]; // [rsp+58h] [rbp-50h] BYREF
  _BYTE v22[8]; // [rsp+60h] [rbp-48h] BYREF
  _QWORD v23[8]; // [rsp+68h] [rbp-40h] BYREF

  v23[0] = QString::fromAscii_helper((QString *)"nginxauth=([^;]*)", (const char *)0x11, a3);
  QRegularExpression::QRegularExpression(v16, v23, 0);
  QString::~QString(v23);
  v4 = *(_DWORD *)(*(_QWORD *)this + 4LL);
  if ( v4 )
  {
    v5 = (_BYTE *)(*(_QWORD *)(*(_QWORD *)this + 16LL) + *(_QWORD *)this);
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
  v23[0] = QString::fromAscii_helper(
             (QString *)(*(_QWORD *)(*(_QWORD *)this + 16LL) + *(_QWORD *)this),
             (const char *)v6,
             v4);
  QRegularExpression::match(&v15, v16, v23, 0, 0, 0);
  QString::~QString(v23);
  if ( (unsigned __int8)QRegularExpressionMatch::hasMatch((QRegularExpressionMatch *)&v15) )
  {
    v14 = QRegularExpressionMatch::capturedLength((QRegularExpressionMatch *)&v15, 1);
    QByteArray::QByteArray((QByteArray *)&v18, v14, 42);
    QRegularExpressionMatch::captured((QRegularExpressionMatch *)v22, (int)&v15);
    QString::toLatin1_helper_inplace((QString *)v21, (QString *)v22);
    vpnSession::computeSessionId((QByteArray *)v20, (const QByteArray *)v21);
    QByteArray::QByteArray((QByteArray *)v23, " hidden cookie from session with id: ", -1);
    v19 = *(QtPrivate::RefCount **)QByteArray::append((QByteArray *)v23, (const QByteArray *)v20);
    QtPrivate::RefCount::ref(v19);
    QByteArray::~QByteArray(v23);
    v23[0] = v19;
    if ( (unsigned int)(*(_DWORD *)v19 + 1) > 1 )
      _InterlockedAdd((volatile signed __int32 *)v19, 1u);
    v7 = *(volatile signed __int32 **)QByteArray::append((QByteArray *)v23, " ");
    v17 = v7;
    if ( (unsigned int)(*v7 + 1) > 1 )
    {
      _InterlockedAdd(v7, 1u);
      v8 = (volatile signed __int32 *)v23[0];
      v9 = *(_DWORD *)v23[0];
      if ( *(_DWORD *)v23[0] )
        goto LABEL_10;
    }
    else
    {
      v8 = (volatile signed __int32 *)v23[0];
      v9 = *(_DWORD *)v23[0];
      if ( *(_DWORD *)v23[0] )
      {
LABEL_10:
        if ( v9 == -1 )
          goto LABEL_13;
        v10 = _InterlockedSub(v8, 1u);
        v8 = (volatile signed __int32 *)v23[0];
        if ( v10 )
          goto LABEL_13;
      }
    }
    QArrayData::deallocate(v8, 1, 8);
LABEL_13:
    QByteArray::~QByteArray(&v19);
    QByteArray::~QByteArray(v20);
    QByteArray::~QByteArray(v21);
    QString::~QString(v22);
    v11 = *(_DWORD *)(v18 + 4);
    v12 = *((_DWORD *)v17 + 1);
    if ( v11 > v12 )
      QByteArray::replace((QByteArray *)&v18, (v11 - v12) >> 1, v12, (const QByteArray *)&v17);
    v13 = QRegularExpressionMatch::capturedStart((QRegularExpressionMatch *)&v15, 1);
    QByteArray::replace(this, v13, v14, (const QByteArray *)&v18);
    QByteArray::~QByteArray(&v17);
    QByteArray::~QByteArray(&v18);
  }
  QRegularExpressionMatch::~QRegularExpressionMatch((QRegularExpressionMatch *)&v15);
  QRegularExpression::~QRegularExpression(v16);
}
