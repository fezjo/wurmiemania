// 0087413c FUN_0087413c size=55

void FUN_0087413c(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  
  FUN_0085f9e4((undefined4 *)(param_1 + 0x18),param_2);
  if (*PTR_DAT_008c3fd8 != '\0') {
    puVar1 = (undefined4 *)FUN_0080273c(0x10);
    *(undefined4 **)(param_1 + 0x28) = puVar1;
    FUN_0085f9e4(puVar1,param_2);
  }
  return;
}

