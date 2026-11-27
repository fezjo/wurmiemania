// 008ba708 FUN_008ba708 size=165

void FUN_008ba708(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 uVar2;
  undefined4 extraout_ECX_02;
  uint local_8;
  
  local_8 = 0;
  do {
    uVar1 = local_8;
    if (0xb < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
      param_3 = extraout_ECX;
    }
    FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),*(undefined4 *)(&DAT_00908d88 + uVar1 * 4),
                 CONCAT31((int3)((uint)param_3 >> 8),1));
    uVar1 = local_8;
    if (0xb < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
    }
    (**(code **)(**(int **)(&DAT_00908d88 + uVar1 * 4) + -4))
              (*(int **)(&DAT_00908d88 + uVar1 * 4),1);
    uVar1 = local_8;
    uVar2 = extraout_ECX_00;
    if (0xb < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
      uVar2 = extraout_ECX_01;
    }
    FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),*(undefined4 *)(&DAT_00908db8 + uVar1 * 4),
                 CONCAT31((int3)((uint)uVar2 >> 8),1));
    uVar1 = local_8;
    if (0xb < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
    }
    (**(code **)(**(int **)(&DAT_00908db8 + uVar1 * 4) + -4))
              (*(int **)(&DAT_00908db8 + uVar1 * 4),1);
    local_8 = local_8 + 1;
    param_3 = extraout_ECX_02;
  } while (local_8 != 0xc);
  return;
}

