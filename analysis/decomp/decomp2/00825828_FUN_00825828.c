// 00825828 FUN_00825828 size=91

void FUN_00825828(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_00819738(DAT_008c58e4,(int)piVar1);
  FUN_00825d68(piVar1,0);
  FUN_00803b84((int *)piVar1[3]);
  FUN_00803b84((int *)piVar1[4]);
  FUN_00803b84((int *)piVar1[5]);
  DeleteCriticalSection((LPCRITICAL_SECTION)(piVar1 + 0xe));
  FUN_00819930(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

