// 00882d80 FUN_00882d80 size=45

void FUN_00882d80(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_00803b84((int *)piVar1[0xc]);
  FUN_00821ad8(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

