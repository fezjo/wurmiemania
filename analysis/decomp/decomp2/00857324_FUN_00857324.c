// 00857324 FUN_00857324 size=78

void FUN_00857324(int param_1,int param_2)

{
  FUN_008194d0(*(int **)(param_1 + 0x50),param_2);
  FUN_008194d0(*(int **)(param_1 + 0x4c),param_2);
  FUN_0085a120(DAT_008c5bdc);
  if ((*(int *)(*(int *)(param_1 + 0x50) + 8) == 0) && (*(int *)(DAT_008c5bdc + 0x84) != 0)) {
    FUN_00841d3c(*(int **)(DAT_008c5bdc + 0x84));
  }
  return;
}

