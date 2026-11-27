// 0080277c FUN_0080277c size=77

void FUN_0080277c(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (iVar1 == 0) {
    if (param_2 != 0) {
      iVar1 = (*(code *)PTR_FUN_008c2044)(param_2);
      if (iVar1 == 0) goto LAB_008027ad;
      *param_1 = iVar1;
    }
    return;
  }
  if (param_2 == 0) {
    *param_1 = 0;
    iVar1 = (*(code *)PTR_FUN_008c2048)(iVar1);
    if (iVar1 == 0) {
      return;
    }
    FUN_00802898(CONCAT31((int3)((uint)iVar1 >> 8),2));
    return;
  }
  iVar1 = (*(code *)PTR_FUN_008c204c)(iVar1);
  if (iVar1 != 0) {
    *param_1 = iVar1;
    return;
  }
LAB_008027ad:
  FUN_00802898(1);
  return;
}

