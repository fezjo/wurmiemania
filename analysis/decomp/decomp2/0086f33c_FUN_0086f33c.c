// 0086f33c FUN_0086f33c size=66

void FUN_0086f33c(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  if (piVar1[1] != 0) {
    FUN_008194d0(*(int **)(piVar1[1] + 8),(int)piVar1);
    *(undefined4 *)(piVar1[1] + 0xc) = *(undefined4 *)(*(int *)(piVar1[1] + 8) + 8);
  }
  FUN_00819930(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

