// 008091f0 FUN_008091f0 size=60

void FUN_008091f0(undefined *param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = FUN_00809168(&DAT_00809234,param_1);
  if ((iVar1 < 1) || (param_1[iVar1 + -1] != '.')) {
    FUN_00804934(param_2);
  }
  else {
    FUN_00804e54((int)param_1,iVar1,0x7fffffff,param_2);
  }
  return;
}

