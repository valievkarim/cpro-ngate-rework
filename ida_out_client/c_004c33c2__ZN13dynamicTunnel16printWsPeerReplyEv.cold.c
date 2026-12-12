// EA 0x4c33c2 _ZN13dynamicTunnel16printWsPeerReplyEv.cold
void __fastcall __noreturn dynamicTunnel::printWsPeerReply(
        dynamicTunnel *this,
        __int64 a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        void *a7,
        __int64 a8,
        __int64 a9,
        void *a10,
        __int64 a11,
        __int64 a12,
        __int64 a13,
        char a14)
{
  struct _Unwind_Exception *v14; // rbx
  QDebug *v15; // rbp
  void *v16; // r12
  void *retaddr; // [rsp+0h] [rbp+0h]

  QString::~QString(v16);
  QString::~QString(retaddr);
  QString::~QString(a7);
  QDebug::~QDebug(v15);
  QByteArray::~QByteArray(&a14);
  QByteArray::~QByteArray(a10);
  QList<QPair<QByteArray,QByteArray>>::~QList(a11);
  _Unwind_Resume(v14);
}
