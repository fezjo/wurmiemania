// 0089e114 FUN_0089e114 size=528

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089e114(int param_1)

{
  bool bVar1;
  uint uVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  uint local_10;
  
  bVar1 = false;
  if ((*(char *)(param_1 + 0x70) == '\b') || (*(char *)(param_1 + 0x70) == '\r')) {
    local_10 = 0;
    do {
      uVar2 = local_10;
      if (4 < local_10) {
        uVar2 = thunk_FUN_00802898(local_10);
      }
      if ((*(char *)(param_1 + 0x200 + uVar2) != '\0') && (!bVar1)) {
        bVar1 = true;
        uVar2 = local_10;
        if (4 < local_10) {
          uVar2 = thunk_FUN_00802898(local_10);
        }
        *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_1 + 0x208 + uVar2 * 8);
        *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0x20c + uVar2 * 8);
        uVar2 = local_10;
        if (4 < local_10) {
          uVar2 = thunk_FUN_00802898(local_10);
        }
        *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(param_1 + 0x208 + uVar2 * 8);
        *(undefined4 *)(param_1 + 0x34) = *(undefined4 *)(param_1 + 0x20c + uVar2 * 8);
        uVar2 = local_10;
        if (4 < local_10) {
          uVar2 = thunk_FUN_00802898(local_10);
        }
        *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x230 + uVar2 * 8);
        *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0x234 + uVar2 * 8);
        uVar2 = local_10;
        if (4 < local_10) {
          uVar2 = thunk_FUN_00802898(local_10);
        }
        *(undefined4 *)(param_1 + 0x38) = *(undefined4 *)(param_1 + 0x230 + uVar2 * 8);
        *(undefined4 *)(param_1 + 0x3c) = *(undefined4 *)(param_1 + 0x234 + uVar2 * 8);
        uVar2 = local_10;
        if (4 < local_10) {
          uVar2 = thunk_FUN_00802898(local_10);
        }
        *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(param_1 + 600 + uVar2 * 8);
        *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(param_1 + 0x25c + uVar2 * 8);
        uVar2 = local_10;
        if (4 < local_10) {
          uVar2 = thunk_FUN_00802898(local_10);
        }
        *(undefined1 *)(param_1 + 0x200 + uVar2) = 0;
      }
      local_10 = local_10 + 1;
    } while (local_10 != 5);
  }
  if (!bVar1) {
    *(undefined1 *)(param_1 + 4) = 0;
    (**(code **)(**(int **)(param_1 + 0x11f0) + 0x3c))(*(int **)(param_1 + 0x11f0),0);
    *(undefined1 *)(param_1 + 0x11f4) = 0;
    *(undefined1 *)(*(int *)(param_1 + 0x120c) + 0x78) = 1;
    *(undefined1 *)(*(int *)(param_1 + 0x1210) + 0x78) = 1;
    FUN_0086cdb8(*(int **)(*(int *)(param_1 + 0x1e4) + 0x44),0,extraout_ECX,
                 (int)((float)*(double *)(param_1 + 0x20) + _DAT_0089e324));
    FUN_0086cdb8(*(int **)(*(int *)(param_1 + 0x1e4) + 0x44),1,extraout_ECX_00,
                 (int)((float)*(double *)(param_1 + 0x28) + _DAT_0089e324 + _DAT_0089e328));
    (**(code **)(**(int **)(param_1 + 0x1e4) + 0x3c))(*(int **)(param_1 + 0x1e4),1);
    *(undefined4 *)(param_1 + 0x1f8) = 0;
    *(undefined4 *)(param_1 + 0x1fc) = 0;
    FUN_008c0674((uint *)"death.mp3");
  }
  return;
}

