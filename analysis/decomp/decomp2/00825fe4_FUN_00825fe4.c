// 00825fe4 FUN_00825fe4 size=74

void FUN_00825fe4(void)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  puStack_10 = &LAB_0082602e;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  FUN_00806798((undefined4 *)PTR_PTR_008c3bc8,&local_8);
  piVar1 = FUN_0080c3ac((int *)PTR_DAT_00816938,'\x01',local_8);
  FUN_00804350((int)piVar1);
  *in_FS_OFFSET = uStack_14;
  puStack_c = &LAB_00826035;
  puStack_10 = (undefined1 *)0x82602d;
  FUN_00804934(&local_8);
  return;
}

