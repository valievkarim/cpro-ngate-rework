// EA 0x50cf10 _ZN10vpnSession16computeSessionIdE10QByteArray
QByteArray *__fastcall vpnSession::computeSessionId(QByteArray *a1, const QByteArray *a2)
{
  unsigned int (__fastcall *capi10x_lto_priv_0)(__int64, __int64, _QWORD, _QWORD, __int64 *); // rax
  __int64 v3; // rbp
  __int64 v4; // rax
  bool v5; // cc
  unsigned int v6; // eax
  _DWORD *v7; // rax
  __int64 v9; // rax
  unsigned int v10; // eax
  __int64 v11; // rax
  unsigned int LastError; // eax
  unsigned int (__fastcall *v13)(__int64, __int64, char *, int *, _QWORD); // rax
  __int64 v14; // rbp
  char *v15; // rdx
  __int64 v16; // rax
  unsigned int v17; // eax
  char *v18; // [rsp+8h] [rbp-A0h]
  int v19; // [rsp+1Ch] [rbp-8Ch] BYREF
  _DWORD *v20; // [rsp+20h] [rbp-88h] BYREF
  __int64 v21; // [rsp+28h] [rbp-80h] BYREF
  __int64 v22; // [rsp+30h] [rbp-78h] BYREF
  __int64 v23; // [rsp+38h] [rbp-70h] BYREF
  _BYTE v24[8]; // [rsp+40h] [rbp-68h] BYREF
  _BYTE v25[8]; // [rsp+48h] [rbp-60h] BYREF
  __int64 v26; // [rsp+50h] [rbp-58h] BYREF
  __int64 v27; // [rsp+58h] [rbp-50h]
  __int64 v28; // [rsp+60h] [rbp-48h]
  char *v29; // [rsp+68h] [rbp-40h]

  v20 = QArrayData::shared_null;
  QByteArray::resize((QByteArray *)&v20, 32);
  certificateStoragesThread::globalInstance((certificateStoragesThread *)&v20);
  if ( !(unsigned __int8)certificateStoragesThread::isCryptoPROProviderAvailable((certificateStoragesThread *)&v20) )
  {
    QCryptographicHash::QCryptographicHash(v25, 4);
    QCryptographicHash::addData((QCryptographicHash *)v25, a2);
    QCryptographicHash::result((QCryptographicHash *)&v26);
    v7 = v20;
    v20 = (_DWORD *)v26;
    v26 = (__int64)v7;
    QByteArray::~QByteArray(&v26);
    QCryptographicHash::~QCryptographicHash((QCryptographicHash *)v25);
LABEL_10:
    QByteArray::toBase64(a1);
    goto LABEL_11;
  }
  v22 = 0;
  v21 = 0;
  if ( (unsigned int)CryptAcquireContextA(&v22, 0, 0, 80, 4026531840LL) )
  {
    capi10x_lto_priv_0 = (unsigned int (__fastcall *)(__int64, __int64, _QWORD, _QWORD, __int64 *))CryptCreateHash::capix;
    v3 = v22;
    if ( !CryptCreateHash::capix
      && (capi10x_lto_priv_0 = (unsigned int (__fastcall *)(__int64, __int64, _QWORD, _QWORD, __int64 *))get_capi10x_lto_priv_0("CryptCreateHash"),
          (CryptCreateHash::capix = (__int64)capi10x_lto_priv_0) == 0)
      || !capi10x_lto_priv_0(v3, 32801, 0, 0, &v21) )
    {
      v26 = 2;
      v27 = 0;
      v28 = 0;
      v29 = "default";
      QMessageLogger::critical((QMessageLogger *)&v23);
      v11 = v23;
      v5 = *(_DWORD *)(v23 + 40) <= 1;
      *(_BYTE *)(v23 + 32) = 0;
      if ( !v5 )
        *(_DWORD *)(v11 + 72) |= 1u;
      QString::QString((QString *)v25, "Can't compute session id. CryptCreateHash failed: 0x%1");
      LastError = GetLastError();
      QString::arg(v24, v25, LastError, 0, 16, 32);
      QDebug::operator<<(&v23, v24);
      QString::~QString(v24);
      QString::~QString(v25);
      QDebug::~QDebug((QDebug *)&v23);
      CryptReleaseContext(v22, 0);
LABEL_19:
      *(_QWORD *)a1 = QArrayData::shared_null;
      goto LABEL_11;
    }
    if ( !(unsigned int)CryptHashData(
                          v21,
                          *(_QWORD *)(*(_QWORD *)a2 + 16LL) + *(_QWORD *)a2,
                          *(unsigned int *)(*(_QWORD *)a2 + 4LL),
                          0) )
    {
      v26 = 2;
      v27 = 0;
      v28 = 0;
      v29 = "default";
      QMessageLogger::critical((QMessageLogger *)&v23);
      v4 = v23;
      v5 = *(_DWORD *)(v23 + 40) <= 1;
      *(_BYTE *)(v23 + 32) = 0;
      if ( !v5 )
        *(_DWORD *)(v4 + 72) |= 1u;
      QString::QString((QString *)v25, "Can't compute session id. CryptHashData failed: 0x%1");
      v6 = GetLastError();
      QString::arg(v24, v25, v6, 0, 16, 32);
      QDebug::operator<<(&v23, v24);
      QString::~QString(v24);
      QString::~QString(v25);
      QDebug::~QDebug((QDebug *)&v23);
      CryptReleaseContext(v22, 0);
      CryptDestroyHash(v21);
      goto LABEL_19;
    }
    v19 = v20[1];
    QByteArray::detach((QByteArray *)&v20);
    v13 = (unsigned int (__fastcall *)(__int64, __int64, char *, int *, _QWORD))CryptGetHashParam::capix;
    v14 = v21;
    v15 = (char *)v20 + *((_QWORD *)v20 + 2);
    if ( !CryptGetHashParam::capix
      && (v18 = (char *)v20 + *((_QWORD *)v20 + 2),
          v13 = (unsigned int (__fastcall *)(__int64, __int64, char *, int *, _QWORD))get_capi10x_lto_priv_0("CryptGetHashParam"),
          v15 = v18,
          (CryptGetHashParam::capix = (__int64)v13) == 0)
      || !v13(v14, 2, v15, &v19, 0) )
    {
      v26 = 2;
      v27 = 0;
      v28 = 0;
      v29 = "default";
      QMessageLogger::critical((QMessageLogger *)&v23);
      v16 = v23;
      v5 = *(_DWORD *)(v23 + 40) <= 1;
      *(_BYTE *)(v23 + 32) = 0;
      if ( !v5 )
        *(_DWORD *)(v16 + 72) |= 1u;
      QString::QString((QString *)v25, "Can't compute session id. CryptGetHashParam failed: 0x%1");
      v17 = GetLastError();
      QString::arg(v24, v25, v17, 0, 16, 32);
      QDebug::operator<<(&v23, v24);
      QString::~QString(v24);
      QString::~QString(v25);
      QDebug::~QDebug((QDebug *)&v23);
      CryptDestroyHash(v21);
      CryptReleaseContext(v22, 0);
      goto LABEL_19;
    }
    CryptDestroyHash(v21);
    CryptReleaseContext(v22, 0);
    goto LABEL_10;
  }
  v26 = 2;
  v27 = 0;
  v28 = 0;
  v29 = "default";
  QMessageLogger::critical((QMessageLogger *)&v23);
  v9 = v23;
  v5 = *(_DWORD *)(v23 + 40) <= 1;
  *(_BYTE *)(v23 + 32) = 0;
  if ( !v5 )
    *(_DWORD *)(v9 + 72) |= 1u;
  QString::QString((QString *)v25, "Can't compute session id. CryptAcquireContext failed: 0x%1");
  v10 = GetLastError();
  QString::arg(v24, v25, v10, 0, 16, 32);
  QDebug::operator<<(&v23, v24);
  QString::~QString(v24);
  QString::~QString(v25);
  QDebug::~QDebug((QDebug *)&v23);
  *(_QWORD *)a1 = QArrayData::shared_null;
LABEL_11:
  QByteArray::~QByteArray(&v20);
  return a1;
}
