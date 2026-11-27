// 008280d4 FUN_008280d4 size=124

bool FUN_008280d4(void)

{
  int *piVar1;
  int *piVar2;
  char cVar3;
  bool bVar4;
  undefined4 uVar5;
  int in_stack_00000004;
  
  piVar1 = *(int **)(*(int *)(in_stack_00000004 + -4) + 0x20);
  if (piVar1 == (int *)0x0) {
    return *(int *)(*(int *)(in_stack_00000004 + -8) + 0xc) != 0;
  }
  uVar5 = FUN_00803d10(piVar1,(int)PTR_PTR_00823bf0);
  if ((char)uVar5 == '\0') {
    return true;
  }
  if ((*(int *)(*(int *)(in_stack_00000004 + -8) + 0xc) == piVar1[3]) ||
     (((piVar2 = *(int **)(*(int *)(in_stack_00000004 + -8) + 0xc), piVar2 != (int *)0x0 &&
       (piVar1[3] != 0)) && (cVar3 = (**(code **)(*piVar2 + 0x18))(piVar2,piVar1[3]), cVar3 != '\0')
      ))) {
    bVar4 = false;
  }
  else {
    bVar4 = true;
  }
  return bVar4;
}

