// 00820b18 FUN_00820b18 size=85

void FUN_00820b18(void)

{
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (LPCWSTR)0x0;
  puStack_10 = &LAB_00820b6d;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  FUN_00815ac0(*(int **)(in_stack_00000004 + -0x10),*(undefined4 **)(in_stack_00000004 + -8),
               (BSTR *)&local_8);
  FUN_008207e4();
  FUN_0082178c(*(int *)(in_stack_00000004 + -4),local_8);
  *in_FS_OFFSET = uStack_14;
  puStack_c = &LAB_00820b74;
  puStack_10 = (undefined1 *)0x820b6c;
  FUN_00805040(&local_8);
  return;
}

