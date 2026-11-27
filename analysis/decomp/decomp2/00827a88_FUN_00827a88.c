// 00827a88 FUN_00827a88 size=75

void FUN_00827a88(int param_1,uint param_2,int param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x827aa3;
  FUN_00819188(*(int **)(param_1 + 4),param_3);
  puStack_20 = &LAB_00827acc;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00819188(*(int **)(param_1 + 8),param_2 & 0xffff);
  *in_FS_OFFSET = uStack_24;
  return;
}

