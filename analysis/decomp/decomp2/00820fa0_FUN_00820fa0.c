// 00820fa0 FUN_00820fa0 size=155

void FUN_00820fa0(void)

{
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_120;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  byte local_110 [256];
  char *local_10;
  int local_c [2];
  
  puStack_118 = (undefined1 *)(local_c + 2);
  local_10 = (char *)0x0;
  puStack_11c = &LAB_0082103b;
  uStack_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_120;
  FUN_00816020(*(int **)(in_stack_00000004 + -0x10),*(int *)(in_stack_00000004 + -8),local_c);
  FUN_008207e4();
  if (local_c[0] == 0) {
    FUN_00821840(*(int *)(in_stack_00000004 + -4),0xd,in_stack_00000004);
  }
  else {
    FUN_00803e58(**(int **)(*(int *)(in_stack_00000004 + -4) + 0x1c),local_c[0],local_110);
    FUN_00804b98((int *)&local_10,local_110);
    FUN_0081fe34(*(int *)(in_stack_00000004 + -4),local_10);
  }
  *in_FS_OFFSET = uStack_120;
  puStack_118 = &LAB_00821042;
  puStack_11c = (undefined1 *)0x82103a;
  FUN_00804934((int *)&local_10);
  return;
}

