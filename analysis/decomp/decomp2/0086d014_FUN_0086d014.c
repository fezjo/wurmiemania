// 0086d014 FUN_0086d014 size=186

int * FUN_0086d014(int param_1)

{
  int iVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  float *pfVar8;
  float *pfVar9;
  float *pfVar10;
  
  iVar1 = FUN_0081a0a0(param_1);
  pfVar2 = (float *)FUN_0080273c(iVar1 << 2);
  iVar1 = FUN_0081a0a0(param_1);
  pfVar3 = (float *)FUN_0080273c(iVar1 << 2);
  iVar1 = FUN_0081a0a0(param_1);
  pfVar4 = (float *)FUN_0080273c(iVar1 << 2);
  iVar1 = FUN_0081a0a0(param_1);
  if (-1 < iVar1 + -1) {
    iVar7 = 0;
    do {
      iVar5 = FUN_0086cf88(param_1,iVar7);
      pfVar2[iVar7] = *(float *)(iVar5 + 0xc);
      pfVar3[iVar7] = *(float *)(iVar5 + 0x10);
      pfVar4[iVar7] = *(float *)(iVar5 + 0x14);
      iVar7 = iVar7 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  pfVar8 = (float *)0x0;
  pfVar9 = pfVar4;
  pfVar10 = pfVar3;
  iVar1 = FUN_0081a0a0(param_1);
  piVar6 = FUN_00867694((int *)PTR_DAT_008670c0,'\x01',pfVar2,iVar1,pfVar8,pfVar9,pfVar10);
  FUN_0080275c((int)pfVar2);
  FUN_0080275c((int)pfVar3);
  FUN_0080275c((int)pfVar4);
  return piVar6;
}

