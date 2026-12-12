// EA 0x5094c0 _ZN8QMapNodeI7QStringP13dynamicTunnelE14destroySubTreeEv
void __fastcall QMapNode<QString,dynamicTunnel *>::destroySubTree(_QWORD *a1)
{
  _QWORD *v2; // rbp
  _QWORD *v3; // r12
  _QWORD *v4; // r13
  _QWORD *v5; // r12
  _QWORD *v6; // rbp
  _QWORD *v7; // r12
  _QWORD *v8; // rbp
  _QWORD *v9; // rbx
  _QWORD *v10; // rbp
  _QWORD *v11; // r12
  _QWORD *v12; // rbp
  _QWORD *v13; // rbx
  _QWORD *v14; // rbp
  _QWORD *v15; // rbx

  while ( 1 )
  {
    QString::~QString(a1 + 3);
    v2 = (_QWORD *)a1[1];
    if ( v2 )
    {
      QString::~QString(v2 + 3);
      v3 = (_QWORD *)v2[1];
      if ( v3 )
      {
        QString::~QString(v3 + 3);
        v4 = (_QWORD *)v3[1];
        if ( v4 )
        {
          QString::~QString(v4 + 3);
          if ( v4[1] )
            QMapNode<QString,dynamicTunnel *>::destroySubTree();
          if ( v4[2] )
            QMapNode<QString,dynamicTunnel *>::destroySubTree();
        }
        v5 = (_QWORD *)v3[2];
        if ( v5 )
        {
          QString::~QString(v5 + 3);
          if ( v5[1] )
            QMapNode<QString,dynamicTunnel *>::destroySubTree();
          if ( v5[2] )
            QMapNode<QString,dynamicTunnel *>::destroySubTree();
        }
      }
      v6 = (_QWORD *)v2[2];
      if ( v6 )
      {
        QString::~QString(v6 + 3);
        v7 = (_QWORD *)v6[1];
        if ( v7 )
        {
          QString::~QString(v7 + 3);
          if ( v7[1] )
            QMapNode<QString,dynamicTunnel *>::destroySubTree();
          if ( v7[2] )
            QMapNode<QString,dynamicTunnel *>::destroySubTree();
        }
        v8 = (_QWORD *)v6[2];
        if ( v8 )
        {
          QString::~QString(v8 + 3);
          if ( v8[1] )
            QMapNode<QString,dynamicTunnel *>::destroySubTree();
          if ( v8[2] )
            QMapNode<QString,dynamicTunnel *>::destroySubTree();
        }
      }
    }
    v9 = (_QWORD *)a1[2];
    if ( !v9 )
      break;
    QString::~QString(v9 + 3);
    v10 = (_QWORD *)v9[1];
    if ( v10 )
    {
      QString::~QString(v10 + 3);
      v11 = (_QWORD *)v10[1];
      if ( v11 )
      {
        QString::~QString(v11 + 3);
        if ( v11[1] )
          QMapNode<QString,dynamicTunnel *>::destroySubTree();
        if ( v11[2] )
          QMapNode<QString,dynamicTunnel *>::destroySubTree();
      }
      v12 = (_QWORD *)v10[2];
      if ( v12 )
      {
        QString::~QString(v12 + 3);
        if ( v12[1] )
          QMapNode<QString,dynamicTunnel *>::destroySubTree();
        if ( v12[2] )
          QMapNode<QString,dynamicTunnel *>::destroySubTree();
      }
    }
    v13 = (_QWORD *)v9[2];
    if ( !v13 )
      break;
    QString::~QString(v13 + 3);
    v14 = (_QWORD *)v13[1];
    if ( v14 )
    {
      QString::~QString(v14 + 3);
      if ( v14[1] )
        QMapNode<QString,dynamicTunnel *>::destroySubTree();
      if ( v14[2] )
        QMapNode<QString,dynamicTunnel *>::destroySubTree();
    }
    v15 = (_QWORD *)v13[2];
    if ( !v15 )
      break;
    QString::~QString(v15 + 3);
    if ( v15[1] )
    {
      QMapNode<QString,dynamicTunnel *>::destroySubTree();
      a1 = (_QWORD *)v15[2];
      if ( !a1 )
        return;
    }
    else
    {
      a1 = (_QWORD *)v15[2];
      if ( !a1 )
        return;
    }
  }
}
