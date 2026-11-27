// 00840394 FUN_00840394 size=158

void FUN_00840394(int *param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)0x8403a9;
  FUN_0083d120((int)param_1);
  puStack_18 = &LAB_00840432;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0084034c((int)param_1,param_2,param_3);
  if (((param_3 != param_2) && ((*(byte *)(param_1 + 7) & 2) != 0)) &&
     ((*(byte *)(param_1 + 0x26) & 0x20) != 0)) {
    iVar1 = MulDiv(*(int *)((int)param_1 + 0x1fa),param_2,param_3);
    *(int *)((int)param_1 + 0x1fa) = iVar1;
    iVar1 = MulDiv(*(int *)((int)param_1 + 0x1fe),param_2,param_3);
    *(int *)((int)param_1 + 0x1fe) = iVar1;
  }
  FUN_00839cc8(param_1,param_2,param_3);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00840439;
  puStack_18 = (undefined1 *)0x840431;
  FUN_0083d128((int)param_1);
  return;
}

