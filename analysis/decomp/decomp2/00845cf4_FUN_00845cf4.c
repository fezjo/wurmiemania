// 00845cf4 FUN_00845cf4 size=51

void FUN_00845cf4(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  if (piVar1[0x17] != 0) {
    FUN_00846108(piVar1[0x17],(int)piVar1);
  }
  FUN_008223d8(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

