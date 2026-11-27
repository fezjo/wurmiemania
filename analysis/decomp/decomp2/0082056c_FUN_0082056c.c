// 0082056c FUN_0082056c size=119

undefined4 FUN_0082056c(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int in_stack_00000004;
  byte local_114 [256];
  int local_14 [2];
  int local_c [2];
  
  FUN_00816020(*(int **)(in_stack_00000004 + -4),*(int *)(in_stack_00000004 + -8),local_c);
  iVar1 = in_stack_00000004;
  iVar3 = 0;
  if (*(char *)(in_stack_00000004 + -9) != '\0') {
    iVar1 = FUN_00816020(*(int **)(in_stack_00000004 + -0x10),*(int *)(in_stack_00000004 + -8),
                         local_14);
    iVar3 = local_14[0];
  }
  if (iVar3 == local_c[0]) {
LAB_008205db:
    uVar2 = CONCAT31((int3)((uint)iVar1 >> 8),1);
  }
  else {
    if (local_c[0] != 0) {
      iVar1 = FUN_00803e58(**(int **)(in_stack_00000004 + -0x1c),local_c[0],local_114);
      if (local_114[0] == 0) goto LAB_008205db;
    }
    uVar2 = 0;
  }
  return uVar2;
}

