// 0081d358 FUN_0081d358 size=57

void FUN_0081d358(void)

{
  int iVar1;
  int iVar2;
  int in_stack_00000004;
  
  iVar1 = FUN_00805a60(*(int *)(in_stack_00000004 + -4));
  if (-1 < iVar1 + -1) {
    iVar2 = 0;
    do {
      FUN_00819188(*(int **)(*(int *)(in_stack_00000004 + -8) + 0x34),
                   *(int *)(*(int *)(in_stack_00000004 + -4) + iVar2 * 4));
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

