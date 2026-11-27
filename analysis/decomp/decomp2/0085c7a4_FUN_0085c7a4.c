// 0085c7a4 FUN_0085c7a4 size=40

void FUN_0085c7a4(int param_1)

{
  int *piVar1;
  int iVar2;
  
  while( true ) {
    iVar2 = FUN_0085cd38(param_1);
    if (iVar2 < 1) break;
    iVar2 = FUN_0085cd38(param_1);
    piVar1 = (int *)FUN_0085cd40(param_1,iVar2 + -1);
    FUN_00803b84(piVar1);
  }
  return;
}

