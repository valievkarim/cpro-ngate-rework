// EA 0x4f8620 _ZN13tunnelCommand13getTypeStringEv
tunnelCommand *__fastcall tunnelCommand::getTypeString(tunnelCommand *this, __int64 a2, int a3)
{
  tunnelCommand *result; // rax

  switch ( *(_BYTE *)(a2 + 9) )
  {
    case 0:
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"Unknown", (const char *)7, a3);
      result = this;
      break;
    case 1:
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"OpenTun", (const char *)7, a3);
      result = this;
      break;
    case 2:
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"CloseTun", (const char *)8, a3);
      result = this;
      break;
    case 3:
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"ConfigureTun", (const char *)0xC, a3);
      result = this;
      break;
    case 4:
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"DeconfigureTun", (const char *)0xE, a3);
      result = this;
      break;
    case 5:
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"GetConfigInfo", (const char *)0xD, a3);
      result = this;
      break;
    default:
      *(_QWORD *)this = QString::fromAscii_helper((QString *)"ErrorType", (const char *)9, a3);
      result = this;
      break;
  }
  return result;
}
