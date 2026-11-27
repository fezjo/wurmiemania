// 008289cc FUN_008289cc size=57

void FUN_008289cc(int *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  if (param_1[10] == 0) {
    FUN_00828558((int)param_1);
    param_3 = extraout_ECX;
  }
  iVar1 = param_1[10];
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  if (param_2 != *(int *)(iVar1 + 0xc)) {
    FUN_00828ae0((int)param_1,0,param_3);
    *(int *)(param_1[10] + 0xc) = param_2;
    (**(code **)(*param_1 + 0x10))(param_1,param_1);
  }
  return;
}

