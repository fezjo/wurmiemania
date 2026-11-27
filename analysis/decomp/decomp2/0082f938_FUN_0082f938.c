// 0082f938 FUN_0082f938 size=1392

void FUN_0082f938(uint *param_1,byte param_2,ushort param_3)

{
  LONG nNumerator;
  char cVar1;
  byte bVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  LPCSTR pCVar6;
  int *piVar7;
  HDC pHVar8;
  int iVar9;
  HICON pHVar10;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  uint uVar11;
  LONG LVar12;
  undefined **ppuVar13;
  int *in_FS_OFFSET;
  bool bVar14;
  tagRECT *ptVar15;
  int iVar16;
  undefined1 *puStack_8c;
  undefined1 *puStack_88;
  undefined1 *puStack_84;
  uint *local_74;
  uint *local_70;
  uint *local_6c;
  undefined *local_68;
  tagRECT local_64;
  int *local_54;
  undefined **local_50;
  int *local_4c;
  int *local_48;
  byte local_42;
  byte local_41;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  tagSIZE local_18;
  int *local_10;
  ushort local_b;
  byte local_9;
  undefined4 local_8;
  
  puStack_84 = (undefined1 *)((int)register0x00000010 + -4);
  local_74 = (uint *)0x0;
  local_70 = (uint *)0x0;
  local_6c = (uint *)0x0;
  local_68 = (undefined *)0x0;
  puStack_88 = &LAB_0082fea8;
  puStack_8c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_8c;
  local_b = param_3;
  local_9 = param_2;
  local_8 = param_1;
  local_10 = FUN_0082f460((int *)PTR_PTR_0082f2e8,'\x01',*(int **)PTR_DAT_008c3eb8);
  (**(code **)(*local_10 + 0x70))(local_10,*(undefined1 *)(*(int *)PTR_DAT_008c3eb8 + 0x34));
  FUN_00853608((int)local_10,'\x03');
  iVar3 = FUN_008538c0((int)local_10);
  FUN_00825c08(iVar3);
  *(undefined1 *)((int)local_10 + 0x22d) = 1;
  local_10[0x77] = (int)local_10;
  local_10[0x76] = (int)&LAB_0082f4f0;
  piVar4 = (int *)FUN_008538c0((int)local_10);
  FUN_0082f294(piVar4,&local_18);
  LVar12 = local_18.cx;
  local_1c = MulDiv(8,local_18.cx,4);
  nNumerator = local_18.cy;
  local_20 = MulDiv(8,local_18.cy,8);
  local_24 = MulDiv(10,LVar12,4);
  local_28 = MulDiv(10,nNumerator,8);
  local_2c = MulDiv(0x32,LVar12,4);
  uVar11 = 0;
  piVar4 = &DAT_008c5a74;
  local_50 = &PTR_PTR_008c285c;
  do {
    bVar14 = (byte)uVar11 < 0xf;
    if ((byte)uVar11 < 0x10) {
      bVar14 = (*(byte *)((int)&local_b + ((int)(uVar11 & 0x7f) >> 3)) >> (uVar11 & 7) & 1) != 0;
    }
    if (bVar14) {
      if (*piVar4 == 0) {
        FUN_00817c74(0,0,0,&local_64.left,0);
        uVar5 = FUN_0083c3c0((int)local_10);
        uVar5 = uVar5 | 0x420;
        ptVar15 = &local_64;
        iVar3 = -1;
        FUN_00806798((undefined4 *)*local_50,(int *)&local_68);
        pCVar6 = FUN_00804df4(local_68);
        piVar7 = (int *)FUN_008538c0((int)local_10);
        pHVar8 = (HDC)FUN_00825ce8(piVar7);
        DrawTextA(pHVar8,pCVar6,iVar3,ptVar15,uVar5);
        *piVar4 = (local_64.right - local_64.left) + 8;
      }
      if (local_2c < *piVar4) {
        local_2c = *piVar4;
      }
    }
    uVar11 = uVar11 + 1;
    local_50 = local_50 + 1;
    piVar4 = piVar4 + 1;
  } while ((char)uVar11 != '\v');
  local_30 = MulDiv(0xe,local_18.cy,8);
  local_34 = MulDiv(4,local_18.cx,4);
  iVar16 = 0;
  uVar11 = FUN_008571fc();
  iVar3 = (int)uVar11 >> 1;
  if (iVar3 < 0) {
    iVar3 = iVar3 + (uint)((uVar11 & 1) != 0);
  }
  SetRect(&local_64,0,0,iVar3,iVar16);
  uVar11 = FUN_0083c3c0((int)local_10);
  uVar11 = uVar11 | 0x450;
  ptVar15 = &local_64;
  iVar3 = FUN_00804bf4((int)local_8);
  iVar3 = iVar3 + 1;
  pCVar6 = FUN_00804df4((undefined *)local_8);
  piVar4 = (int *)FUN_008538c0((int)local_10);
  pHVar8 = (HDC)FUN_00825ce8(piVar4);
  DrawTextA(pHVar8,pCVar6,iVar3,ptVar15,uVar11);
  pCVar6 = *(LPCSTR *)(&DAT_008c281c + (uint)local_9 * 4);
  local_38 = local_64.bottom;
  LVar12 = local_64.right;
  if ((pCVar6 != (LPCSTR)0x0) && (LVar12 = local_64.right + local_24 + 0x20, local_64.bottom < 0x20)
     ) {
    local_38 = 0x20;
  }
  iVar3 = 0;
  uVar11 = 0;
  do {
    bVar14 = (byte)uVar11 < 0xf;
    if ((byte)uVar11 < 0x10) {
      bVar14 = (*(byte *)((int)&local_b + ((int)(uVar11 & 0x7f) >> 3)) >> (uVar11 & 7) & 1) != 0;
    }
    if (bVar14) {
      iVar3 = iVar3 + 1;
    }
    uVar11 = uVar11 + 1;
  } while ((char)uVar11 != '\v');
  iVar16 = 0;
  if (iVar3 != 0) {
    iVar16 = local_2c * iVar3 + (iVar3 + -1) * local_34;
  }
  iVar3 = FUN_0082c220(LVar12,iVar16);
  FUN_00852c28(local_10,iVar3 + local_1c * 2);
  FUN_00852c58(local_10,local_38 + local_30 + local_28 + local_20 * 2);
  uVar11 = FUN_008571fc();
  iVar3 = (int)uVar11 >> 1;
  if (iVar3 < 0) {
    iVar3 = iVar3 + (uint)((uVar11 & 1) != 0);
  }
  iVar9 = local_10[0x12] >> 1;
  if (iVar9 < 0) {
    iVar9 = iVar9 + (uint)((local_10[0x12] & 1U) != 0);
  }
  FUN_0083982c(local_10,iVar3 - iVar9);
  uVar11 = FUN_008571f0();
  iVar3 = (int)uVar11 >> 1;
  if (iVar3 < 0) {
    iVar3 = iVar3 + (uint)((uVar11 & 1) != 0);
  }
  iVar9 = local_10[0x13] >> 1;
  if (iVar9 < 0) {
    iVar9 = iVar9 + (uint)((local_10[0x13] & 1U) != 0);
  }
  FUN_00839850(local_10,iVar3 - iVar9);
  if (local_9 == 4) {
    FUN_00859248(*(int *)PTR_DAT_008c3eb8,(int *)&local_70);
    FUN_0083a0dc((int)local_10,local_70);
  }
  else {
    FUN_00806798((undefined4 *)(&PTR_PTR_008c2808)[local_9],(int *)&local_6c);
    FUN_0083a0dc((int)local_10,local_6c);
  }
  if (pCVar6 != (LPCSTR)0x0) {
    local_48 = FUN_00830860((int *)PTR_PTR_008301c8,'\x01',local_10);
    (**(code **)(*local_48 + 0x18))(local_48,"Image");
    (**(code **)(*local_48 + 0x68))(local_48,local_10);
    pHVar10 = LoadIconA((HINSTANCE)0x0,pCVar6);
    piVar4 = (int *)FUN_00827c50((int *)local_48[0x5a]);
    FUN_0082bb84(piVar4,pHVar10);
    (**(code **)(*local_48 + 0x84))(local_48,local_1c,local_20,0x20,0x20);
  }
  piVar4 = FUN_00833438((int *)PTR_PTR_00832484,'\x01',local_10);
  local_10[0xbe] = (int)piVar4;
  (**(code **)(*piVar4 + 0x18))(piVar4,"Message");
  (**(code **)(*piVar4 + 0x68))(piVar4,local_10);
  FUN_00833910(piVar4,CONCAT31((int3)((uint)extraout_EDX >> 8),1),extraout_ECX);
  FUN_0083a0dc((int)piVar4,local_8);
  FUN_00839a7c(piVar4,&local_64.left);
  (**(code **)(*piVar4 + 0x70))(piVar4,*(undefined1 *)((int)local_10 + 0x5f));
  local_40 = (LVar12 - local_64.right) + local_1c;
  cVar1 = FUN_00803d80(piVar4,extraout_EDX_00,extraout_ECX_00);
  if (cVar1 != '\0') {
    iVar3 = FUN_00839ac0(local_10);
    local_40 = (iVar3 - local_40) - piVar4[0x12];
  }
  (**(code **)(*piVar4 + 0x84))(piVar4,local_40,local_20,local_64.bottom,local_64.right);
  if ((local_b & 4) == 0) {
    if ((local_b & 1) == 0) {
      local_41 = 5;
    }
    else {
      local_41 = 0;
    }
  }
  else {
    local_41 = 2;
  }
  if ((local_b & 8) == 0) {
    if ((local_b & 2) == 0) {
      local_42 = 2;
    }
    else {
      local_42 = 1;
    }
  }
  else {
    local_42 = 3;
  }
  iVar3 = FUN_00839ac0(local_10);
  local_3c = iVar3 - iVar16 >> 1;
  if (local_3c < 0) {
    local_3c = local_3c + (uint)((iVar3 - iVar16 & 1U) != 0);
  }
  uVar11 = 0;
  local_50 = &PTR_DAT_008c2830;
  ppuVar13 = &PTR_PTR_008c285c;
  local_54 = &DAT_008c2888;
  iVar3 = local_64.bottom;
  do {
    bVar2 = (byte)uVar11;
    bVar14 = bVar2 < 0xf;
    if (bVar2 < 0x10) {
      bVar14 = (*(byte *)((int)&local_b + ((int)(uVar11 & 0x7f) >> 3)) >> (uVar11 & 7) & 1) != 0;
    }
    if (bVar14) {
      local_4c = FUN_00833d14((int *)PTR_PTR_00832d68,'\x01',local_10);
      (**(code **)(*local_4c + 0x18))(local_4c,*local_50);
      (**(code **)(*local_4c + 0x68))(local_4c,local_10);
      FUN_00806798((undefined4 *)*ppuVar13,(int *)&local_74);
      FUN_0083a0dc((int)local_4c,local_74);
      local_4c[0x85] = *local_54;
      if (bVar2 == local_41) {
        FUN_00833df4(local_4c,1);
      }
      if (bVar2 == local_42) {
        *(undefined1 *)((int)local_4c + 0x211) = 1;
      }
      (**(code **)(*local_4c + 0x84))
                (local_4c,local_3c,local_38 + local_20 + local_28,local_30,local_2c);
      local_3c = local_3c + local_2c + local_34;
      if (bVar2 == 10) {
        local_4c[0x49] = (int)local_10;
        local_4c[0x48] = (int)&LAB_0082f4d8;
      }
    }
    uVar11 = uVar11 + 1;
    local_54 = local_54 + 1;
    ppuVar13 = ppuVar13 + 1;
    local_50 = local_50 + 1;
  } while ((char)uVar11 != '\v');
  *in_FS_OFFSET = iVar3;
  puStack_8c = &LAB_0082feaf;
  FUN_00804958((int *)&local_74,4);
  return;
}

