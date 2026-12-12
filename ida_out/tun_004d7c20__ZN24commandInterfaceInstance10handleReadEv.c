// EA 0x4d7c20 _ZN24commandInterfaceInstance10handleReadEv
__int64 __fastcall commandInterfaceInstance::handleRead(commandInterfaceInstance *this)
{
  __int64 result; // rax
  QIODevice *v3; // rdi
  __int64 v4; // rax
  __int64 v5; // rbp
  int v6; // edx
  __int64 v7; // rax
  volatile signed __int32 *v8; // rdi
  signed __int32 v9; // et0
  __int64 v10; // rdi
  __int64 v11; // rbp
  volatile signed __int32 *v12; // rdi
  signed __int32 v13; // et0
  __int64 v14; // rdi
  volatile signed __int32 *v15; // rdi
  signed __int32 v16; // et0
  volatile signed __int32 *v17; // rdi
  int v18; // eax
  signed __int32 v19; // et0
  volatile signed __int32 *v20; // rdi
  signed __int32 v21; // et0
  Logger *v22; // rdi
  bool v23; // zf
  int v24; // edx
  volatile signed __int32 *v25; // rax
  __int64 v26; // rax
  _QWORD *v27; // rbp
  tunnelCommand *IOBlockFromDataStream; // rbp
  char v29; // al
  const QVariant *v30; // rax
  tunDevice *v31; // rdi
  int v32; // edx
  volatile signed __int32 *v33; // rax
  __int64 v34; // rax
  _QWORD *v35; // rbp
  _QWORD *v36; // rbp
  int v37; // edx
  volatile signed __int32 *v38; // rax
  _QWORD *v39; // rbp
  const QVariant *v40; // rax
  __int64 v41; // r15
  _DWORD *v42; // rax
  __int64 v43; // rax
  __int64 v44; // rax
  __int64 v45; // rax
  __int64 v46; // rax
  __int64 v47; // rax
  QDebug *v48; // [rsp+8h] [rbp-C0h]
  unsigned int v49; // [rsp+8h] [rbp-C0h]
  __int64 v50; // [rsp+18h] [rbp-B0h]
  volatile signed __int32 *v51; // [rsp+28h] [rbp-A0h] BYREF
  _DWORD *v52; // [rsp+30h] [rbp-98h] BYREF
  __int64 v53; // [rsp+38h] [rbp-90h] BYREF
  volatile signed __int32 *v54; // [rsp+40h] [rbp-88h] BYREF
  __int64 v55; // [rsp+48h] [rbp-80h] BYREF
  volatile signed __int32 *v56[4]; // [rsp+50h] [rbp-78h] BYREF
  __int64 v57; // [rsp+70h] [rbp-58h] BYREF
  __int64 v58; // [rsp+78h] [rbp-50h]
  __int64 v59; // [rsp+80h] [rbp-48h]
  char *v60; // [rsp+88h] [rbp-40h]

  while ( 1 )
  {
    if ( !*((_QWORD *)this + 3) )
    {
      result = (*(__int64 (__fastcall **)(_QWORD))(**((_QWORD **)this + 2) + 160LL))(*((_QWORD *)this + 2));
      if ( result <= 7 )
        return result;
      v3 = *((QIODevice **)this + 2);
      QIODevice::read(v3, (char *)this + 24, 8);
      *((_QWORD *)this + 4) = 0;
      if ( *(_BYTE *)(Logger::globalInstance(v3) + 50) )
      {
        v57 = 2;
        v60 = "default";
        v58 = 0;
        v59 = 0;
        QMessageLogger::debug((QMessageLogger *)&v54);
        v38 = v54;
        if ( *((int *)v54 + 10) > 1 )
          *((_DWORD *)v54 + 18) |= 1u;
        *((_BYTE *)v38 + 32) = 0;
        v56[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"  Ix%1 ", (const char *)7, v37);
        QString::arg(&v55, v56, this, 16, 16, 48);
        QDebug::putString((QDebug *)&v54, (const QChar *)(*(_QWORD *)(v55 + 16) + v55), *(unsigned int *)(v55 + 4));
        if ( *((_BYTE *)v54 + 32) )
          QTextStream::operator<<(v54, 32);
        v39 = (_QWORD *)QDebug::operator<<(&v54, " Read header for a block of ");
        QTextStream::operator<<(*v39, *((_QWORD *)this + 3));
        if ( *(_BYTE *)(*v39 + 32LL) )
          QTextStream::operator<<(*v39, 32);
        QDebug::operator<<(v39, " bytes");
        QString::~QString(&v55);
        QString::~QString(v56);
        QDebug::~QDebug((QDebug *)&v54);
      }
    }
    result = (*(__int64 (__fastcall **)(_QWORD))(**((_QWORD **)this + 2) + 160LL))(*((_QWORD *)this + 2));
    if ( !result )
      return result;
    v4 = (*(__int64 (__fastcall **)(_QWORD))(**((_QWORD **)this + 2) + 160LL))(*((_QWORD *)this + 2));
    v5 = *((_QWORD *)this + 3);
    if ( v5 > v4 )
      v5 = (*(__int64 (__fastcall **)(_QWORD))(**((_QWORD **)this + 2) + 160LL))(*((_QWORD *)this + 2));
    QIODevice::read((QIODevice *)&v51, *((QIODevice **)this + 2));
    if ( *((_DWORD *)v51 + 1) != v5 )
    {
      v57 = 2;
      v58 = 0;
      v59 = 0;
      v60 = "default";
      QMessageLogger::debug((QMessageLogger *)&v53);
      v7 = v53;
      if ( *(int *)(v53 + 40) > 1 )
        *(_DWORD *)(v53 + 72) |= 1u;
      *(_BYTE *)(v7 + 32) = 0;
      v55 = QString::fromAscii_helper((QString *)"  Ix%1 ", (const char *)7, v6);
      QString::arg(&v54, &v55, this, 16, 16, 48);
      QDebug::putString((QDebug *)&v53, (const QChar *)((char *)v54 + *((_QWORD *)v54 + 2)), *((unsigned int *)v54 + 1));
      v48 = (QDebug *)v53;
      if ( *(_BYTE *)(v53 + 32) )
      {
        QTextStream::operator<<(v53, 32);
        v48 = (QDebug *)v53;
      }
      QString::fromUtf8_helper((QString *)v56, " Error occured while reading command. Unable to read ", 53);
      QTextStream::operator<<(v48, v56);
      v8 = v56[0];
      if ( *v56[0] && (*v56[0] == -1 || (v9 = _InterlockedSub(v56[0], 1u), v8 = v56[0], v9)) )
      {
        v10 = v53;
        if ( !*(_BYTE *)(v53 + 32) )
          goto LABEL_16;
LABEL_51:
        QTextStream::operator<<(v10, 32);
        v10 = v53;
      }
      else
      {
        QArrayData::deallocate(v8, 2, 8);
        v10 = v53;
        if ( *(_BYTE *)(v53 + 32) )
          goto LABEL_51;
      }
LABEL_16:
      QTextStream::operator<<(v10, v5);
      v11 = v53;
      if ( *(_BYTE *)(v53 + 32) )
      {
        QTextStream::operator<<(v53, 32);
        v11 = v53;
      }
      QString::fromUtf8_helper((QString *)v56, " from local socket (pipe)", 25);
      QTextStream::operator<<(v11, v56);
      v12 = v56[0];
      if ( *v56[0] && (*v56[0] == -1 || (v13 = _InterlockedSub(v56[0], 1u), v12 = v56[0], v13)) )
      {
        v14 = v53;
        if ( !*(_BYTE *)(v53 + 32) )
        {
LABEL_22:
          v15 = v54;
          if ( *v54 && (*v54 == -1 || (v16 = _InterlockedSub(v54, 1u), v15 = v54, v16)) )
          {
            v17 = (volatile signed __int32 *)v55;
            v18 = *(_DWORD *)v55;
            if ( *(_DWORD *)v55 )
            {
LABEL_26:
              if ( v18 == -1 )
                goto LABEL_28;
              v19 = _InterlockedSub(v17, 1u);
              v17 = (volatile signed __int32 *)v55;
              if ( v19 )
                goto LABEL_28;
            }
          }
          else
          {
            QArrayData::deallocate(v15, 2, 8);
            v17 = (volatile signed __int32 *)v55;
            v18 = *(_DWORD *)v55;
            if ( *(_DWORD *)v55 )
              goto LABEL_26;
          }
          QArrayData::deallocate(v17, 2, 8);
LABEL_28:
          QDebug::~QDebug((QDebug *)&v53);
          goto LABEL_29;
        }
      }
      else
      {
        QArrayData::deallocate(v12, 2, 8);
        v14 = v53;
        if ( !*(_BYTE *)(v53 + 32) )
          goto LABEL_22;
      }
      QTextStream::operator<<(v14, 32);
      goto LABEL_22;
    }
    v22 = (commandInterfaceInstance *)((char *)this + 40);
    QByteArray::append((commandInterfaceInstance *)((char *)this + 40), (const QByteArray *)&v51);
    *((_QWORD *)this + 4) += v5;
    v23 = *((_QWORD *)this + 3) == v5;
    *((_QWORD *)this + 3) -= v5;
    if ( v23 )
    {
      if ( *(_BYTE *)(Logger::globalInstance(v22) + 50) )
      {
        v57 = 2;
        v58 = 0;
        v59 = 0;
        v60 = "default";
        QMessageLogger::debug((QMessageLogger *)&v54);
        v25 = v54;
        if ( *((int *)v54 + 10) > 1 )
          *((_DWORD *)v54 + 18) |= 1u;
        *((_BYTE *)v25 + 32) = 0;
        v56[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"  Ix%1 ", (const char *)7, v24);
        QString::arg(&v55, v56, this, 16, 16, 48);
        v26 = QDebug::operator<<(&v54, v55);
        v27 = (_QWORD *)QDebug::operator<<(v26, " Read whole block with ");
        QTextStream::operator<<(*v27, *(unsigned int *)(*((_QWORD *)this + 5) + 4LL));
        if ( *(_BYTE *)(*v27 + 32LL) )
          QTextStream::operator<<(*v27, 32);
        QDebug::operator<<(v27, " bytes");
        QString::~QString(&v55);
        QString::~QString(v56);
        QDebug::~QDebug((QDebug *)&v54);
      }
      QDataStream::QDataStream(v56, (char *)this + 40, 1);
      IOBlockFromDataStream = (tunnelCommand *)getIOBlockFromDataStream((QDataStream *)v56);
      QByteArray::clear((commandInterfaceInstance *)((char *)this + 40));
      *((_QWORD *)this + 4) = 0;
      if ( IOBlockFromDataStream )
      {
        if ( *(_BYTE *)(Logger::globalInstance((commandInterfaceInstance *)((char *)this + 40)) + 50) )
        {
          v57 = 2;
          v60 = "default";
          v58 = 0;
          v59 = 0;
          QMessageLogger::debug((QMessageLogger *)&v52);
          v42 = v52;
          if ( (int)v52[10] > 1 )
            v52[18] |= 1u;
          *((_BYTE *)v42 + 32) = 0;
          QString::QString((QString *)&v54, "  Ix%1 ");
          QString::arg(&v53, &v54, this, 16, 16, 48);
          v43 = QDebug::operator<<(&v52, v53);
          v50 = QDebug::operator<<(v43, "+++++   RECEIVED    +++++\n");
          tunnelIOBlock::toString((tunnelIOBlock *)&v55);
          QDebug::operator<<(v50, v55);
          QString::~QString(&v55);
          QString::~QString(&v53);
          QString::~QString(&v54);
          QDebug::~QDebug((QDebug *)&v52);
        }
        v29 = *((_BYTE *)IOBlockFromDataStream + 8);
        if ( v29 )
        {
          if ( v29 == 2 )
          {
            QString::QString((QString *)&v55, "PacketBody");
            v30 = (const QVariant *)QMap<QString,QVariant>::operator[]((char *)IOBlockFromDataStream + 16, &v55);
            QVariant::QVariant((QVariant *)&v57, v30);
            QVariant::toByteArray((QVariant *)&v52);
            QVariant::~QVariant((QVariant *)&v57);
            QString::~QString(&v55);
            if ( v52[1] )
            {
              v31 = *((tunDevice **)this + 10);
              if ( v31 )
              {
                if ( !(unsigned __int8)tunDevice::writePacket(v31, (const QByteArray *)&v52) )
                {
                  v57 = 2;
                  v60 = "default";
                  v58 = 0;
                  v59 = 0;
                  QMessageLogger::critical((QMessageLogger *)&v53);
                  v44 = v53;
                  if ( *(int *)(v53 + 40) > 1 )
                    *(_DWORD *)(v53 + 72) |= 1u;
                  *(_BYTE *)(v44 + 32) = 0;
                  QString::QString((QString *)&v55, "  Ix%1 ");
                  QString::arg(&v54, &v55, this, 16, 16, 48);
                  v45 = QDebug::operator<<(&v53, v54);
                  QDebug::operator<<(v45, "Unable to write packet to TUN device, closing interface connection");
                  QString::~QString(&v54);
                  QString::~QString(&v55);
                  QDebug::~QDebug((QDebug *)&v53);
                  QObject::deleteLater(this);
                }
              }
              else if ( *(_BYTE *)(Logger::globalInstance(nullptr) + 50) )
              {
                v57 = 2;
                v60 = "default";
                v58 = 0;
                v59 = 0;
                QMessageLogger::debug((QMessageLogger *)&v53);
                v46 = v53;
                if ( *(int *)(v53 + 40) > 1 )
                  *(_DWORD *)(v53 + 72) |= 1u;
                *(_BYTE *)(v46 + 32) = 0;
                QString::QString((QString *)&v55, "  Ix%1 ");
                QString::arg(&v54, &v55, this, 16, 16, 48);
                v47 = QDebug::operator<<(&v53, v54);
                QDebug::operator<<(v47, " Can't write packet until there is no tunnel device created");
                QString::~QString(&v54);
                QString::~QString(&v55);
                QDebug::~QDebug((QDebug *)&v53);
              }
            }
            QByteArray::~QByteArray(&v52);
          }
          (*(void (__fastcall **)(tunnelCommand *))(*(_QWORD *)IOBlockFromDataStream + 8LL))(IOBlockFromDataStream);
        }
        else
        {
          QString::QString((QString *)&v55, "CommandId");
          v40 = (const QVariant *)QMap<QString,QVariant>::operator[]((char *)IOBlockFromDataStream + 16, &v55);
          QVariant::QVariant((QVariant *)&v57, v40);
          v49 = QVariant::toUInt((QVariant *)&v57, nullptr);
          QVariant::~QVariant((QVariant *)&v57);
          QString::~QString(&v55);
          v41 = commandInterfaceInstance::processCommand(this, IOBlockFromDataStream);
          QVariant::QVariant((QVariant *)&v57, v49);
          QString::QString((QString *)&v55, "CommandId");
          QMap<QString,QVariant>::insert(v41 + 16, &v55, &v57);
          QString::~QString(&v55);
          QVariant::~QVariant((QVariant *)&v57);
          v57 = v41;
          QList<tunnelIOBlock *>::append((commandInterfaceInstance *)((char *)this + 72), &v57);
          commandInterfaceInstance::handleWrite(this, 0);
          (*(void (__fastcall **)(tunnelCommand *))(*(_QWORD *)IOBlockFromDataStream + 8LL))(IOBlockFromDataStream);
        }
      }
      QDataStream::~QDataStream((QDataStream *)v56);
    }
    else if ( *(_BYTE *)(Logger::globalInstance(v22) + 50) )
    {
      v57 = 2;
      v58 = 0;
      v59 = 0;
      v60 = "default";
      QMessageLogger::debug((QMessageLogger *)&v54);
      v33 = v54;
      if ( *((int *)v54 + 10) > 1 )
        *((_DWORD *)v54 + 18) |= 1u;
      *((_BYTE *)v33 + 32) = 0;
      v56[0] = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"  Ix%1 ", (const char *)7, v32);
      QString::arg(&v55, v56, this, 16, 16, 48);
      v34 = QDebug::operator<<(&v54, v55);
      v35 = (_QWORD *)QDebug::operator<<(v34, " Read block part ");
      QTextStream::operator<<(*v35, *((_QWORD *)this + 4));
      if ( *(_BYTE *)(*v35 + 32LL) )
        QTextStream::operator<<(*v35, 32);
      v36 = (_QWORD *)QDebug::operator<<(v35, " bytes complete, still to go ");
      QTextStream::operator<<(*v36, *((_QWORD *)this + 3));
      if ( *(_BYTE *)(*v36 + 32LL) )
        QTextStream::operator<<(*v36, 32);
      QDebug::operator<<(v36, " bytes");
      QString::~QString(&v55);
      QString::~QString(v56);
      QDebug::~QDebug((QDebug *)&v54);
    }
LABEL_29:
    v20 = v51;
    if ( *v51 )
    {
      if ( *v51 == -1 )
        continue;
      v21 = _InterlockedSub(v51, 1u);
      v20 = v51;
      if ( v21 )
        continue;
    }
    QArrayData::deallocate(v20, 1, 8);
  }
}
