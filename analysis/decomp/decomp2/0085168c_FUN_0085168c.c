// 0085168c FUN_0085168c size=59

void FUN_0085168c(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_00803b84((int *)piVar1[0x82]);
  FUN_00803b84((int *)piVar1[0x83]);
  FUN_0083c6d8(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

