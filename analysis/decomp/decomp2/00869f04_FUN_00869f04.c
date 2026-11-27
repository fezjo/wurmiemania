// 00869f04 FUN_00869f04 size=94

void FUN_00869f04(int *param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  
  FUN_008686cc(param_1,(int)param_2);
  uVar1 = (**(code **)(*param_2 + 0xc))();
  if (uVar1 == 0) {
    iVar2 = (**(code **)(*param_2 + 0xc))();
    param_1[2] = iVar2;
    iVar2 = (**(code **)(*param_2 + 0xc))();
    param_1[8] = iVar2;
    (**(code **)(*param_1 + 0x1c))(param_1,param_1[2]);
    if (0 < param_1[2]) {
      (**(code **)(*param_2 + 4))(param_2,param_1[7],param_1[2] * param_1[8]);
      return;
    }
  }
  else {
    FUN_00868744(param_1,uVar1);
  }
  return;
}

