// 0085f57c FUN_0085f57c size=54

void FUN_0085f57c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int in_stack_00000004;
  
  iVar2 = *(int *)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x34) + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      iVar1 = FUN_00819334(*(undefined4 **)(*(int *)(in_stack_00000004 + -4) + 0x34),iVar3);
      FUN_0085d9c4(iVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

