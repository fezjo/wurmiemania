// 0081d230 FUN_0081d230 size=75

void FUN_0081d230(int param_1)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_14 = &LAB_0081d27b;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  FUN_0081ea30(param_1,&local_8);
  iVar1 = FUN_00804bf4(local_8);
  if (1 < iVar1) {
    FUN_0081cc6c();
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0081d282;
  puStack_14 = (undefined1 *)0x81d27a;
  FUN_00804934(&local_8);
  return;
}

