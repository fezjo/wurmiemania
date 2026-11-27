// 0086f624 FUN_0086f624 size=147

void FUN_0086f624(int *param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  int local_14;
  
  if (param_2 == (undefined4 *)0x0) {
    FUN_0086fb7c((int)param_1);
  }
  else {
    iVar1 = FUN_00803acc(param_2);
    iVar2 = FUN_00803acc(param_1);
    if (iVar1 == iVar2) {
      FUN_0086fb7c((int)param_1);
      FUN_0081951c((undefined4 *)param_1[2],*(int *)(param_2[2] + 8));
      iVar1 = param_2[3];
      if (-1 < iVar1 + -1) {
        local_14 = 0;
        do {
          puVar3 = (undefined4 *)FUN_00819334((undefined4 *)param_2[2],local_14);
          iVar2 = FUN_00803acc(puVar3);
          piVar4 = (int *)(**(code **)(iVar2 + 0x18))(iVar2,1,param_1);
          (**(code **)(*piVar4 + 8))(piVar4,puVar3);
          local_14 = local_14 + 1;
          iVar1 = iVar1 + -1;
        } while (iVar1 != 0);
      }
    }
    else {
      FUN_0081995c(param_1,param_2);
    }
  }
  param_1[3] = *(int *)(param_1[2] + 8);
  return;
}

