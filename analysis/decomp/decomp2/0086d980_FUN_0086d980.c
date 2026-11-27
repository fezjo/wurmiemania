// 0086d980 FUN_0086d980 size=83

void FUN_0086d980(int *param_1,char param_2)

{
  char cVar1;
  int *piVar2;
  byte extraout_DL;
  
  piVar2 = FUN_00803f50(param_1,param_2);
  cVar1 = (**(code **)(*piVar2 + 0xc))();
  if (cVar1 != '\0') {
    FUN_0086dfac(piVar2);
  }
  FUN_0086e7d8(DAT_008c86c0,(int)piVar2);
  FUN_00803b84((int *)piVar2[0xd]);
  FUN_00803b84((int *)piVar2[0xc]);
  FUN_00803b74(piVar2,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar2);
  }
  return;
}

