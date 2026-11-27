// 00887e78 FUN_00887e78 size=160

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00887e78(int param_1,float *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int iVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1810 [1526];
  float fStack_34;
  float afStack_24 [4];
  int iStack_14;
  
  bVar5 = 0;
  iVar1 = FUN_0087d104(param_1);
  if (iVar1 < 1) {
    FUN_0087d3d4(param_1,param_2);
  }
  else {
    piVar2 = (int *)FUN_0087d0e4(param_1,0);
    (**(code **)(*piVar2 + 0x48))(piVar2,param_2);
    iVar1 = FUN_0087d104(param_1);
    iVar1 = iVar1 + -1;
    if (0 < iVar1) {
      iVar3 = 1;
      do {
        piVar2 = (int *)FUN_0087d0e4(param_1,iVar3);
        (**(code **)(*piVar2 + 0x48))(piVar2,afStack_24);
        FUN_0085fa9c(param_2,afStack_24,&stack0xffffffcc);
        pfVar4 = param_2 + (uint)bVar5 * -2 + 1;
        *param_2 = fStack_34;
        *pfVar4 = afStackY_1810[(uint)bVar5 * -2 + 0x5f8];
        pfVar4[(uint)bVar5 * -2 + 1] = afStackY_1810[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9];
        (pfVar4 + (uint)bVar5 * -2 + 1)[(uint)bVar5 * -2 + 1] =
             (afStackY_1810 + (uint)bVar5 * -2 + (uint)bVar5 * -2 + 0x5f9)[(uint)bVar5 * -2 + 1];
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
    iStack_14 = FUN_0087d104(param_1);
    FUN_0086052c(param_2,extraout_EDX,extraout_ECX,_DAT_00887f18 / (float)iStack_14);
  }
  return;
}

