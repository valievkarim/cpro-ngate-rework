// EA 0x86f1c0 _ZN23QCoreApplicationPrivate27processCommandLineArgumentsEv
void __fastcall QCoreApplicationPrivate::processCommandLineArguments(QCoreApplicationPrivate *this)
{
  int *v2; // r11
  int v3; // r9d
  int v4; // ebp
  int i; // ebx
  __int64 v6; // r8
  __int64 v7; // r10
  _BYTE *v8; // rax
  const char *v9; // rdx
  __int64 v10; // rdx
  int v11; // edx
  const char *v12; // rsi
  volatile signed __int32 *v13; // rax
  volatile signed __int32 *v14; // rdx
  char *v15; // [rsp+8h] [rbp-50h]
  volatile signed __int32 *v16; // [rsp+18h] [rbp-40h] BYREF

  v2 = *((int **)this + 12);
  v3 = *v2;
  v4 = *v2 != 0;
  if ( *v2 > 1 )
  {
    for ( i = 1; i < v3; ++i )
    {
      v6 = *((_QWORD *)this + 13);
      v7 = 8LL * i;
      v8 = *(_BYTE **)(v6 + v7);
      if ( v8 )
      {
        if ( *v8 == 45 )
        {
          v9 = &v8[v8[1] == 45];
          if ( !memcmp(v9, "-qmljsdebugger=", 0xFu) )
          {
            v15 = (char *)(v9 + 15);
            v11 = strlen(v9 + 15);
            goto LABEL_14;
          }
          if ( !strcmp(v9, "-qmljsdebugger") && i < v3 - 1 )
          {
            v12 = *(const char **)(v6 + v7 + 8);
            ++i;
            v11 = -1;
            if ( v12 )
            {
              v15 = *(char **)(v6 + v7 + 8);
              v11 = strlen(v15);
LABEL_14:
              v12 = v15;
            }
            QString::fromLocal8Bit_helper((QString *)&v16, v12, v11);
            v14 = v16;
            v16 = *((volatile signed __int32 **)this + 19);
            v13 = v16;
            *((_QWORD *)this + 19) = v14;
            if ( !*v13 || *v13 != -1 && !_InterlockedSub(v13, 1u) )
              QArrayData::deallocate(v16, 2, 8);
            v2 = *((int **)this + 12);
            v3 = *v2;
            continue;
          }
        }
        v10 = v4++;
        *(_QWORD *)(v6 + 8 * v10) = v8;
      }
    }
  }
  if ( v4 < v3 )
  {
    *(_QWORD *)(*((_QWORD *)this + 13) + 8LL * v4) = 0;
    *v2 = v4;
  }
}
