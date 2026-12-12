// EA 0x4f22b0 _ZN26tunnelCommandInterfaceReal15putPacketToSendERK10QByteArray
__int64 __fastcall tunnelCommandInterfaceReal::putPacketToSend(tunnelCommandInterfaceReal *this, const QByteArray *a2)
{
  __int64 v3; // rbx
  int v4; // edx
  volatile signed __int32 *v5; // rdi
  signed __int32 v6; // et0
  void **v7; // r8
  volatile signed __int32 *v9; // [rsp+8h] [rbp-40h] BYREF
  _QWORD v10[7]; // [rsp+10h] [rbp-38h] BYREF

  v3 = operator new(0x18u);
  *(_QWORD *)(v3 + 16) = QMapDataBase::shared_null;
  *(_QWORD *)v3 = off_DD71A0;
  *(_WORD *)(v3 + 8) = 258;
  QVariant::QVariant((QVariant *)v10, a2);
  v9 = (volatile signed __int32 *)QString::fromAscii_helper((QString *)"PacketBody", (const char *)0xA, v4);
  QMap<QString,QVariant>::insert(v3 + 16, &v9, v10);
  v5 = v9;
  if ( !*v9 || *v9 != -1 && (v6 = _InterlockedSub(v9, 1u), v5 = v9, !v6) )
    QArrayData::deallocate(v5, 2, 8);
  QVariant::~QVariant((QVariant *)v10);
  v10[0] = v3;
  QList<tunnelIOBlock *>::append((tunnelCommandInterfaceReal *)((char *)this + 88), v10);
  return QMetaObject::activate(this, (QObject *)&tunnelCommandInterfaceReal::staticMetaObject, nullptr, 0, v7);
}
