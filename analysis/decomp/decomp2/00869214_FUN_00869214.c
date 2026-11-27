// 00869214 FUN_00869214 size=54

uint FUN_00869214(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  uint extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  uVar1 = FUN_0081b84c(*(int **)(param_1 + 4));
  uVar2 = FUN_008691fc(param_1,extraout_EDX,extraout_ECX);
  FUN_0081b86c(*(int **)(param_1 + 4),extraout_EDX_00,extraout_ECX_00,uVar1,extraout_EDX);
  return uVar2;
}

