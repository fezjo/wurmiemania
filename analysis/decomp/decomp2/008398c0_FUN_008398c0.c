// 008398c0 FUN_008398c0 size=251

void FUN_008398c0(int *param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 *extraout_ECX;
  undefined4 *extraout_ECX_00;
  undefined4 *extraout_ECX_01;
  undefined4 *extraout_ECX_02;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 local_8;
  
  local_18 = *param_3;
  uStack_14 = param_3[1];
  uStack_10 = param_3[2];
  uStack_c = param_3[3];
  local_8 = param_1;
  if (param_2 != (int *)param_1[0x28]) {
    iVar1 = param_1[0x28];
    if ((iVar1 != 0) && (*(int *)(iVar1 + 0x178) != 0)) {
      puStack_28 = (undefined1 *)0x839906;
      FUN_008194d0(*(int **)(iVar1 + 0x178),(int)param_1);
      param_3 = extraout_ECX;
    }
    if (((param_2 != (int *)0x0) && (param_2 != (int *)0xffffffff)) && (param_2[0x5e] != 0)) {
      puStack_28 = (undefined1 *)0x839926;
      FUN_00819188((int *)param_2[0x5e],(int)local_8);
      param_3 = extraout_ECX_00;
    }
  }
  *(ushort *)(local_8 + 0x15) = *(ushort *)(local_8 + 0x15) | 0x400;
  puStack_2c = &LAB_008399bb;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  if (param_2 != (int *)0xffffffff) {
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00803d80(local_8,param_2,&local_18);
    param_3 = extraout_ECX_01;
  }
  piVar2 = (int *)local_8[0x28];
  if (param_2 != piVar2) {
    if (param_2 == (int *)0xffffffff) {
      local_8[0x28] = 0;
    }
    else {
      local_8[0x28] = (int)param_2;
      if (param_2 != (int *)0x0) {
        FUN_00803d80(param_2,local_8,&local_18);
        param_3 = extraout_ECX_02;
      }
    }
    if (piVar2 != (int *)0x0) {
      FUN_00803d80(piVar2,local_8,param_3);
    }
  }
  *in_FS_OFFSET = uStack_30;
  *(ushort *)(local_8 + 0x15) = *(ushort *)(local_8 + 0x15) & 0xfbff;
  return;
}

