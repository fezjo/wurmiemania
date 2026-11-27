// 0081e164 FUN_0081e164 size=79

void FUN_0081e164(void)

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
  puStack_1c = &LAB_0081e1b3;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0081f2e8(*(int *)(in_stack_00000004 + -4),(VARIANTARG *)&local_14.n2);
  FUN_00815fe0(*(int **)(in_stack_00000004 + -8),*(int *)(in_stack_00000004 + -0xc),
               (VARIANTARG *)&local_14.n2);
  pVVar1 = pVStack_18;
  *in_FS_OFFSET = uStack_20;
  pVStack_18 = (VARIANTARG *)&LAB_0081e1ba;
  puStack_1c = (undefined1 *)0x81e1b2;
  FUN_0080fb94((VARIANTARG *)&local_14.n2,uStack_20,pVVar1);
  return;
}

