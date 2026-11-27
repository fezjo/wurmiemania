// 00868d70 FUN_00868d70 size=74

void FUN_00868d70(int param_1,int param_2,undefined4 param_3)

{
  if (*(int *)(param_1 + 0x10) == *(int *)(param_1 + 0xc)) {
    FUN_00868de4(param_1,*(int *)(param_1 + 0x10) + *(int *)(param_1 + 0x14));
  }
  if (param_2 < *(int *)(param_1 + 0xc)) {
    FUN_00802944((undefined4 *)(*(int *)(param_1 + 8) + param_2 * 4),
                 (undefined4 *)(*(int *)(param_1 + 8) + 4 + param_2 * 4),
                 (*(int *)(param_1 + 0xc) - param_2) * 4);
  }
  *(undefined4 *)(*(int *)(param_1 + 8) + param_2 * 4) = param_3;
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  return;
}

