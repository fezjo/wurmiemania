// 0080304c FUN_0080304c size=27

void FUN_0080304c(byte *param_1,byte *param_2,byte param_3)

{
  if (*param_2 < param_3) {
    param_3 = *param_2;
  }
  *param_1 = param_3;
  FUN_00802944((undefined4 *)(param_2 + 1),(undefined4 *)(param_1 + 1),(uint)param_3);
  return;
}

