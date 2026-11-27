// 008243c4 FUN_008243c4 size=92

void FUN_008243c4(int param_1,int *param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x8243da;
  FUN_008241a0(param_1);
  puStack_1c = &LAB_00824420;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puVar1 = (undefined4 *)param_2[4];
  if (param_3 != puVar1) {
    param_3[1] = param_3[1] + 1;
    param_2[4] = (int)param_3;
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00803d80(param_2,extraout_EDX,extraout_ECX);
    FUN_0082429c(param_1,puVar1);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00824427;
  puStack_1c = (undefined1 *)0x82441f;
  FUN_008241ac(param_1);
  return;
}

