// 008205e4 FUN_008205e4 size=135

void FUN_008205e4(void)

{
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  _union_2683 local_24;
  _union_2683 local_14;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_14._12_4_ = 0;
  local_14._8_4_ = 0;
  local_14.decVal.Hi32 = 0;
  local_14._0_4_ = 0;
  local_24._12_4_ = 0;
  local_24._8_4_ = 0;
  local_24.decVal.Hi32 = 0;
  local_24._0_4_ = 0;
  puStack_30 = &LAB_0082066b;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  FUN_00815fa0(*(int **)(in_stack_00000004 + -4),*(int *)(in_stack_00000004 + -8),
               (VARIANTARG *)&local_14.n2);
  if (*(char *)(in_stack_00000004 + -9) == '\0') {
    FUN_00814c48((short *)&local_14);
  }
  else {
    FUN_00815fa0(*(int **)(in_stack_00000004 + -0x10),*(int *)(in_stack_00000004 + -8),
                 (VARIANTARG *)&local_24.n2);
    FUN_00814cbc((VARIANTARG *)&local_14.n2,(VARIANTARG *)&local_24.n2);
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_00820672;
  puStack_30 = (undefined1 *)0x82066a;
  FUN_008053e8((int *)&local_24,PTR_DAT_008010c0,2);
  return;
}

