// 0085c7cc FUN_0085c7cc size=51

void FUN_0085c7cc(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  FUN_0085cb64(param_1);
  iVar1 = FUN_0085cd38(param_1);
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      iVar2 = FUN_0085cd40(param_1,iVar3);
      FUN_0085c7cc(iVar2);
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

