// 008a295c FUN_008a295c size=92

void FUN_008a295c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  uint local_8;
  
  local_8 = 0;
  do {
    uVar1 = local_8;
    if (0x50 < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
      param_3 = extraout_ECX;
    }
    FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),(&DAT_0092d19c)[uVar1],
                 CONCAT31((int3)((uint)param_3 >> 8),1));
    uVar1 = local_8;
    if (0x50 < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
    }
    (**(code **)(*(int *)(&DAT_0092d19c)[uVar1] + -4))((int *)(&DAT_0092d19c)[uVar1],1);
    local_8 = local_8 + 1;
    param_3 = extraout_ECX_00;
  } while (local_8 != 0x51);
  return;
}

