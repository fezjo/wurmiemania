// 0086aed8 FUN_0086aed8 size=52

void FUN_0086aed8(void)

{
  int iVar1;
  
  if (-1 < DAT_008c85b0) {
    iVar1 = DAT_008c85b0 + 1;
    do {
      (**(code **)PTR_DAT_008c3da8)();
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

