// 0081a8d0 FUN_0081a8d0 size=69

void FUN_0081a8d0(int *param_1)

{
  char *pcVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined *)0x0;
  puStack_14 = &LAB_0081a915;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  (**(code **)(*param_1 + 0x1c))(param_1,&local_8);
  pcVar1 = FUN_00804df4(local_8);
  FUN_00809524(pcVar1);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_0081a91c;
  puStack_14 = (undefined1 *)0x81a914;
  FUN_00804934(&local_8);
  return;
}

