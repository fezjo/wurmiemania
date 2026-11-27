// 0083df7c FUN_0083df7c size=62

void FUN_0083df7c(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  
  piVar3 = param_1;
  while (piVar1 = (int *)piVar3[0xc], piVar1 != (int *)0x0) {
    piVar3 = piVar1;
    if (*(char *)((int)piVar1 + 0x1a6) == '\0') {
      return;
    }
  }
  uVar2 = FUN_00803d10(piVar3,(int)PTR_PTR_0084f0ac);
  if (((char)uVar2 == '\0') && (piVar3[100] == 0)) {
    return;
  }
  FUN_0083de80(param_1);
  return;
}

