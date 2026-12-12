// EA 0x5096f0 _ZN8QMapDataI7QStringP13dynamicTunnelE7destroyEv
__int64 __fastcall QMapData<QString,dynamicTunnel *>::destroy(QMapDataBase *this, QMapNodeBase *a2)
{
  _QWORD *v3; // rbx
  _QWORD *v4; // r12
  _QWORD *v5; // r13
  _QWORD *v6; // r14
  _QWORD *v7; // r15
  __int64 v8; // rax
  __int64 v9; // rax
  __int64 v10; // rdx
  __int64 v11; // rdx
  _QWORD *v12; // rdi
  _QWORD *v13; // rdi
  __int64 v14; // rax
  __int64 v15; // rax
  _QWORD *v16; // rdi
  _QWORD *v17; // rdi
  _QWORD *v18; // r15
  __int64 v19; // rax
  __int64 v20; // rax
  _QWORD *v21; // rdi
  _QWORD *v22; // rdi
  _QWORD *v23; // r15
  _QWORD *v24; // rdi
  _QWORD *v25; // rdi
  _QWORD *v26; // r14
  _QWORD *v27; // r15
  __int64 v28; // rax
  __int64 v29; // rax
  _QWORD *v30; // rdi
  _QWORD *v31; // rdi
  _QWORD *v32; // r15
  _QWORD *v33; // rdi
  _QWORD *v34; // rdi
  _QWORD *v35; // r14
  _QWORD *v36; // r15
  _QWORD *v37; // rdi
  _QWORD *v38; // rdi
  _QWORD *v39; // r14
  _QWORD *v40; // rdi
  _QWORD *v41; // rdi
  _QWORD *v42; // r13
  _QWORD *v43; // r14
  _QWORD *v44; // r15
  __int64 v45; // rax
  __int64 v46; // rax
  _QWORD *v47; // rdi
  _QWORD *v48; // rdi
  _QWORD *v49; // r15
  _QWORD *v50; // rdi
  _QWORD *v51; // rdi
  _QWORD *v52; // r14
  _QWORD *v53; // r15
  _QWORD *v54; // rdi
  _QWORD *v55; // rdi
  _QWORD *v56; // r14
  _QWORD *v57; // rdi
  _QWORD *v58; // rdi
  _QWORD *v59; // r13
  _QWORD *v60; // r14
  _QWORD *v61; // r15
  _QWORD *v62; // rdi
  _QWORD *v63; // rdi
  _QWORD *v64; // r14
  _QWORD *v65; // rdi
  _QWORD *v66; // rdi
  _QWORD *v67; // r13
  _QWORD *v68; // r14
  _QWORD *v69; // rdi
  _QWORD *v70; // rdi
  _QWORD *v71; // r13
  _QWORD *v72; // rdi
  _QWORD *v73; // rdi
  _QWORD *v74; // r12
  _QWORD *v75; // r13
  _QWORD *v76; // r14
  _QWORD *v77; // r15
  __int64 v78; // rax
  __int64 v79; // rax
  _QWORD *v80; // rdi
  _QWORD *v81; // rdi
  _QWORD *v82; // r15
  _QWORD *v83; // rdi
  _QWORD *v84; // rdi
  _QWORD *v85; // r14
  _QWORD *v86; // r15
  _QWORD *v87; // rdi
  _QWORD *v88; // rdi
  _QWORD *v89; // r14
  _QWORD *v90; // rdi
  _QWORD *v91; // rdi
  _QWORD *v92; // r13
  _QWORD *v93; // r14
  _QWORD *v94; // r15
  _QWORD *v95; // rdi
  _QWORD *v96; // rdi
  _QWORD *v97; // r14
  _QWORD *v98; // rdi
  _QWORD *v99; // rdi
  _QWORD *v100; // r13
  _QWORD *v101; // r14
  _QWORD *v102; // rdi
  _QWORD *v103; // rdi
  _QWORD *v104; // r13
  _QWORD *v105; // rdi
  _QWORD *v106; // rdi
  _QWORD *v107; // r12
  _QWORD *v108; // r13
  _QWORD *v109; // r14
  _QWORD *v110; // r15
  _QWORD *v111; // rdi
  _QWORD *v112; // rdi
  _QWORD *v113; // r14
  _QWORD *v114; // rdi
  _QWORD *v115; // rdi
  _QWORD *v116; // r13
  _QWORD *v117; // r14
  _QWORD *v118; // rdi
  _QWORD *v119; // rdi
  _QWORD *v120; // r13
  _QWORD *v121; // rdi
  _QWORD *v122; // rdi
  _QWORD *v123; // r12
  _QWORD *v124; // r13
  _QWORD *v125; // r14
  _QWORD *v126; // rdi
  _QWORD *v127; // rdi
  _QWORD *v128; // r13
  _QWORD *v129; // rdi
  _QWORD *v130; // rdi
  _QWORD *v131; // r12
  _QWORD *v132; // r13
  _QWORD *v133; // rdi
  _QWORD *v134; // rdi
  _QWORD *v135; // r12
  _QWORD *v136; // rdi
  _QWORD *v137; // rdi
  _QWORD *v138; // rbx
  _QWORD *v139; // r12
  _QWORD *v140; // r13
  _QWORD *v141; // r14
  _QWORD *v142; // r15
  __int64 v143; // rax
  __int64 v144; // rax
  _QWORD *v145; // rdi
  _QWORD *v146; // rdi
  _QWORD *v147; // r15
  _QWORD *v148; // rdi
  _QWORD *v149; // rdi
  _QWORD *v150; // r14
  _QWORD *v151; // r15
  _QWORD *v152; // rdi
  _QWORD *v153; // rdi
  _QWORD *v154; // r14
  _QWORD *v155; // rdi
  _QWORD *v156; // rdi
  _QWORD *v157; // r13
  _QWORD *v158; // r14
  _QWORD *v159; // r15
  _QWORD *v160; // rdi
  _QWORD *v161; // rdi
  _QWORD *v162; // r14
  _QWORD *v163; // rdi
  _QWORD *v164; // rdi
  _QWORD *v165; // r13
  _QWORD *v166; // r14
  _QWORD *v167; // rdi
  _QWORD *v168; // rdi
  _QWORD *v169; // r13
  _QWORD *v170; // rdi
  _QWORD *v171; // rdi
  _QWORD *v172; // r12
  _QWORD *v173; // r13
  _QWORD *v174; // r14
  _QWORD *v175; // r15
  _QWORD *v176; // rdi
  _QWORD *v177; // rdi
  _QWORD *v178; // r14
  _QWORD *v179; // rdi
  _QWORD *v180; // rdi
  _QWORD *v181; // r13
  _QWORD *v182; // r14
  _QWORD *v183; // rdi
  _QWORD *v184; // rdi
  _QWORD *v185; // r13
  _QWORD *v186; // rdi
  _QWORD *v187; // rdi
  _QWORD *v188; // r12
  _QWORD *v189; // r13
  _QWORD *v190; // r14
  _QWORD *v191; // rdi
  _QWORD *v192; // rdi
  _QWORD *v193; // r13
  _QWORD *v194; // rdi
  _QWORD *v195; // rdi
  _QWORD *v196; // r12
  _QWORD *v197; // r13
  _QWORD *v198; // rdi
  _QWORD *v199; // rdi
  _QWORD *v200; // r12
  _QWORD *v201; // rdi
  _QWORD *v202; // rdi
  _QWORD *v203; // rbx
  _QWORD *v204; // r12
  _QWORD *v205; // r13
  _QWORD *v206; // r14
  _QWORD *v207; // r15
  _QWORD *v208; // rdi
  _QWORD *v209; // rdi
  _QWORD *v210; // r14
  _QWORD *v211; // rdi
  _QWORD *v212; // rdi
  _QWORD *v213; // r13
  _QWORD *v214; // r14
  _QWORD *v215; // rdi
  _QWORD *v216; // rdi
  _QWORD *v217; // r13
  _QWORD *v218; // rdi
  _QWORD *v219; // rdi
  _QWORD *v220; // r12
  _QWORD *v221; // r13
  _QWORD *v222; // r14
  _QWORD *v223; // rdi
  _QWORD *v224; // rdi
  _QWORD *v225; // r13
  _QWORD *v226; // rdi
  _QWORD *v227; // rdi
  _QWORD *v228; // r12
  _QWORD *v229; // r13
  _QWORD *v230; // rdi
  _QWORD *v231; // rdi
  _QWORD *v232; // r12
  _QWORD *v233; // rdi
  _QWORD *v234; // rdi
  _QWORD *v235; // rbx
  _QWORD *v236; // r12
  _QWORD *v237; // r13
  _QWORD *v238; // r14
  _QWORD *v239; // rdi
  _QWORD *v240; // rdi
  _QWORD *v241; // r13
  _QWORD *v242; // rdi
  _QWORD *v243; // rdi
  _QWORD *v244; // r12
  _QWORD *v245; // r13
  _QWORD *v246; // rdi
  _QWORD *v247; // rdi
  _QWORD *v248; // r12
  _QWORD *v249; // rdi
  _QWORD *v250; // rdi
  _QWORD *v251; // rbx
  _QWORD *v252; // r12
  _QWORD *v253; // r13
  _QWORD *v254; // rdi
  _QWORD *v255; // rdi
  _QWORD *v256; // r12
  _QWORD *v257; // rdi
  _QWORD *v258; // rdi
  _QWORD *v259; // rbx
  _QWORD *v260; // r12
  _QWORD *v261; // rdi
  _QWORD *v262; // rdi
  _QWORD *v263; // rbx
  _QWORD *v264; // rdi
  _QWORD *v265; // rdi
  __int64 v267; // [rsp+0h] [rbp-48h]
  __int64 v268; // [rsp+0h] [rbp-48h]
  __int64 v269; // [rsp+0h] [rbp-48h]
  __int64 v270; // [rsp+0h] [rbp-48h]
  __int64 v271; // [rsp+0h] [rbp-48h]
  __int64 v272; // [rsp+0h] [rbp-48h]
  __int64 v273; // [rsp+0h] [rbp-48h]
  __int64 v274; // [rsp+0h] [rbp-48h]
  __int64 v275; // [rsp+0h] [rbp-48h]
  __int64 v276; // [rsp+0h] [rbp-48h]
  __int64 v277; // [rsp+8h] [rbp-40h]
  __int64 v278; // [rsp+8h] [rbp-40h]

  v3 = *((_QWORD **)this + 2);
  if ( v3 )
  {
    QString::~QString(v3 + 3);
    v4 = (_QWORD *)v3[1];
    if ( v4 )
    {
      QString::~QString(v4 + 3);
      v5 = (_QWORD *)v4[1];
      if ( v5 )
      {
        QString::~QString(v5 + 3);
        v6 = (_QWORD *)v5[1];
        if ( v6 )
        {
          QString::~QString(v6 + 3);
          v7 = (_QWORD *)v6[1];
          if ( v7 )
          {
            QString::~QString(v7 + 3);
            v8 = v7[1];
            if ( v8 )
            {
              v267 = v7[1];
              QString::~QString((void *)(v8 + 24));
              v9 = v267;
              v10 = *(_QWORD *)(v267 + 8);
              if ( v10 )
              {
                v277 = v267;
                v268 = *(_QWORD *)(v267 + 8);
                QString::~QString((void *)(v10 + 24));
                v11 = v268;
                v9 = v277;
                v12 = *(_QWORD **)(v268 + 8);
                if ( v12 )
                {
                  v278 = v268;
                  v269 = v9;
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v12);
                  v11 = v278;
                  v9 = v269;
                }
                v13 = *(_QWORD **)(v11 + 16);
                if ( v13 )
                {
                  v270 = v9;
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v13);
                  v9 = v270;
                }
              }
              v14 = *(_QWORD *)(v9 + 16);
              if ( v14 )
              {
                v271 = v14;
                QString::~QString((void *)(v14 + 24));
                v15 = v271;
                v16 = *(_QWORD **)(v271 + 8);
                if ( v16 )
                {
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v16);
                  v15 = v271;
                }
                v17 = *(_QWORD **)(v15 + 16);
                if ( v17 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v17);
              }
            }
            v18 = (_QWORD *)v7[2];
            if ( v18 )
            {
              QString::~QString(v18 + 3);
              v19 = v18[1];
              if ( v19 )
              {
                v272 = v18[1];
                QString::~QString((void *)(v19 + 24));
                v20 = v272;
                v21 = *(_QWORD **)(v272 + 8);
                if ( v21 )
                {
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v21);
                  v20 = v272;
                }
                v22 = *(_QWORD **)(v20 + 16);
                if ( v22 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v22);
              }
              v23 = (_QWORD *)v18[2];
              if ( v23 )
              {
                QString::~QString(v23 + 3);
                v24 = (_QWORD *)v23[1];
                if ( v24 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v24);
                v25 = (_QWORD *)v23[2];
                if ( v25 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v25);
              }
            }
          }
          v26 = (_QWORD *)v6[2];
          if ( v26 )
          {
            QString::~QString(v26 + 3);
            v27 = (_QWORD *)v26[1];
            if ( v27 )
            {
              QString::~QString(v27 + 3);
              v28 = v27[1];
              if ( v28 )
              {
                v273 = v27[1];
                QString::~QString((void *)(v28 + 24));
                v29 = v273;
                v30 = *(_QWORD **)(v273 + 8);
                if ( v30 )
                {
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v30);
                  v29 = v273;
                }
                v31 = *(_QWORD **)(v29 + 16);
                if ( v31 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v31);
              }
              v32 = (_QWORD *)v27[2];
              if ( v32 )
              {
                QString::~QString(v32 + 3);
                v33 = (_QWORD *)v32[1];
                if ( v33 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v33);
                v34 = (_QWORD *)v32[2];
                if ( v34 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v34);
              }
            }
            v35 = (_QWORD *)v26[2];
            if ( v35 )
            {
              QString::~QString(v35 + 3);
              v36 = (_QWORD *)v35[1];
              if ( v36 )
              {
                QString::~QString(v36 + 3);
                v37 = (_QWORD *)v36[1];
                if ( v37 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v37);
                v38 = (_QWORD *)v36[2];
                if ( v38 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v38);
              }
              v39 = (_QWORD *)v35[2];
              if ( v39 )
              {
                QString::~QString(v39 + 3);
                v40 = (_QWORD *)v39[1];
                if ( v40 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v40);
                v41 = (_QWORD *)v39[2];
                if ( v41 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v41);
              }
            }
          }
        }
        v42 = (_QWORD *)v5[2];
        if ( v42 )
        {
          QString::~QString(v42 + 3);
          v43 = (_QWORD *)v42[1];
          if ( v43 )
          {
            QString::~QString(v43 + 3);
            v44 = (_QWORD *)v43[1];
            if ( v44 )
            {
              QString::~QString(v44 + 3);
              v45 = v44[1];
              if ( v45 )
              {
                v274 = v44[1];
                QString::~QString((void *)(v45 + 24));
                v46 = v274;
                v47 = *(_QWORD **)(v274 + 8);
                if ( v47 )
                {
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v47);
                  v46 = v274;
                }
                v48 = *(_QWORD **)(v46 + 16);
                if ( v48 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v48);
              }
              v49 = (_QWORD *)v44[2];
              if ( v49 )
              {
                QString::~QString(v49 + 3);
                v50 = (_QWORD *)v49[1];
                if ( v50 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v50);
                v51 = (_QWORD *)v49[2];
                if ( v51 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v51);
              }
            }
            v52 = (_QWORD *)v43[2];
            if ( v52 )
            {
              QString::~QString(v52 + 3);
              v53 = (_QWORD *)v52[1];
              if ( v53 )
              {
                QString::~QString(v53 + 3);
                v54 = (_QWORD *)v53[1];
                if ( v54 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v54);
                v55 = (_QWORD *)v53[2];
                if ( v55 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v55);
              }
              v56 = (_QWORD *)v52[2];
              if ( v56 )
              {
                QString::~QString(v56 + 3);
                v57 = (_QWORD *)v56[1];
                if ( v57 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v57);
                v58 = (_QWORD *)v56[2];
                if ( v58 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v58);
              }
            }
          }
          v59 = (_QWORD *)v42[2];
          if ( v59 )
          {
            QString::~QString(v59 + 3);
            v60 = (_QWORD *)v59[1];
            if ( v60 )
            {
              QString::~QString(v60 + 3);
              v61 = (_QWORD *)v60[1];
              if ( v61 )
              {
                QString::~QString(v61 + 3);
                v62 = (_QWORD *)v61[1];
                if ( v62 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v62);
                v63 = (_QWORD *)v61[2];
                if ( v63 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v63);
              }
              v64 = (_QWORD *)v60[2];
              if ( v64 )
              {
                QString::~QString(v64 + 3);
                v65 = (_QWORD *)v64[1];
                if ( v65 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v65);
                v66 = (_QWORD *)v64[2];
                if ( v66 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v66);
              }
            }
            v67 = (_QWORD *)v59[2];
            if ( v67 )
            {
              QString::~QString(v67 + 3);
              v68 = (_QWORD *)v67[1];
              if ( v68 )
              {
                QString::~QString(v68 + 3);
                v69 = (_QWORD *)v68[1];
                if ( v69 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v69);
                v70 = (_QWORD *)v68[2];
                if ( v70 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v70);
              }
              v71 = (_QWORD *)v67[2];
              if ( v71 )
              {
                QString::~QString(v71 + 3);
                v72 = (_QWORD *)v71[1];
                if ( v72 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v72);
                v73 = (_QWORD *)v71[2];
                if ( v73 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v73);
              }
            }
          }
        }
      }
      v74 = (_QWORD *)v4[2];
      if ( v74 )
      {
        QString::~QString(v74 + 3);
        v75 = (_QWORD *)v74[1];
        if ( v75 )
        {
          QString::~QString(v75 + 3);
          v76 = (_QWORD *)v75[1];
          if ( v76 )
          {
            QString::~QString(v76 + 3);
            v77 = (_QWORD *)v76[1];
            if ( v77 )
            {
              QString::~QString(v77 + 3);
              v78 = v77[1];
              if ( v78 )
              {
                v275 = v77[1];
                QString::~QString((void *)(v78 + 24));
                v79 = v275;
                v80 = *(_QWORD **)(v275 + 8);
                if ( v80 )
                {
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v80);
                  v79 = v275;
                }
                v81 = *(_QWORD **)(v79 + 16);
                if ( v81 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v81);
              }
              v82 = (_QWORD *)v77[2];
              if ( v82 )
              {
                QString::~QString(v82 + 3);
                v83 = (_QWORD *)v82[1];
                if ( v83 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v83);
                v84 = (_QWORD *)v82[2];
                if ( v84 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v84);
              }
            }
            v85 = (_QWORD *)v76[2];
            if ( v85 )
            {
              QString::~QString(v85 + 3);
              v86 = (_QWORD *)v85[1];
              if ( v86 )
              {
                QString::~QString(v86 + 3);
                v87 = (_QWORD *)v86[1];
                if ( v87 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v87);
                v88 = (_QWORD *)v86[2];
                if ( v88 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v88);
              }
              v89 = (_QWORD *)v85[2];
              if ( v89 )
              {
                QString::~QString(v89 + 3);
                v90 = (_QWORD *)v89[1];
                if ( v90 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v90);
                v91 = (_QWORD *)v89[2];
                if ( v91 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v91);
              }
            }
          }
          v92 = (_QWORD *)v75[2];
          if ( v92 )
          {
            QString::~QString(v92 + 3);
            v93 = (_QWORD *)v92[1];
            if ( v93 )
            {
              QString::~QString(v93 + 3);
              v94 = (_QWORD *)v93[1];
              if ( v94 )
              {
                QString::~QString(v94 + 3);
                v95 = (_QWORD *)v94[1];
                if ( v95 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v95);
                v96 = (_QWORD *)v94[2];
                if ( v96 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v96);
              }
              v97 = (_QWORD *)v93[2];
              if ( v97 )
              {
                QString::~QString(v97 + 3);
                v98 = (_QWORD *)v97[1];
                if ( v98 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v98);
                v99 = (_QWORD *)v97[2];
                if ( v99 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v99);
              }
            }
            v100 = (_QWORD *)v92[2];
            if ( v100 )
            {
              QString::~QString(v100 + 3);
              v101 = (_QWORD *)v100[1];
              if ( v101 )
              {
                QString::~QString(v101 + 3);
                v102 = (_QWORD *)v101[1];
                if ( v102 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v102);
                v103 = (_QWORD *)v101[2];
                if ( v103 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v103);
              }
              v104 = (_QWORD *)v100[2];
              if ( v104 )
              {
                QString::~QString(v104 + 3);
                v105 = (_QWORD *)v104[1];
                if ( v105 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v105);
                v106 = (_QWORD *)v104[2];
                if ( v106 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v106);
              }
            }
          }
        }
        v107 = (_QWORD *)v74[2];
        if ( v107 )
        {
          QString::~QString(v107 + 3);
          v108 = (_QWORD *)v107[1];
          if ( v108 )
          {
            QString::~QString(v108 + 3);
            v109 = (_QWORD *)v108[1];
            if ( v109 )
            {
              QString::~QString(v109 + 3);
              v110 = (_QWORD *)v109[1];
              if ( v110 )
              {
                QString::~QString(v110 + 3);
                v111 = (_QWORD *)v110[1];
                if ( v111 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v111);
                v112 = (_QWORD *)v110[2];
                if ( v112 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v112);
              }
              v113 = (_QWORD *)v109[2];
              if ( v113 )
              {
                QString::~QString(v113 + 3);
                v114 = (_QWORD *)v113[1];
                if ( v114 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v114);
                v115 = (_QWORD *)v113[2];
                if ( v115 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v115);
              }
            }
            v116 = (_QWORD *)v108[2];
            if ( v116 )
            {
              QString::~QString(v116 + 3);
              v117 = (_QWORD *)v116[1];
              if ( v117 )
              {
                QString::~QString(v117 + 3);
                v118 = (_QWORD *)v117[1];
                if ( v118 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v118);
                v119 = (_QWORD *)v117[2];
                if ( v119 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v119);
              }
              v120 = (_QWORD *)v116[2];
              if ( v120 )
              {
                QString::~QString(v120 + 3);
                v121 = (_QWORD *)v120[1];
                if ( v121 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v121);
                v122 = (_QWORD *)v120[2];
                if ( v122 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v122);
              }
            }
          }
          v123 = (_QWORD *)v107[2];
          if ( v123 )
          {
            QString::~QString(v123 + 3);
            v124 = (_QWORD *)v123[1];
            if ( v124 )
            {
              QString::~QString(v124 + 3);
              v125 = (_QWORD *)v124[1];
              if ( v125 )
              {
                QString::~QString(v125 + 3);
                v126 = (_QWORD *)v125[1];
                if ( v126 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v126);
                v127 = (_QWORD *)v125[2];
                if ( v127 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v127);
              }
              v128 = (_QWORD *)v124[2];
              if ( v128 )
              {
                QString::~QString(v128 + 3);
                v129 = (_QWORD *)v128[1];
                if ( v129 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v129);
                v130 = (_QWORD *)v128[2];
                if ( v130 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v130);
              }
            }
            v131 = (_QWORD *)v123[2];
            if ( v131 )
            {
              QString::~QString(v131 + 3);
              v132 = (_QWORD *)v131[1];
              if ( v132 )
              {
                QString::~QString(v132 + 3);
                v133 = (_QWORD *)v132[1];
                if ( v133 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v133);
                v134 = (_QWORD *)v132[2];
                if ( v134 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v134);
              }
              v135 = (_QWORD *)v131[2];
              if ( v135 )
              {
                QString::~QString(v135 + 3);
                v136 = (_QWORD *)v135[1];
                if ( v136 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v136);
                v137 = (_QWORD *)v135[2];
                if ( v137 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v137);
              }
            }
          }
        }
      }
    }
    v138 = (_QWORD *)v3[2];
    if ( v138 )
    {
      QString::~QString(v138 + 3);
      v139 = (_QWORD *)v138[1];
      if ( v139 )
      {
        QString::~QString(v139 + 3);
        v140 = (_QWORD *)v139[1];
        if ( v140 )
        {
          QString::~QString(v140 + 3);
          v141 = (_QWORD *)v140[1];
          if ( v141 )
          {
            QString::~QString(v141 + 3);
            v142 = (_QWORD *)v141[1];
            if ( v142 )
            {
              QString::~QString(v142 + 3);
              v143 = v142[1];
              if ( v143 )
              {
                v276 = v142[1];
                QString::~QString((void *)(v143 + 24));
                v144 = v276;
                v145 = *(_QWORD **)(v276 + 8);
                if ( v145 )
                {
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v145);
                  v144 = v276;
                }
                v146 = *(_QWORD **)(v144 + 16);
                if ( v146 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v146);
              }
              v147 = (_QWORD *)v142[2];
              if ( v147 )
              {
                QString::~QString(v147 + 3);
                v148 = (_QWORD *)v147[1];
                if ( v148 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v148);
                v149 = (_QWORD *)v147[2];
                if ( v149 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v149);
              }
            }
            v150 = (_QWORD *)v141[2];
            if ( v150 )
            {
              QString::~QString(v150 + 3);
              v151 = (_QWORD *)v150[1];
              if ( v151 )
              {
                QString::~QString(v151 + 3);
                v152 = (_QWORD *)v151[1];
                if ( v152 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v152);
                v153 = (_QWORD *)v151[2];
                if ( v153 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v153);
              }
              v154 = (_QWORD *)v150[2];
              if ( v154 )
              {
                QString::~QString(v154 + 3);
                v155 = (_QWORD *)v154[1];
                if ( v155 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v155);
                v156 = (_QWORD *)v154[2];
                if ( v156 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v156);
              }
            }
          }
          v157 = (_QWORD *)v140[2];
          if ( v157 )
          {
            QString::~QString(v157 + 3);
            v158 = (_QWORD *)v157[1];
            if ( v158 )
            {
              QString::~QString(v158 + 3);
              v159 = (_QWORD *)v158[1];
              if ( v159 )
              {
                QString::~QString(v159 + 3);
                v160 = (_QWORD *)v159[1];
                if ( v160 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v160);
                v161 = (_QWORD *)v159[2];
                if ( v161 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v161);
              }
              v162 = (_QWORD *)v158[2];
              if ( v162 )
              {
                QString::~QString(v162 + 3);
                v163 = (_QWORD *)v162[1];
                if ( v163 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v163);
                v164 = (_QWORD *)v162[2];
                if ( v164 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v164);
              }
            }
            v165 = (_QWORD *)v157[2];
            if ( v165 )
            {
              QString::~QString(v165 + 3);
              v166 = (_QWORD *)v165[1];
              if ( v166 )
              {
                QString::~QString(v166 + 3);
                v167 = (_QWORD *)v166[1];
                if ( v167 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v167);
                v168 = (_QWORD *)v166[2];
                if ( v168 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v168);
              }
              v169 = (_QWORD *)v165[2];
              if ( v169 )
              {
                QString::~QString(v169 + 3);
                v170 = (_QWORD *)v169[1];
                if ( v170 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v170);
                v171 = (_QWORD *)v169[2];
                if ( v171 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v171);
              }
            }
          }
        }
        v172 = (_QWORD *)v139[2];
        if ( v172 )
        {
          QString::~QString(v172 + 3);
          v173 = (_QWORD *)v172[1];
          if ( v173 )
          {
            QString::~QString(v173 + 3);
            v174 = (_QWORD *)v173[1];
            if ( v174 )
            {
              QString::~QString(v174 + 3);
              v175 = (_QWORD *)v174[1];
              if ( v175 )
              {
                QString::~QString(v175 + 3);
                v176 = (_QWORD *)v175[1];
                if ( v176 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v176);
                v177 = (_QWORD *)v175[2];
                if ( v177 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v177);
              }
              v178 = (_QWORD *)v174[2];
              if ( v178 )
              {
                QString::~QString(v178 + 3);
                v179 = (_QWORD *)v178[1];
                if ( v179 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v179);
                v180 = (_QWORD *)v178[2];
                if ( v180 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v180);
              }
            }
            v181 = (_QWORD *)v173[2];
            if ( v181 )
            {
              QString::~QString(v181 + 3);
              v182 = (_QWORD *)v181[1];
              if ( v182 )
              {
                QString::~QString(v182 + 3);
                v183 = (_QWORD *)v182[1];
                if ( v183 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v183);
                v184 = (_QWORD *)v182[2];
                if ( v184 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v184);
              }
              v185 = (_QWORD *)v181[2];
              if ( v185 )
              {
                QString::~QString(v185 + 3);
                v186 = (_QWORD *)v185[1];
                if ( v186 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v186);
                v187 = (_QWORD *)v185[2];
                if ( v187 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v187);
              }
            }
          }
          v188 = (_QWORD *)v172[2];
          if ( v188 )
          {
            QString::~QString(v188 + 3);
            v189 = (_QWORD *)v188[1];
            if ( v189 )
            {
              QString::~QString(v189 + 3);
              v190 = (_QWORD *)v189[1];
              if ( v190 )
              {
                QString::~QString(v190 + 3);
                v191 = (_QWORD *)v190[1];
                if ( v191 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v191);
                v192 = (_QWORD *)v190[2];
                if ( v192 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v192);
              }
              v193 = (_QWORD *)v189[2];
              if ( v193 )
              {
                QString::~QString(v193 + 3);
                v194 = (_QWORD *)v193[1];
                if ( v194 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v194);
                v195 = (_QWORD *)v193[2];
                if ( v195 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v195);
              }
            }
            v196 = (_QWORD *)v188[2];
            if ( v196 )
            {
              QString::~QString(v196 + 3);
              v197 = (_QWORD *)v196[1];
              if ( v197 )
              {
                QString::~QString(v197 + 3);
                v198 = (_QWORD *)v197[1];
                if ( v198 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v198);
                v199 = (_QWORD *)v197[2];
                if ( v199 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v199);
              }
              v200 = (_QWORD *)v196[2];
              if ( v200 )
              {
                QString::~QString(v200 + 3);
                v201 = (_QWORD *)v200[1];
                if ( v201 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v201);
                v202 = (_QWORD *)v200[2];
                if ( v202 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v202);
              }
            }
          }
        }
      }
      v203 = (_QWORD *)v138[2];
      if ( v203 )
      {
        QString::~QString(v203 + 3);
        v204 = (_QWORD *)v203[1];
        if ( v204 )
        {
          QString::~QString(v204 + 3);
          v205 = (_QWORD *)v204[1];
          if ( v205 )
          {
            QString::~QString(v205 + 3);
            v206 = (_QWORD *)v205[1];
            if ( v206 )
            {
              QString::~QString(v206 + 3);
              v207 = (_QWORD *)v206[1];
              if ( v207 )
              {
                QString::~QString(v207 + 3);
                v208 = (_QWORD *)v207[1];
                if ( v208 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v208);
                v209 = (_QWORD *)v207[2];
                if ( v209 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v209);
              }
              v210 = (_QWORD *)v206[2];
              if ( v210 )
              {
                QString::~QString(v210 + 3);
                v211 = (_QWORD *)v210[1];
                if ( v211 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v211);
                v212 = (_QWORD *)v210[2];
                if ( v212 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v212);
              }
            }
            v213 = (_QWORD *)v205[2];
            if ( v213 )
            {
              QString::~QString(v213 + 3);
              v214 = (_QWORD *)v213[1];
              if ( v214 )
              {
                QString::~QString(v214 + 3);
                v215 = (_QWORD *)v214[1];
                if ( v215 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v215);
                v216 = (_QWORD *)v214[2];
                if ( v216 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v216);
              }
              v217 = (_QWORD *)v213[2];
              if ( v217 )
              {
                QString::~QString(v217 + 3);
                v218 = (_QWORD *)v217[1];
                if ( v218 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v218);
                v219 = (_QWORD *)v217[2];
                if ( v219 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v219);
              }
            }
          }
          v220 = (_QWORD *)v204[2];
          if ( v220 )
          {
            QString::~QString(v220 + 3);
            v221 = (_QWORD *)v220[1];
            if ( v221 )
            {
              QString::~QString(v221 + 3);
              v222 = (_QWORD *)v221[1];
              if ( v222 )
              {
                QString::~QString(v222 + 3);
                v223 = (_QWORD *)v222[1];
                if ( v223 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v223);
                v224 = (_QWORD *)v222[2];
                if ( v224 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v224);
              }
              v225 = (_QWORD *)v221[2];
              if ( v225 )
              {
                QString::~QString(v225 + 3);
                v226 = (_QWORD *)v225[1];
                if ( v226 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v226);
                v227 = (_QWORD *)v225[2];
                if ( v227 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v227);
              }
            }
            v228 = (_QWORD *)v220[2];
            if ( v228 )
            {
              QString::~QString(v228 + 3);
              v229 = (_QWORD *)v228[1];
              if ( v229 )
              {
                QString::~QString(v229 + 3);
                v230 = (_QWORD *)v229[1];
                if ( v230 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v230);
                v231 = (_QWORD *)v229[2];
                if ( v231 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v231);
              }
              v232 = (_QWORD *)v228[2];
              if ( v232 )
              {
                QString::~QString(v232 + 3);
                v233 = (_QWORD *)v232[1];
                if ( v233 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v233);
                v234 = (_QWORD *)v232[2];
                if ( v234 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v234);
              }
            }
          }
        }
        v235 = (_QWORD *)v203[2];
        if ( v235 )
        {
          QString::~QString(v235 + 3);
          v236 = (_QWORD *)v235[1];
          if ( v236 )
          {
            QString::~QString(v236 + 3);
            v237 = (_QWORD *)v236[1];
            if ( v237 )
            {
              QString::~QString(v237 + 3);
              v238 = (_QWORD *)v237[1];
              if ( v238 )
              {
                QString::~QString(v238 + 3);
                v239 = (_QWORD *)v238[1];
                if ( v239 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v239);
                v240 = (_QWORD *)v238[2];
                if ( v240 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v240);
              }
              v241 = (_QWORD *)v237[2];
              if ( v241 )
              {
                QString::~QString(v241 + 3);
                v242 = (_QWORD *)v241[1];
                if ( v242 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v242);
                v243 = (_QWORD *)v241[2];
                if ( v243 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v243);
              }
            }
            v244 = (_QWORD *)v236[2];
            if ( v244 )
            {
              QString::~QString(v244 + 3);
              v245 = (_QWORD *)v244[1];
              if ( v245 )
              {
                QString::~QString(v245 + 3);
                v246 = (_QWORD *)v245[1];
                if ( v246 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v246);
                v247 = (_QWORD *)v245[2];
                if ( v247 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v247);
              }
              v248 = (_QWORD *)v244[2];
              if ( v248 )
              {
                QString::~QString(v248 + 3);
                v249 = (_QWORD *)v248[1];
                if ( v249 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v249);
                v250 = (_QWORD *)v248[2];
                if ( v250 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v250);
              }
            }
          }
          v251 = (_QWORD *)v235[2];
          if ( v251 )
          {
            QString::~QString(v251 + 3);
            v252 = (_QWORD *)v251[1];
            if ( v252 )
            {
              QString::~QString(v252 + 3);
              v253 = (_QWORD *)v252[1];
              if ( v253 )
              {
                QString::~QString(v253 + 3);
                v254 = (_QWORD *)v253[1];
                if ( v254 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v254);
                v255 = (_QWORD *)v253[2];
                if ( v255 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v255);
              }
              v256 = (_QWORD *)v252[2];
              if ( v256 )
              {
                QString::~QString(v256 + 3);
                v257 = (_QWORD *)v256[1];
                if ( v257 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v257);
                v258 = (_QWORD *)v256[2];
                if ( v258 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v258);
              }
            }
            v259 = (_QWORD *)v251[2];
            if ( v259 )
            {
              QString::~QString(v259 + 3);
              v260 = (_QWORD *)v259[1];
              if ( v260 )
              {
                QString::~QString(v260 + 3);
                v261 = (_QWORD *)v260[1];
                if ( v261 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v261);
                v262 = (_QWORD *)v260[2];
                if ( v262 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v262);
              }
              v263 = (_QWORD *)v259[2];
              if ( v263 )
              {
                QString::~QString(v263 + 3);
                v264 = (_QWORD *)v263[1];
                if ( v264 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v264);
                v265 = (_QWORD *)v263[2];
                if ( v265 )
                  QMapNode<QString,dynamicTunnel *>::destroySubTree(v265);
              }
            }
          }
        }
      }
    }
    a2 = *((QMapNodeBase **)this + 2);
    QMapDataBase::freeTree(this, a2, 8);
  }
  return QMapDataBase::freeData(this, a2);
}
