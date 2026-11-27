// 0082434c FUN_0082434c size=105

void FUN_0082434c(int param_1,int *param_2,byte *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x824365;
  FUN_008241a0(param_1);
  puStack_20 = &LAB_008243b5;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puVar1 = (undefined4 *)param_2[4];
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puVar2 = (undefined4 *)FUN_008241b8(param_1,param_3);
  param_2[4] = (int)puVar2;
  if (puVar1 != puVar2) {
    FUN_00803d80(param_2,extraout_EDX,extraout_ECX);
  }
  FUN_0082429c(param_1,puVar1);
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_008243bc;
  puStack_20 = (undefined1 *)0x8243b4;
  FUN_008241ac(param_1);
  return;
}

