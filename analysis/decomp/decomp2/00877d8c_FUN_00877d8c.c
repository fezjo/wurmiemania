// 00877d8c FUN_00877d8c size=196

void FUN_00877d8c(int *param_1,int *param_2)

{
  undefined4 uVar1;
  int *piVar2;
  
  if ((param_2 == (int *)0x0) ||
     (uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_008736f0), (char)uVar1 == '\0')) {
    FUN_0081995c(param_1,param_2);
    return;
  }
  if (param_2[7] == 0) {
    FUN_0080de98(param_1 + 7);
  }
  else {
    uVar1 = FUN_00877738((int)param_2);
    piVar2 = (int *)FUN_00877738((int)param_1);
    (**(code **)(*piVar2 + 8))(piVar2,uVar1);
  }
  (**(code **)(*(int *)param_1[6] + 8))((int *)param_1[6],param_2[6]);
  *(char *)(param_1 + 8) = (char)param_2[8];
  *(char *)(param_1 + 0xd) = (char)param_2[0xd];
  if (param_2[9] == 0) {
    FUN_0080de98(param_1 + 9);
  }
  else {
    piVar2 = (int *)FUN_008777a4((int)param_1);
    (**(code **)(*piVar2 + 8))(piVar2,param_2[9]);
  }
  *(undefined1 *)((int)param_1 + 0x35) = *(undefined1 *)((int)param_2 + 0x35);
  param_1[0xb] = param_2[0xb];
  FUN_0087783c((int)param_1,(uint *)param_2[0xc]);
  uVar1 = FUN_0087791c((int)param_2);
  piVar2 = (int *)FUN_0087791c((int)param_1);
  (**(code **)(*piVar2 + 8))(piVar2,uVar1);
  (**(code **)(*param_1 + 0x10))(param_1,param_1);
  return;
}

