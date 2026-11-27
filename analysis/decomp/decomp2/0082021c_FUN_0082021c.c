// 0082021c FUN_0082021c size=127

void FUN_0082021c(void)

{
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  BSTR local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (BSTR)0x0;
  local_c = (BSTR)0x0;
  puStack_18 = &LAB_0082029b;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00815ac0(*(int **)(in_stack_00000004 + -4),*(undefined4 **)(in_stack_00000004 + -8),
               (BSTR *)&local_8);
  if (*(char *)(in_stack_00000004 + -9) == '\0') {
    FUN_008051b8((int *)local_8,(int *)0x0);
  }
  else {
    FUN_00815ac0(*(int **)(in_stack_00000004 + -0x10),*(undefined4 **)(in_stack_00000004 + -8),
                 &local_c);
    FUN_008051b8((int *)local_8,(int *)local_c);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_008202a2;
  puStack_18 = (undefined1 *)0x82029a;
  FUN_00805058(&local_c,2);
  return;
}

