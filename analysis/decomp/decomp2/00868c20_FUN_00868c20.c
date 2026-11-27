// 00868c20 FUN_00868c20 size=50

void FUN_00868c20(int *param_1,char param_2)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_00803d80(piVar1,extraout_EDX,extraout_ECX);
  FUN_00868558(piVar1,(byte)extraout_EDX & 0xfc);
  if ('\0' < (char)(byte)extraout_EDX) {
    FUN_00803f38(piVar1);
  }
  return;
}

