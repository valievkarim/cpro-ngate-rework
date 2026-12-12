// EA 0x4d0a30 _ZN24commandInterfaceInstance18handleTunReadReadyEv
void __fastcall commandInterfaceInstance::handleTunReadReady(commandInterfaceInstance *this)
{
  tunDevice *v1; // rdi
  __int64 v2; // rbx
  int v3; // edx
  volatile signed __int32 *v4; // rax
  _QWORD *v5; // r12
  QMapNodeBase *v6; // r15
  QMapNodeBase *v7; // r13
  char v8; // r8
  bool v9; // r8
  __int64 Node; // rax
  volatile signed __int32 *v11; // rdx
  volatile signed __int32 *v12; // rdi
  signed __int32 v13; // et0
  volatile signed __int32 *v14; // rdi
  signed __int32 v15; // et0
  char v16; // [rsp+14h] [rbp-64h]
  volatile signed __int32 *v18; // [rsp+20h] [rbp-58h] BYREF
  volatile signed __int32 *v19; // [rsp+28h] [rbp-50h] BYREF
  _QWORD v20[9]; // [rsp+30h] [rbp-48h] BYREF

  v1 = *((tunDevice **)this + 10);
  if ( v1 )
  {
    v18 = (volatile signed __int32 *)&QArrayData::shared_null;
    while ( (unsigned __int8)tunDevice::readPacket(v1, (QByteArray *)&v18) )
    {
      v2 = operator new(0x18u);
      *(_QWORD *)(v2 + 16) = &QMapDataBase::shared_null;
      *(_QWORD *)v2 = off_CBCB90;
      *(_WORD *)(v2 + 8) = 258;
      QVariant::QVariant((QVariant *)v20, (const QByteArray *)&v18);
      v4 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"PacketBody", (const char *)0xA, v3);
      v5 = *(_QWORD **)(v2 + 16);
      v19 = v4;
      if ( *(_DWORD *)v5 > 1u )
      {
        QMap<QString,QVariant>::detach_helper(v2 + 16);
        v5 = *(_QWORD **)(v2 + 16);
      }
      v6 = (QMapNodeBase *)v5[2];
      v7 = nullptr;
      if ( v6 )
      {
        while ( 1 )
        {
          while ( !(unsigned __int8)operator<((char *)v6 + 24, &v19) )
          {
            v7 = v6;
            if ( !*((_QWORD *)v6 + 1) )
            {
              v8 = 1;
              goto LABEL_13;
            }
            v6 = *((QMapNodeBase **)v6 + 1);
          }
          if ( !*((_QWORD *)v6 + 2) )
            break;
          v6 = *((QMapNodeBase **)v6 + 2);
        }
        v8 = 0;
        if ( !v7 )
        {
          v5 = *(_QWORD **)(v2 + 16);
          v9 = 0;
          goto LABEL_15;
        }
LABEL_13:
        v16 = v8;
        if ( (unsigned __int8)operator<(&v19, (char *)v7 + 24) )
        {
          v5 = *(_QWORD **)(v2 + 16);
          v9 = v16;
          goto LABEL_15;
        }
        QVariant::operator=((char *)v7 + 32, v20);
      }
      else
      {
        v6 = (QMapNodeBase *)(v5 + 1);
        v9 = 1;
LABEL_15:
        Node = QMapDataBase::createNode((QMapDataBase *)v5, 48, 8, v6, v9);
        v11 = v19;
        *(_QWORD *)(Node + 24) = v19;
        if ( (unsigned int)(*v11 + 1) > 1 )
          _InterlockedAdd(v11, 1u);
        QVariant::QVariant((QVariant *)(Node + 32), (const QVariant *)v20);
      }
      v12 = v19;
      if ( !*v19 || *v19 != -1 && (v13 = _InterlockedSub(v19, 1u), v12 = v19, !v13) )
        QArrayData::deallocate(v12, 2, 8);
      QVariant::~QVariant((QVariant *)v20);
      v20[0] = v2;
      QList<tunnelIOBlock *>::append((commandInterfaceInstance *)((char *)this + 72), v20);
      commandInterfaceInstance::handleWrite(this, 0);
      v1 = *((tunDevice **)this + 10);
    }
    v14 = v18;
    if ( !*v18 || *v18 != -1 && (v15 = _InterlockedSub(v18, 1u), v14 = v18, !v15) )
      QArrayData::deallocate(v14, 1, 8);
  }
}
