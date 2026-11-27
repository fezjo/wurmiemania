// 0086fa9c FUN_0086fa9c size=138

void FUN_0086fa9c(int *param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = (**(code **)(*param_1 + 0x10))();
  uVar3 = thunk_FUN_00803db4(*param_2,iVar2);
  if ((char)uVar3 == '\0') {
    FUN_00804914("Assertion failure");
  }
  uVar3 = FUN_00803acc(param_2);
  cVar1 = (**(code **)(*param_1 + 0x14))(param_1,uVar3);
  if (cVar1 == '\0') {
    FUN_00804914("Assertion failure");
  }
  if (param_2[1] != 0) {
    FUN_008194d0(*(int **)(param_2[1] + 8),(int)param_2);
    *(undefined4 *)(param_2[1] + 0xc) = *(undefined4 *)(*(int *)(param_2[1] + 8) + 8);
  }
  param_2[1] = (int)param_1;
  FUN_00819188((int *)param_1[2],(int)param_2);
  param_1[3] = *(int *)(param_1[2] + 8);
  return;
}

