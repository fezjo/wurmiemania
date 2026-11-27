// 00889b4c FUN_00889b4c size=59

void FUN_00889b4c(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_00803b84((int *)piVar1[0x2a]);
  FUN_00803b84((int *)piVar1[0x2c]);
  FUN_008896ac(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

