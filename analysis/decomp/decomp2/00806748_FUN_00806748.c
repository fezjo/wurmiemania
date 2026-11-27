// 00806748 FUN_00806748 size=67

void FUN_00806748(LPCSTR param_1,int *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  puStack_18 = &LAB_0080678b;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0080518c((BSTR)&local_8,param_1);
  FUN_008065f8(local_8,param_2);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00806792;
  puStack_18 = (undefined1 *)0x80678a;
  FUN_00805040(&local_8);
  return;
}

