// 00821048 FUN_00821048 size=89

void FUN_00821048(void)

{
  VARIANTARG *pVVar1;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  VARIANTARG *pVStack_18;
  _union_2683 local_14;
  
  pVStack_18 = (VARIANTARG *)((int)register0x00000010 + -4);
  local_14._12_4_ = 0;
  local_14._8_4_ = 0;
  local_14.decVal.Hi32 = 0;
  local_14._0_4_ = 0;
  puStack_1c = &LAB_008210a1;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_00815fa0(*(int **)(in_stack_00000004 + -0x10),*(int *)(in_stack_00000004 + -8),
               (VARIANTARG *)&local_14.n2);
  FUN_008207e4();
  FUN_008211f8(*(int *)(in_stack_00000004 + -4),(VARIANTARG *)&local_14.n2);
  pVVar1 = pVStack_18;
  *in_FS_OFFSET = uStack_20;
  pVStack_18 = (VARIANTARG *)&LAB_008210a8;
  puStack_1c = (undefined1 *)0x8210a0;
  FUN_0080fb94((VARIANTARG *)&local_14.n2,uStack_20,pVVar1);
  return;
}

