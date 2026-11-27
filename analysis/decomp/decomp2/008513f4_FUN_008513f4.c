// 008513f4 FUN_008513f4 size=264

void FUN_008513f4(void)

{
  int *piVar1;
  int in_stack_00000004;
  
  piVar1 = (int *)(in_stack_00000004 + -4);
  FUN_00840888(*(int **)(*piVar1 + 4));
  FUN_0082de40();
  if (0 < *(int *)(*piVar1 + 0x24)) {
    FUN_00840888(*(int **)(*piVar1 + 4));
    FUN_0082de40();
  }
  if (0 < *(int *)(*piVar1 + 0x38)) {
    FUN_00840888(*(int **)(*piVar1 + 4));
    FUN_0082de40();
  }
  if (0 < *(int *)(*piVar1 + 0x30)) {
    FUN_00840888(*(int **)(*piVar1 + 4));
    FUN_0082de40();
  }
  FUN_00824988(*(uint *)(*piVar1 + 0x28));
  FUN_00840888(*(int **)(*piVar1 + 4));
  FUN_0082de40();
  return;
}

