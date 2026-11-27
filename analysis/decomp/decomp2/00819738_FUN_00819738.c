// 00819738 FUN_00819738 size=67

void FUN_00819738(int param_1,int param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  puStack_10 = (undefined1 *)0x81974a;
  FUN_00819724(param_1);
  puStack_14 = &LAB_0081977b;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_008194d0(*(int **)(param_1 + 4),param_2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00819782;
  puStack_14 = (undefined1 *)0x81977a;
  FUN_00819788(param_1);
  return;
}

