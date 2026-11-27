// 008c1628 FUN_008c1628 size=1135

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008c1628(void)

{
  undefined1 *puVar1;
  char cVar2;
  uint **ppuVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  int extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 extraout_ECX_15;
  undefined4 extraout_ECX_16;
  undefined4 extraout_ECX_17;
  undefined4 extraout_ECX_18;
  int extraout_ECX_19;
  undefined4 extraout_ECX_20;
  undefined4 extraout_ECX_21;
  undefined4 extraout_ECX_22;
  undefined4 extraout_ECX_23;
  undefined4 extraout_ECX_24;
  undefined4 extraout_ECX_25;
  undefined4 extraout_ECX_26;
  undefined4 extraout_ECX_27;
  undefined4 extraout_ECX_28;
  undefined4 extraout_ECX_29;
  undefined4 extraout_ECX_30;
  undefined4 extraout_ECX_31;
  undefined4 extraout_ECX_32;
  int iVar6;
  int extraout_EDX;
  uint extraout_EDX_00;
  uint *extraout_EDX_01;
  uint *puVar7;
  int extraout_EDX_02;
  uint extraout_EDX_03;
  int extraout_EDX_04;
  int extraout_EDX_05;
  int extraout_EDX_06;
  uint extraout_EDX_07;
  undefined4 extraout_EDX_08;
  undefined4 extraout_EDX_09;
  undefined4 extraout_EDX_10;
  undefined4 extraout_EDX_11;
  undefined4 uVar8;
  undefined4 *in_FS_OFFSET;
  bool bVar9;
  float10 in_ST0;
  float10 fVar10;
  float10 in_ST1;
  float fVar11;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  uint *local_14;
  uint *local_10;
  uint *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  uVar5 = 0;
  local_8 = 0;
  local_c = (uint *)0x0;
  local_10 = (uint *)0x0;
  local_14 = (uint *)0x0;
  puStack_1c = &LAB_008c1a97;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (DAT_0092d334 < 0x447) {
    uVar4 = DAT_0092d344;
    puVar1 = (undefined1 *)((int)register0x00000010 + -4);
    if (0x50 < DAT_0092d344) {
      uVar4 = thunk_FUN_00802898(DAT_0092d344);
      uVar5 = extraout_ECX;
      puVar1 = puStack_18;
    }
    puStack_18 = puVar1;
    if ((*(float *)(*(int *)((&DAT_0092d19c)[uVar4] + 0x44) + 0x18) < _DAT_008c1aa4) &&
       (cVar2 = FUN_008c15e4(), uVar5 = extraout_ECX_00, cVar2 != '\0')) {
      uVar4 = DAT_0092d338;
      if (0x50 < DAT_0092d338) {
        uVar4 = thunk_FUN_00802898(DAT_0092d338);
      }
      FUN_008777fc(*(int *)((&DAT_0092d19c)[uVar4] + 0x90),*(undefined4 *)(DAT_008c87b4 + 0x32c));
      ppuVar3 = &local_c;
      iVar6 = DAT_0092d334 + 1;
      if (SCARRY4(DAT_0092d334,1)) {
        ppuVar3 = (uint **)thunk_FUN_00802898((uint)ppuVar3);
        iVar6 = extraout_EDX;
      }
      uVar4 = iVar6 - 1;
      if ((DAT_0092d378 == 0) || (iVar6 = DAT_0092d378, *(uint *)(DAT_0092d378 + -4) <= uVar4)) {
        ppuVar3 = (uint **)thunk_FUN_00802898((uint)ppuVar3);
        iVar6 = extraout_ECX_01;
        uVar4 = extraout_EDX_00;
      }
      FUN_00804b1c((int *)ppuVar3,
                   CONCAT31((int3)(uVar4 + 1 >> 8),*(undefined1 *)(iVar6 + -1 + uVar4 + 1)));
      uVar4 = DAT_0092d338;
      puVar7 = local_c;
      if (0x50 < DAT_0092d338) {
        uVar4 = thunk_FUN_00802898(DAT_0092d338);
        puVar7 = extraout_EDX_01;
      }
      FUN_0087783c(*(int *)((&DAT_0092d19c)[uVar4] + 0x90),puVar7);
      uVar4 = DAT_0092d338;
      if (0x50 < DAT_0092d338) {
        uVar4 = thunk_FUN_00802898(DAT_0092d338);
      }
      (&DAT_0092d2e0)[uVar4] = 1;
      uVar4 = DAT_0092d338;
      if (0x50 < DAT_0092d338) {
        uVar4 = thunk_FUN_00802898(DAT_0092d338);
      }
      (**(code **)(*(int *)(&DAT_0092d19c)[uVar4] + 0x3c))((int *)(&DAT_0092d19c)[uVar4],1);
      if (DAT_0092d334 == 0) {
        iVar6 = 0x44228000;
        uVar4 = DAT_0092d338;
        uVar5 = extraout_ECX_02;
        if (0x50 < DAT_0092d338) {
          uVar4 = thunk_FUN_00802898(DAT_0092d338);
          uVar5 = extraout_ECX_03;
        }
        FUN_0086cdb8(*(int **)((&DAT_0092d19c)[uVar4] + 0x44),0,uVar5,iVar6);
        uVar5 = extraout_ECX_04;
      }
      else {
        ppuVar3 = &local_10;
        iVar6 = DAT_0092d334 + 1;
        fVar10 = in_ST0;
        if (SCARRY4(DAT_0092d334,1)) {
          ppuVar3 = (uint **)thunk_FUN_00802898((uint)ppuVar3);
          iVar6 = extraout_EDX_02;
          fVar10 = in_ST0;
        }
        in_ST0 = in_ST1;
        uVar4 = iVar6 - 1;
        if ((DAT_0092d378 == 0) || (iVar6 = DAT_0092d378, *(uint *)(DAT_0092d378 + -4) <= uVar4)) {
          ppuVar3 = (uint **)thunk_FUN_00802898((uint)ppuVar3);
          iVar6 = extraout_ECX_05;
          uVar4 = extraout_EDX_03;
        }
        FUN_00804b1c((int *)ppuVar3,
                     CONCAT31((int3)(uVar4 + 1 >> 8),*(undefined1 *)(iVar6 + -1 + uVar4 + 1)));
        FUN_008c12c4(local_10);
        uVar4 = DAT_0092d344;
        uVar5 = extraout_ECX_06;
        if (0x50 < DAT_0092d344) {
          uVar4 = thunk_FUN_00802898(DAT_0092d344);
          uVar5 = extraout_ECX_07;
        }
        fVar11 = (float)((float10)*(float *)(*(int *)((&DAT_0092d19c)[uVar4] + 0x44) + 0x18) +
                         (float10)_DAT_0092d33c + fVar10);
        uVar4 = DAT_0092d338;
        if (0x50 < DAT_0092d338) {
          uVar4 = thunk_FUN_00802898(DAT_0092d338);
          uVar5 = extraout_ECX_08;
        }
        FUN_0086cdb8(*(int **)((&DAT_0092d19c)[uVar4] + 0x44),0,uVar5,(int)fVar11);
        uVar5 = extraout_ECX_09;
      }
      iVar6 = 0x43c80000;
      uVar4 = DAT_0092d338;
      if (0x50 < DAT_0092d338) {
        uVar4 = thunk_FUN_00802898(DAT_0092d338);
        uVar5 = extraout_ECX_10;
      }
      FUN_0086cdb8(*(int **)((&DAT_0092d19c)[uVar4] + 0x44),1,uVar5,iVar6);
      uVar4 = DAT_0092d334 + 1;
      uVar5 = extraout_ECX_11;
      if (SCARRY4(DAT_0092d334,1)) {
        uVar4 = thunk_FUN_00802898(uVar4);
        uVar5 = extraout_ECX_12;
      }
      uVar4 = uVar4 - 1;
      if ((DAT_0092d378 == 0) || (iVar6 = DAT_0092d378, *(uint *)(DAT_0092d378 + -4) <= uVar4)) {
        uVar4 = thunk_FUN_00802898(uVar4);
        uVar5 = extraout_ECX_13;
        iVar6 = extraout_EDX_04;
      }
      if (*(char *)(iVar6 + uVar4) == 'b') {
        iVar6 = 0x43c88000;
        uVar4 = DAT_0092d338;
        if (0x50 < DAT_0092d338) {
          uVar4 = thunk_FUN_00802898(DAT_0092d338);
          uVar5 = extraout_ECX_14;
        }
        FUN_0086cdb8(*(int **)((&DAT_0092d19c)[uVar4] + 0x44),1,uVar5,iVar6);
        uVar5 = extraout_ECX_15;
      }
      uVar4 = DAT_0092d334 + 1;
      if (SCARRY4(DAT_0092d334,1)) {
        uVar4 = thunk_FUN_00802898(uVar4);
        uVar5 = extraout_ECX_16;
      }
      uVar4 = uVar4 - 1;
      if ((DAT_0092d378 == 0) || (iVar6 = DAT_0092d378, *(uint *)(DAT_0092d378 + -4) <= uVar4)) {
        uVar4 = thunk_FUN_00802898(uVar4);
        uVar5 = extraout_ECX_17;
        iVar6 = extraout_EDX_05;
      }
      if (*(char *)(iVar6 + uVar4) == 'd') {
        iVar6 = 0x43c80000;
        uVar4 = DAT_0092d338;
        if (0x50 < DAT_0092d338) {
          uVar4 = thunk_FUN_00802898(DAT_0092d338);
          uVar5 = extraout_ECX_18;
        }
        FUN_0086cdb8(*(int **)((&DAT_0092d19c)[uVar4] + 0x44),1,uVar5,iVar6);
      }
      ppuVar3 = &local_14;
      iVar6 = DAT_0092d334 + 1;
      if (SCARRY4(DAT_0092d334,1)) {
        ppuVar3 = (uint **)thunk_FUN_00802898((uint)ppuVar3);
        iVar6 = extraout_EDX_06;
      }
      uVar4 = iVar6 - 1;
      if ((DAT_0092d378 == 0) || (iVar6 = DAT_0092d378, *(uint *)(DAT_0092d378 + -4) <= uVar4)) {
        ppuVar3 = (uint **)thunk_FUN_00802898((uint)ppuVar3);
        iVar6 = extraout_ECX_19;
        uVar4 = extraout_EDX_07;
      }
      FUN_00804b1c((int *)ppuVar3,
                   CONCAT31((int3)(uVar4 + 1 >> 8),*(undefined1 *)(iVar6 + -1 + uVar4 + 1)));
      FUN_008c1384(local_14);
      _DAT_0092d33c = (double)in_ST0;
      fVar11 = (float)(_DAT_008c1aa8 * (float10)_DAT_0092d348);
      uVar4 = DAT_0092d338;
      uVar5 = extraout_ECX_20;
      uVar8 = extraout_EDX_08;
      if (0x50 < DAT_0092d338) {
        uVar4 = thunk_FUN_00802898(DAT_0092d338);
        uVar5 = extraout_ECX_21;
        uVar8 = extraout_EDX_09;
      }
      FUN_00888cbc((int *)(&DAT_0092d19c)[uVar4],uVar8,uVar5,fVar11);
      fVar11 = (float)(_DAT_008c1aa8 * (float10)_DAT_0092d350);
      uVar4 = DAT_0092d338;
      uVar5 = extraout_ECX_22;
      uVar8 = extraout_EDX_10;
      if (0x50 < DAT_0092d338) {
        uVar4 = thunk_FUN_00802898(DAT_0092d338);
        uVar5 = extraout_ECX_23;
        uVar8 = extraout_EDX_11;
      }
      FUN_00888ce4((int *)(&DAT_0092d19c)[uVar4],uVar8,uVar5,fVar11);
      DAT_0092d344 = DAT_0092d338;
      bVar9 = SCARRY4(DAT_0092d334,1);
      DAT_0092d334 = DAT_0092d334 + 1;
      uVar5 = extraout_ECX_24;
      if (bVar9) {
        thunk_FUN_00802898(DAT_0092d338);
        uVar5 = extraout_ECX_25;
      }
    }
  }
  else {
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    if (DAT_0092d334 == 0x447) {
      uVar4 = DAT_0092d344;
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      if (0x50 < DAT_0092d344) {
        puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
        uVar4 = thunk_FUN_00802898(DAT_0092d344);
        uVar5 = extraout_ECX_26;
      }
      if (*(float *)(*(int *)((&DAT_0092d19c)[uVar4] + 0x44) + 0x18) < _DAT_008c1ab4) {
        DAT_0092d334 = 0;
      }
    }
  }
  local_8 = 0;
  do {
    uVar4 = local_8;
    if (0x50 < local_8) {
      uVar4 = thunk_FUN_00802898(local_8);
      uVar5 = extraout_ECX_27;
    }
    if ((&DAT_0092d2e0)[uVar4] != '\0') {
      fVar10 = (float10)_DAT_008c8a44 * (float10)_DAT_008c1ab4;
      uVar4 = local_8;
      if (0x50 < local_8) {
        uVar4 = thunk_FUN_00802898(local_8);
        uVar5 = extraout_ECX_28;
      }
      fVar11 = (float)((float10)*(float *)(*(int *)((&DAT_0092d19c)[uVar4] + 0x44) + 0x18) - fVar10)
      ;
      uVar4 = local_8;
      if (0x50 < local_8) {
        uVar4 = thunk_FUN_00802898(local_8);
        uVar5 = extraout_ECX_29;
      }
      FUN_0086cdb8(*(int **)((&DAT_0092d19c)[uVar4] + 0x44),0,uVar5,(int)fVar11);
      uVar4 = local_8;
      uVar5 = extraout_ECX_30;
      if (0x50 < local_8) {
        uVar4 = thunk_FUN_00802898(local_8);
        uVar5 = extraout_ECX_31;
      }
      if (*(float *)(*(int *)((&DAT_0092d19c)[uVar4] + 0x44) + 0x18) < _DAT_008c1ab8) {
        uVar4 = local_8;
        if (0x50 < local_8) {
          uVar4 = thunk_FUN_00802898(local_8);
        }
        (&DAT_0092d2e0)[uVar4] = 0;
        uVar4 = local_8;
        if (0x50 < local_8) {
          uVar4 = thunk_FUN_00802898(local_8);
        }
        (**(code **)(*(int *)(&DAT_0092d19c)[uVar4] + 0x3c))((int *)(&DAT_0092d19c)[uVar4],0);
        uVar5 = extraout_ECX_32;
      }
    }
    local_8 = local_8 + 1;
  } while (local_8 != 0x51);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_008c1a9e;
  puStack_1c = (undefined1 *)0x8c1a96;
  FUN_00804958((int *)&local_14,3);
  return;
}

