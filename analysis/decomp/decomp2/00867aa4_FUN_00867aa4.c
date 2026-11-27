// 00867aa4 FUN_00867aa4 size=116

void FUN_00867aa4(int *param_1,undefined *param_2)

{
  undefined4 extraout_ECX;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined4 *)0x0;
  puStack_1c = &LAB_00867b35;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_24 = (undefined1 *)0x867acd;
  FUN_008091b8(param_2,(int *)&local_c);
  puStack_24 = (undefined1 *)0x867ad8;
  FUN_00804988(param_1 + 2,local_c);
  puStack_24 = (undefined1 *)0x867ae3;
  local_8 = (int *)FUN_008678b8(param_2,CONCAT22(extraout_var,0x40));
  puStack_28 = &LAB_00867b18;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00803d80(param_1,local_8,extraout_ECX);
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00867b1f;
  puStack_28 = (undefined1 *)0x867b17;
  FUN_00803b84(local_8);
  return;
}

