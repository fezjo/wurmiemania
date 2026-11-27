// 00819ee4 FUN_00819ee4 size=76

void FUN_00819ee4(int *param_1,char param_2)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  piVar1[3] = 1;
  uVar2 = extraout_ECX;
  if (piVar1[2] != 0) {
    FUN_00819ffc(piVar1);
    uVar2 = extraout_ECX_00;
  }
  FUN_00819c50(piVar1,piVar1,CONCAT31((int3)((uint)uVar2 >> 8),1));
  FUN_00803b84((int *)piVar1[2]);
  FUN_00819930(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

