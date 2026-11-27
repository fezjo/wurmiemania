// 0081ee7c FUN_0081ee7c size=61

void FUN_0081ee7c(int param_1,undefined4 param_2,uint param_3)

{
  uint extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_14 = &LAB_0081eeb9;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_0081e9f4(param_1,&local_8,param_3);
  FUN_0081ece0(param_1,extraout_EDX,extraout_ECX);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0081eec0;
  puStack_14 = (undefined1 *)0x81eeb8;
  FUN_00804934(&local_8);
  return;
}

