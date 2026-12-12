// EA 0x4c11e6 _ZN10vpnSession10printReplyEP13QNetworkReply.cold
void __fastcall __noreturn vpnSession::printReply(
        vpnSession *this,
        QNetworkReply *a2,
        __int64 a3,
        __int64 a4,
        __int64 a5,
        __int64 a6,
        __int64 a7,
        void *a8,
        __int64 a9,
        QDebug *a10,
        __int64 a11,
        QRegularExpressionMatch *a12,
        void *a13)
{
  struct _Unwind_Exception *v13; // rbx
  void *v14; // rbp
  void *v15; // r12
  void *v16; // r14

  QString::~QString(a8);
  QString::~QString(v15);
  QDebug::~QDebug(a10);
  QRegularExpressionMatch::~QRegularExpressionMatch(a12);
  QRegularExpression::~QRegularExpression(v16);
  QString::~QString(v14);
  QList<QByteArray>::~QList(a13);
  _Unwind_Resume(v13);
}
