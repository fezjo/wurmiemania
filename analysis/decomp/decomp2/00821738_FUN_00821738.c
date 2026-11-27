// 00821738 FUN_00821738 size=69

void FUN_00821738(int param_1,uint *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (uint *)0x0;
  puStack_18 = &LAB_0082177d;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00806748((LPCSTR)param_2,&local_8);
  FUN_008216a0(param_1,param_2,local_8);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00821784;
  puStack_18 = (undefined1 *)0x82177c;
  FUN_00804934(&local_8);
  return;
}

