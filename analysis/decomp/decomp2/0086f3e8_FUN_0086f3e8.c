// 0086f3e8 FUN_0086f3e8 size=99

void FUN_0086f3e8(int param_1,int param_2,uint param_3)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_0086f44b;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  iVar1 = FUN_0081dce0(param_2,param_2,param_3);
  if (iVar1 != 0) {
    FUN_00804914("Assertion failure");
  }
  FUN_0081ea30(param_2,&local_8);
  FUN_00804988((int *)(param_1 + 8),local_8);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0086f452;
  puStack_18 = (undefined1 *)0x86f44a;
  FUN_00804934(&local_8);
  return;
}

