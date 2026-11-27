// 00860cf4 FUN_00860cf4 size=39

void FUN_00860cf4(float *param_1,float *param_2,undefined4 *param_3)

{
  int iVar1;
  float *pfVar2;
  byte bVar3;
  float afStack_4c [16];
  
  bVar3 = 0;
  FUN_00860918(param_1,param_2,afStack_4c);
  pfVar2 = afStack_4c;
  for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_3 = *pfVar2;
    pfVar2 = pfVar2 + (uint)bVar3 * -2 + 1;
    param_3 = param_3 + (uint)bVar3 * -2 + 1;
  }
  return;
}

