// 008460e8 FUN_008460e8 size=31

void FUN_008460e8(int param_1,int param_2)

{
  undefined4 extraout_ECX;
  
  FUN_00819188(*(int **)(param_1 + 0x30),param_2);
  *(int *)(param_2 + 0x5c) = param_1;
  FUN_00821b5c(param_2,param_1,extraout_ECX);
  return;
}

