// 0085dacc FUN_0085dacc size=96

bool FUN_0085dacc(int param_1,uint param_2,undefined4 *param_3)

{
  int iVar1;
  bool bVar2;
  
  FUN_0080315c(param_3,param_2,0);
  if (*(int *)(param_1 + 0x2024) == 0) {
    bVar2 = false;
  }
  else {
    iVar1 = (**(code **)(**(int **)(param_1 + 0x2024) + 0x24))();
    if ((iVar1 == -0x7ff8ffe2) || (iVar1 == -0x7ff8fff4)) {
      (**(code **)(**(int **)(param_1 + 0x2024) + 0x1c))();
      iVar1 = (**(code **)(**(int **)(param_1 + 0x2024) + 0x24))();
    }
    bVar2 = iVar1 == 0;
  }
  return bVar2;
}

