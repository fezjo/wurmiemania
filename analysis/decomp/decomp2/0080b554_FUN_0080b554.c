// 0080b554 FUN_0080b554 size=793

void FUN_0080b554(undefined *param_1,int *param_2,double *param_3)

{
  bool bVar1;
  WORD WVar2;
  undefined4 uVar3;
  PCNZCH pCVar4;
  undefined2 extraout_var;
  int iVar5;
  uint uVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  ushort uVar7;
  uint uVar8;
  undefined4 *in_FS_OFFSET;
  undefined **ppuVar9;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined *local_2c;
  undefined *local_28;
  int local_24;
  undefined *local_20;
  byte local_1c;
  byte local_1b;
  char local_1a;
  byte local_19;
  ushort local_18;
  ushort local_16;
  ushort local_14;
  ushort local_12;
  ushort local_10;
  char local_e;
  undefined1 local_d;
  double *local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_2c = (undefined *)0x0;
  local_28 = (undefined *)0x0;
  local_24 = 0;
  local_20 = (undefined *)0x0;
  puStack_40 = &LAB_0080b86f;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  uVar8 = 0;
  local_16 = 0;
  local_18 = 0;
  local_1c = 0;
  local_d = 0;
  local_c = param_3;
  uVar3 = FUN_0080b410((int)DAT_008c568c);
  local_e = (char)uVar3;
  local_8 = 0;
  if ((DAT_008c568c == (char *)0x0) || (*DAT_008c568c != 'g')) {
    pCVar4 = FUN_0080d05c(&DAT_0080b888,DAT_008c568c);
    if (0 < (int)pCVar4) {
      local_8 = DAT_008c576c;
    }
  }
  else {
    FUN_0080b45c(param_1,param_2);
    FUN_00804e54((int)param_1,1,*param_2 - 1,&local_24);
    FUN_00808b08(local_24,(int *)&local_20);
    local_8 = FUN_0080b4a4(local_20);
  }
  bVar1 = FUN_0080b2b8((int)param_1,param_2,&local_10,(char *)&local_19);
  if (((bVar1) && (uVar3 = FUN_0080b3d8((int)param_1,param_2,DAT_008c5689), (char)uVar3 != '\0')) &&
     (bVar1 = FUN_0080b2b8((int)param_1,param_2,&local_12,&local_1a), bVar1)) {
    uVar3 = FUN_0080b3d8((int)param_1,param_2,DAT_008c5689);
    if ((char)uVar3 == '\0') {
      WVar2 = FUN_0080a698();
      uVar8 = CONCAT22(extraout_var,WVar2);
      if (local_e == '\x01') {
        local_18 = local_10;
        local_16 = local_12;
      }
      else {
        local_16 = local_10;
        local_18 = local_12;
      }
    }
    else {
      bVar1 = FUN_0080b2b8((int)param_1,param_2,&local_14,(char *)&local_1b);
      if (!bVar1) goto LAB_0080b854;
      if (local_e == '\0') {
        uVar8 = (uint)local_14;
        local_1c = local_1b;
        local_16 = local_10;
        local_18 = local_12;
      }
      else if (local_e == '\x01') {
        uVar8 = (uint)local_14;
        local_1c = local_1b;
        local_16 = local_12;
        local_18 = local_10;
      }
      else if (local_e == '\x02') {
        uVar8 = (uint)local_10;
        local_1c = local_19;
        local_16 = local_12;
        local_18 = local_14;
      }
      if (local_8 < 1) {
        if (local_1c < 3) {
          WVar2 = FUN_0080a698();
          uVar7 = (short)uVar8 + (short)((int)((uint)WVar2 - (uint)DAT_008c2108) / 100) * 100;
          uVar8 = (uint)uVar7;
          if ((DAT_008c2108 != 0) && ((int)(uint)uVar7 < (int)((uint)WVar2 - (uint)DAT_008c2108))) {
            uVar8 = (uint)(ushort)(uVar7 + 100);
          }
        }
      }
      else {
        uVar8 = FUN_0080b4f8(uVar8,extraout_EDX,extraout_ECX,(int)register0x00000010 + -4);
      }
    }
    FUN_0080b3d8((int)param_1,param_2,DAT_008c5689);
    FUN_0080b294((int)param_1,param_2);
    if ((DAT_008c574c != '\0') && (iVar5 = FUN_00804f38("ddd",DAT_008c568c), iVar5 != 0)) {
      if ((byte)(*DAT_008c56a0 - 0x30U) < 10) {
        FUN_0080b45c(param_1,param_2);
      }
      else {
        do {
          while ((iVar5 = FUN_00804bf4((int)param_1), *param_2 <= iVar5 &&
                 (param_1[*param_2 + -1] != ' '))) {
            *param_2 = *param_2 + 1;
          }
          FUN_0080b294((int)param_1,param_2);
          iVar5 = FUN_00804bf4((int)param_1);
          if (iVar5 < *param_2) break;
          ppuVar9 = &local_28;
          uVar6 = FUN_00804bf4((int)DAT_008c5698);
          FUN_00804e54((int)param_1,*param_2,uVar6,(int *)ppuVar9);
          iVar5 = FUN_00808a98(DAT_008c5698,local_28);
          if (iVar5 == 0) break;
          ppuVar9 = &local_2c;
          uVar6 = FUN_00804bf4((int)DAT_008c569c);
          FUN_00804e54((int)param_1,*param_2,uVar6,(int *)ppuVar9);
          iVar5 = FUN_00808a98(DAT_008c569c,local_2c);
        } while (iVar5 != 0);
      }
    }
    local_d = FUN_0080a388(uVar8,local_16,local_18,local_c);
  }
LAB_0080b854:
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_0080b876;
  puStack_40 = (undefined1 *)0x80b86e;
  FUN_00804958((int *)&local_2c,4);
  return;
}

