// 008613d0 FUN_008613d0 size=84

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008613d0(float *param_1)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  float *pfVar2;
  byte bVar3;
  float10 in_ST0;
  
  bVar3 = 0;
  FUN_00860eb4();
  if (_DAT_008c33bc <= ABS((float)in_ST0)) {
    FUN_00860f74(param_1);
    FUN_008612c4(param_1,extraout_EDX,extraout_ECX,_DAT_00861424 / (float)in_ST0);
  }
  else {
    pfVar2 = (float *)&DAT_008c337c;
    for (iVar1 = 0x10; iVar1 != 0; iVar1 = iVar1 + -1) {
      *param_1 = *pfVar2;
      pfVar2 = pfVar2 + (uint)bVar3 * -2 + 1;
      param_1 = param_1 + (uint)bVar3 * -2 + 1;
    }
  }
  return;
}

