// 0087cac0 FUN_0087cac0 size=177

void FUN_0087cac0(int *param_1,char param_2)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  byte extraout_DL;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar3;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_0087cda4(piVar1);
  FUN_0080275c(piVar1[0xe]);
  FUN_0080275c(piVar1[0xc]);
  FUN_00803b84((int *)piVar1[0x21]);
  FUN_00803b84((int *)piVar1[0x20]);
  FUN_00803b84((int *)piVar1[0x10]);
  FUN_00803b84((int *)piVar1[0x11]);
  FUN_00803b84((int *)piVar1[0x1c]);
  FUN_00803b84((int *)piVar1[0x12]);
  FUN_00803b84((int *)piVar1[0x13]);
  FUN_00803b84((int *)piVar1[0x14]);
  uVar2 = extraout_ECX;
  uVar3 = extraout_EDX;
  if ((int *)piVar1[0x16] != (int *)0x0) {
    FUN_00803d80((int *)piVar1[0x16],piVar1,0);
    uVar2 = extraout_ECX_00;
    uVar3 = extraout_EDX_00;
  }
  if (piVar1[0x18] != 0) {
    FUN_00803d80(piVar1,uVar3,uVar2);
    FUN_00803b84((int *)piVar1[0x18]);
  }
  FUN_00821ad8(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

