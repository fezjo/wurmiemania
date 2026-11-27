// 008479f0 FUN_008479f0 size=90

bool FUN_008479f0(void)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int in_stack_00000004;
  
  if (*(int *)(*(int *)(in_stack_00000004 + -4) + 0x20) == 0) {
    iVar4 = FUN_008470dc(*(int **)(in_stack_00000004 + -8));
    return 0 < iVar4;
  }
  piVar1 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x20);
  uVar3 = FUN_00803d10(piVar1,(int)PTR_PTR_00846b10);
  if (((char)uVar3 == '\0') ||
     (cVar2 = FUN_00847900(*(int **)(in_stack_00000004 + -8),piVar1), cVar2 == '\0')) {
    return true;
  }
  return false;
}

