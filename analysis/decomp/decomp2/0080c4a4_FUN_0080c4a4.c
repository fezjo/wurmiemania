// 0080c4a4 FUN_0080c4a4 size=108

void FUN_0080c4a4(int param_1,char param_2,undefined4 *param_3,undefined4 param_4,undefined4 param_5
                 )

{
  undefined4 *extraout_ECX;
  undefined4 *in_FS_OFFSET;
  int *piVar1;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 in_stack_ffffffd8;
  undefined4 in_stack_ffffffdc;
  byte *local_c;
  undefined4 local_8;
  
  local_8 = (undefined4 *)0x0;
  local_c = (byte *)0x0;
  if (param_2 != '\0') {
    puStack_2c = (undefined1 *)0x80c4ba;
    param_1 = FUN_00803ee8(param_1,param_2,param_3,in_stack_ffffffd8,in_stack_ffffffdc);
    param_3 = extraout_ECX;
  }
  puStack_30 = &LAB_0080c510;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  piVar1 = &local_8;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00806798(param_3,(int *)&local_c);
  FUN_008099e0(local_c,param_5,param_4,piVar1);
  FUN_00804988((int *)(param_1 + 4),local_8);
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0080c517;
  puStack_30 = (undefined1 *)0x80c50f;
  FUN_00804958((int *)&local_c,2);
  return;
}

