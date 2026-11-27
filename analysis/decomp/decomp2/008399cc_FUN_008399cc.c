// 008399cc FUN_008399cc size=85

void FUN_008399cc(int *param_1,int param_2,int *param_3)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_1,(int)PTR_LAB_008364a4);
  if ((char)uVar1 == '\0') {
    FUN_0083a4f4((int)param_1,*(char *)((int)param_1 + 0x57),'\0');
  }
  if (param_2 == param_1[0xc]) {
    FUN_00839a7c(param_1,param_3);
  }
  else {
    FUN_0083b2f8((int)param_1,param_3);
  }
  if ((param_2 == 0) || (param_2 == -1)) {
    (**(code **)(*param_1 + 0x68))(param_1,0);
  }
  return;
}

