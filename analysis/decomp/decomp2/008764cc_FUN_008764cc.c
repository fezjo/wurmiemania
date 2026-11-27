// 008764cc FUN_008764cc size=645

void FUN_008764cc(int *param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined3 uVar3;
  undefined4 extraout_EDX_01;
  int *piVar4;
  undefined4 *puVar5;
  float *pfVar6;
  int **ppiVar7;
  byte bVar8;
  float afStackY_183c [8];
  int aiStackY_181c [8];
  float afStackY_17fc [501];
  int aiStackY_1028 [8];
  float afStackY_1008 [1001];
  int *piStackY_64;
  float afStack_5c [7];
  int iStack_40;
  int aiStack_3c [7];
  float fStack_20;
  float afStack_1c [4];
  
  bVar8 = 0;
  if (*(char *)((int)param_1 + 0x22) == '\0') {
    iVar2 = (**(code **)(*(int *)param_1[9] + 0x24))();
    if (iVar2 == 0xde1) {
      FUN_0086eadc(param_2[0x17],CONCAT31((int3)((uint)extraout_EDX >> 8),0x13));
      iVar2 = (**(code **)(*param_1 + 0x14))();
      piStackY_64 = (int *)0x876510;
      FUN_0086ed9c(param_2[0x17],0,0xde1,iVar2);
    }
    else {
      iVar2 = (**(code **)(*(int *)param_1[9] + 0x24))();
      uVar3 = (undefined3)((uint)extraout_EDX_00 >> 8);
      if (iVar2 == 0x84f5) {
        FUN_0086eadc(param_2[0x17],CONCAT31(uVar3,0x15));
        iVar2 = (**(code **)(*param_1 + 0x14))();
        piStackY_64 = (int *)0x876545;
        FUN_0086ed9c(param_2[0x17],0,0x84f5,iVar2);
      }
      else if (*PTR_DAT_008c4054 != '\0') {
        FUN_0086eadc(param_2[0x17],CONCAT31(uVar3,0x14));
        iVar2 = (**(code **)(*param_1 + 0x14))();
        piStackY_64 = (int *)0x876579;
        FUN_0086ed9c(param_2[0x17],0,0x8513,iVar2);
        piStackY_64 = (int *)0x876583;
        glMatrixMode();
        cVar1 = (char)param_1[0xd];
        if ((byte)(cVar1 - 4U) < 2) {
          puVar5 = (undefined4 *)param_2[0xe];
          pfVar6 = afStack_5c + -1;
          for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
            *pfVar6 = (float)*puVar5;
            puVar5 = puVar5 + (uint)bVar8 * -2 + 1;
            pfVar6 = pfVar6 + (uint)bVar8 * -2 + 1;
          }
          piStackY_64 = (int *)0x8765b0;
          FUN_00861300(afStack_5c + -1);
          if (*PTR_DAT_008c4094 == '\0') {
            piStackY_64 = (int *)0x8765d0;
            FUN_00861360((int)(afStack_5c + -1));
            piStackY_64 = (int *)(afStack_5c + -1);
            glLoadMatrixf();
          }
          else {
            piStackY_64 = (int *)(afStack_5c + -1);
            (**(code **)PTR_DAT_008c409c)();
          }
        }
        else if (cVar1 == '\x06') {
          if (0 < *(int *)(*(int *)(*param_2 + 0x40) + 0xc)) {
            piStackY_64 = (int *)0x8765f3;
            iVar2 = FUN_00868d20(*(int *)(*param_2 + 0x40),0);
            piStackY_64 = (int *)0x8765fa;
            FUN_0087d230(iVar2,afStack_5c + -1);
            piStackY_64 = (int *)0x876601;
            FUN_00861300(afStack_5c + -1);
            if (*PTR_DAT_008c4094 == '\0') {
              piStackY_64 = (int *)0x87661e;
              FUN_00861360((int)(afStack_5c + -1));
              piStackY_64 = (int *)(afStack_5c + -1);
              glLoadMatrixf();
            }
            else {
              piStackY_64 = (int *)(afStack_5c + -1);
              (**(code **)PTR_DAT_008c409c)();
            }
            puVar5 = (undefined4 *)param_2[0xe];
            ppiVar7 = &piStackY_64;
            for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
              *ppiVar7 = (int *)*puVar5;
              puVar5 = puVar5 + (uint)bVar8 * -2 + 1;
              ppiVar7 = ppiVar7 + (uint)bVar8 * -2 + 1;
            }
            FUN_00861300((float *)&piStackY_64);
            FUN_00861360((int)&piStackY_64);
            glMultMatrixf();
          }
        }
        else if (cVar1 == '\a') {
          piStackY_64 = (int *)0x87665a;
          FUN_0085fe7c((float *)(param_2 + 10),(float *)(param_2 + 6),&fStack_20);
          piStackY_64 = param_2;
          afStack_5c[(uint)bVar8 * -2] = afStack_1c[(uint)bVar8 * -2];
          afStack_5c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
               afStack_1c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
          (afStack_5c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
               (afStack_1c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
          piVar4 = piStackY_64;
          pfVar6 = (float *)(piStackY_64 + 6);
          piStackY_64 = (int *)0x876674;
          FUN_008604d4(pfVar6,&fStack_20);
          piStackY_64 = piVar4;
          afStack_5c[3] = fStack_20;
          afStack_5c[(uint)bVar8 * -2 + 4] = afStack_1c[(uint)bVar8 * -2];
          afStack_5c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 5] =
               afStack_1c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
          (afStack_5c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 5)[(uint)bVar8 * -2 + 1] =
               (afStack_1c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
          piVar4 = piStackY_64 + (uint)bVar8 * -2 + 0xb;
          iStack_40 = piStackY_64[10];
          aiStack_3c[(uint)bVar8 * -2] = *piVar4;
          aiStack_3c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] = piVar4[(uint)bVar8 * -2 + 1];
          (aiStack_3c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
               (piVar4 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
          piVar4 = (int *)(PTR_DAT_008c3eb0 + (uint)bVar8 * -8 + 4);
          aiStack_3c[3] = *(int *)PTR_DAT_008c3eb0;
          aiStack_3c[(uint)bVar8 * -2 + 4] = *piVar4;
          aiStack_3c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 5] = piVar4[(uint)bVar8 * -2 + 1];
          (aiStack_3c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 5)[(uint)bVar8 * -2 + 1] =
               (piVar4 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1];
          piVar4 = piStackY_64;
          if (*PTR_DAT_008c4094 == '\0') {
            piStackY_64 = (int *)0x8766bd;
            FUN_00861360((int)(afStack_5c + -1));
            piStackY_64 = (int *)(afStack_5c + -1);
            glLoadMatrixf();
          }
          else {
            piStackY_64 = (int *)(afStack_5c + -1);
            (**(code **)PTR_DAT_008c409c)();
          }
          puVar5 = (undefined4 *)piVar4[0xe];
          ppiVar7 = &piStackY_64;
          for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
            *ppiVar7 = (int *)*puVar5;
            puVar5 = puVar5 + (uint)bVar8 * -2 + 1;
            ppiVar7 = ppiVar7 + (uint)bVar8 * -2 + 1;
          }
          FUN_00861300((float *)&piStackY_64);
          FUN_00861360((int)&piStackY_64);
          glMultMatrixf();
        }
        piStackY_64 = (int *)0x1700;
        glMatrixMode();
      }
    }
    piStackY_64 = (int *)0x2200;
    glTexEnvi();
    FUN_008742ac(param_1[0x17]);
    glTexEnvfv();
    FUN_00876210((int)param_1);
    FUN_0086b9fc();
  }
  else {
    FUN_0086eb18(param_2[0x17],CONCAT31((int3)((uint)param_2 >> 8),0x13));
    FUN_0086eb18(param_2[0x17],CONCAT31((int3)((uint)extraout_EDX_01 >> 8),0x15));
    FUN_0086b9fc();
  }
  return;
}

