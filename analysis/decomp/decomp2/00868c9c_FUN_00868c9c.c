// 00868c9c FUN_00868c9c size=46

void FUN_00868c9c(int param_1,int param_2)

{
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
  if (param_2 < *(int *)(param_1 + 0xc)) {
    FUN_00802944((undefined4 *)(*(int *)(param_1 + 8) + 4 + param_2 * 4),
                 (undefined4 *)(*(int *)(param_1 + 8) + param_2 * 4),
                 (*(int *)(param_1 + 0xc) - param_2) * 4);
  }
  return;
}

