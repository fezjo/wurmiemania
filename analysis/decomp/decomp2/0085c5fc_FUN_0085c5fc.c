// 0085c5fc FUN_0085c5fc size=85

void FUN_0085c5fc(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_0085c7a4((int)piVar1);
  FUN_00803b84((int *)piVar1[0x13]);
  FUN_00803b84((int *)piVar1[0x14]);
  FUN_00803b84((int *)piVar1[3]);
  if (piVar1[2] != 0) {
    FUN_008194d0(*(int **)(piVar1[2] + 0xc),(int)piVar1);
  }
  FUN_00819930(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

