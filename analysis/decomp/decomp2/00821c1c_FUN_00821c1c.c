// 00821c1c FUN_00821c1c size=37

void FUN_00821c1c(int param_1,int param_2)

{
  *(undefined4 *)(param_2 + 4) = 0;
  FUN_008194d0(*(int **)(param_1 + 0x10),param_2);
  if ((*(int **)(param_1 + 0x10))[2] == 0) {
    FUN_00803b84(*(int **)(param_1 + 0x10));
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  return;
}

