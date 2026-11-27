// 0080c3e8 FUN_0080c3e8 size=90

void FUN_0080c3e8(int param_1,char param_2,byte *param_3,undefined4 param_4,undefined4 param_5)

{
  byte *extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined4 in_stack_ffffffdc;
  undefined4 in_stack_ffffffe0;
  undefined4 local_8;
  
  local_8 = (undefined4 *)0x0;
  if (param_2 != '\0') {
    puStack_28 = (undefined1 *)0x80c3fc;
    param_1 = FUN_00803ee8(param_1,param_2,param_3,in_stack_ffffffdc,in_stack_ffffffe0);
    param_3 = extraout_ECX;
  }
  puStack_2c = &LAB_0080c442;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_008099e0(param_3,param_5,param_4,&local_8);
  FUN_00804988((int *)(param_1 + 4),local_8);
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_0080c449;
  puStack_2c = (undefined1 *)0x80c441;
  FUN_00804934(&local_8);
  return;
}

