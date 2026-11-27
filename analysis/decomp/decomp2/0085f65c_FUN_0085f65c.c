// 0085f65c FUN_0085f65c size=88

void FUN_0085f65c(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  FUN_0085f620(param_1);
  if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
    if (*(char *)(param_1 + 0x5c) != '\0') {
      piVar1 = FUN_008062d4((int *)(param_1 + 0x38));
      FUN_0085f2cc(piVar1);
    }
    iVar2 = *(int *)(*(int *)(param_1 + 0x34) + 8);
    if (-1 < iVar2 + -1) {
      iVar3 = 0;
      do {
        piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0x34),iVar3);
        (**(code **)(*piVar1 + 0x10))();
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    FUN_0085f71c(param_1);
    FUN_0085f754(param_1);
  }
  return;
}

