// 00820110 FUN_00820110 size=86

bool FUN_00820110(void)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int in_stack_00000004;
  
  uVar2 = FUN_0081574c(*(int **)(in_stack_00000004 + -4),*(undefined4 **)(in_stack_00000004 + -8));
  if (*(char *)(in_stack_00000004 + -9) != '\0') {
    uVar3 = FUN_0081574c(*(int **)(in_stack_00000004 + -0x10),
                         *(undefined4 **)(in_stack_00000004 + -8));
    return uVar2 == uVar3;
  }
  uVar3 = *(uint *)(*(int *)(in_stack_00000004 + -8) + 0x14);
  if ((uVar3 == 0x80000000) || (uVar3 != uVar2)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  return bVar1;
}

