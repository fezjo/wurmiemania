// 00893880 FUN_00893880 size=124

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00893880(int param_1,double *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  
  if ((*(char *)(param_1 + 0x79) == '\0') && (_DAT_008938fc < *(float *)(param_1 + 0x5c))) {
    FUN_0089391c(param_1,param_2,param_3,*(float *)(param_1 + 0x50),(float)*(int *)(param_1 + 0x48),
                 *(float *)(param_1 + 0x5c),
                 (double)((ABS(*(float *)(param_1 + 0x70)) + _DAT_00893900) * (float)*param_2));
  }
  iVar5 = *(int *)(*(int *)(param_1 + 0x30) + 8);
  if (-1 < iVar5 + -1) {
    iVar4 = 0;
    do {
      uVar1 = FUN_00819334(*(undefined4 **)(param_1 + 0x30),iVar4);
      iVar2 = FUN_00819334(*(undefined4 **)(param_1 + 0x30),iVar4);
      piVar3 = (int *)FUN_0087ed98(iVar2);
      (**(code **)(*piVar3 + 0x34))(piVar3,uVar1);
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  return;
}

