// 008a2734 FUN_008a2734 size=507

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a2734(void)

{
  uint uVar1;
  int iVar2;
  int extraout_EDX;
  uint *extraout_EDX_00;
  uint *puVar3;
  undefined4 *in_FS_OFFSET;
  float10 fVar4;
  undefined4 uStack_120;
  undefined1 *puStack_11c;
  undefined1 *puStack_118;
  uint *local_114;
  byte local_110 [256];
  undefined4 *local_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_118 = local_110 + 0x10c;
  local_114 = (uint *)0x0;
  local_10 = (undefined4 *)0x0;
  puStack_11c = &LAB_008a292f;
  uStack_120 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_120;
  local_8 = 0;
  do {
    uVar1 = local_8;
    if (0xc < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
    }
    if (*(char *)((&DAT_00905370)[uVar1] + 4) != '\0') {
      uVar1 = local_8;
      if (0xc < local_8) {
        uVar1 = thunk_FUN_00802898(local_8);
      }
      if (*(char *)((&DAT_00905370)[uVar1] + 0x11f4) != '\0') {
        fVar4 = (float10)_DAT_008c8a4c;
        uVar1 = local_8;
        if (0xc < local_8) {
          uVar1 = thunk_FUN_00802898(local_8);
        }
        if (fVar4 <= (float10)*(double *)((&DAT_00905370)[uVar1] + 0x1200)) {
          if (0xc < local_8) {
            thunk_FUN_00802898(local_8);
          }
          if (0xc < local_8) {
            thunk_FUN_00802898(local_8);
          }
          if (0xc < local_8) {
            thunk_FUN_00802898(local_8);
          }
          uVar1 = FUN_00802b54();
          if ((int)uVar1 >> 0x1f != extraout_EDX) {
            uVar1 = thunk_FUN_00802898(uVar1);
          }
          local_c = uVar1;
          if ((int)uVar1 < 0) {
            local_c = 0;
          }
          if (0x17 < (int)local_c) {
            local_c = 0x17;
          }
          FUN_00803598(local_c,(char *)local_110);
          FUN_00804b98((int *)&local_10,local_110);
          iVar2 = FUN_00804bf4((int)local_10);
          if (iVar2 < 2) {
            FUN_00804c40((int *)&local_10,(undefined4 *)&DAT_008a2948,local_10);
          }
          FUN_00804c40((int *)&local_114,(undefined4 *)&DAT_008a2954,local_10);
          uVar1 = local_8;
          puVar3 = local_114;
          if (0xc < local_8) {
            uVar1 = thunk_FUN_00802898(local_8);
            puVar3 = extraout_EDX_00;
          }
          FUN_0087783c(*(int *)(*(int *)((&DAT_00905370)[uVar1] + 0x11f0) + 0x90),puVar3);
        }
        else {
          uVar1 = local_8;
          if (0xc < local_8) {
            uVar1 = thunk_FUN_00802898(local_8);
          }
          *(undefined1 *)((&DAT_00905370)[uVar1] + 0x11f4) = 0;
          uVar1 = local_8;
          if (0xc < local_8) {
            uVar1 = thunk_FUN_00802898(local_8);
          }
          (**(code **)(**(int **)((&DAT_00905370)[uVar1] + 0x11f0) + 0x3c))
                    (*(int **)((&DAT_00905370)[uVar1] + 0x11f0),0);
        }
      }
    }
    local_8 = local_8 + 1;
  } while (local_8 != 0xc);
  *in_FS_OFFSET = uStack_120;
  puStack_118 = &LAB_008a2936;
  puStack_11c = (undefined1 *)0x8a2926;
  FUN_00804934((int *)&local_114);
  puStack_11c = (undefined1 *)0x8a292e;
  FUN_00804934((int *)&local_10);
  return;
}

