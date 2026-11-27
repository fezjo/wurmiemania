// 008223d8 FUN_008223d8 size=88

void FUN_008223d8(int *param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_00821ad8(piVar1,extraout_DL & 0xfc);
  if (piVar1[0xc] != 0) {
    FUN_00821d8c(piVar1[0xc],(int)piVar1);
  }
  while (0 < (int)((undefined4 *)piVar1[0x14])[2]) {
    iVar2 = FUN_0081941c((undefined4 *)piVar1[0x14]);
    FUN_00822518((int)piVar1,iVar2);
  }
  FUN_0080de98(piVar1 + 0x14);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

