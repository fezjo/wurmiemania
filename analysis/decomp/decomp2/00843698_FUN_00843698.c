// 00843698 FUN_00843698 size=71

void FUN_00843698(int *param_1,undefined4 param_2,uint param_3,int param_4)

{
  uint local_8;
  
  local_8 = param_3;
  FUN_00804934(param_1);
  (**(code **)(**(int **)(param_4 + -4) + 0xc))(*(int **)(param_4 + -4),&local_8,4);
  if (0 < (int)local_8) {
    FUN_00804f80(param_1,local_8);
    (**(code **)(**(int **)(param_4 + -4) + 0xc))(*(int **)(param_4 + -4),*param_1,local_8);
  }
  return;
}

