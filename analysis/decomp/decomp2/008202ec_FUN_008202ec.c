// 008202ec FUN_008202ec size=86

bool FUN_008202ec(void)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  uint uVar2;
  int in_stack_00000004;
  
  uVar2 = 0;
  if (*(char *)(*(int *)(in_stack_00000004 + 8) + -9) != '\0') {
    uVar2 = FUN_0081574c(*(int **)(*(int *)(in_stack_00000004 + 8) + -0x10),
                         *(undefined4 **)(*(int *)(in_stack_00000004 + 8) + -8));
    uVar1 = FUN_008202ac(uVar2,*(int *)(in_stack_00000004 + -4),extraout_ECX,
                         *(int *)(in_stack_00000004 + 8));
    if ((char)uVar1 != '\0') {
      uVar2 = *(uint *)(in_stack_00000004 + -4);
    }
  }
  return uVar2 == *(uint *)(in_stack_00000004 + -4);
}

