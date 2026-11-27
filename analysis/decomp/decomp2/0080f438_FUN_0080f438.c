// 0080f438 FUN_0080f438 size=74

void FUN_0080f438(void)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_10 = &LAB_0080f482;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  FUN_00806798((undefined4 *)PTR_PTR_008c3e28,&local_8);
  piVar1 = FUN_0080c3ac((int *)PTR_DAT_0080f28c,'\x01',local_8);
  FUN_00804350((int)piVar1);
  *in_FS_OFFSET = uStack_14;
  puStack_c = &LAB_0080f489;
  puStack_10 = (undefined1 *)0x80f481;
  FUN_00804934(&local_8);
  return;
}

