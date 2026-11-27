// 00852b6c FUN_00852b6c size=146

void FUN_00852b6c(int param_1,int *param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int iVar6;
  int local_14;
  
  uVar2 = FUN_00803d10(param_2,(int)PTR_LAB_00835f54);
  if ((char)uVar2 == '\0') {
    iVar3 = FUN_0083d5b8(param_1);
    local_14 = -1;
    iVar4 = FUN_008220b0(param_1);
    if (-1 < iVar4 + -1) {
      iVar6 = 0;
      do {
        piVar5 = (int *)FUN_00822084(param_1,iVar6);
        cVar1 = FUN_00803d80(piVar5,extraout_EDX,extraout_ECX);
        if ((cVar1 == '\0') && (local_14 = local_14 + 1, local_14 == param_3 - iVar3)) {
          FUN_008220c0((int)param_2,iVar6);
          return;
        }
        iVar6 = iVar6 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  else {
    FUN_00840e04(param_1,param_2,param_3);
  }
  return;
}

