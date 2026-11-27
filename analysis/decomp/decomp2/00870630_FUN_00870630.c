// 00870630 FUN_00870630 size=149

int FUN_00870630(undefined4 *param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  int *piVar2;
  int local_c;
  
  piVar2 = *(int **)(param_1[2] + 0x24);
  iVar1 = (**(code **)*param_1)();
  if (-1 < iVar1 + -1) {
    local_c = 0;
    do {
      if (((param_2 == *piVar2) && (param_3 == piVar2[1])) ||
         ((param_3 == *piVar2 && (param_2 == piVar2[1])))) {
        iVar1 = local_c * 2 + 1;
        FUN_0086ab60(param_1[3],iVar1,param_4);
        return iVar1;
      }
      piVar2 = piVar2 + 2;
      local_c = local_c + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  FUN_0086aad8((int *)param_1[2],param_2,param_3);
  FUN_0086aad8((int *)param_1[3],param_4,0xffffffff);
  iVar1 = (**(code **)*param_1)();
  return iVar1 + -1;
}

