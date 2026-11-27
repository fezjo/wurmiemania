// 008972e8 FUN_008972e8 size=576

void FUN_008972e8(int *param_1,char param_2)

{
  int *piVar1;
  uint uVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 uVar3;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  char extraout_DL;
  uint local_10;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),piVar1[0x485],
               CONCAT31((int3)((uint)extraout_ECX >> 8),1));
  FUN_00803b84((int *)piVar1[0x485]);
  FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),piVar1[0x486],
               CONCAT31((int3)((uint)extraout_ECX_00 >> 8),1));
  FUN_00803b84((int *)piVar1[0x486]);
  FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),piVar1[0x1d],
               CONCAT31((int3)((uint)extraout_ECX_01 >> 8),1));
  (**(code **)(*(int *)piVar1[0x1d] + -4))((int *)piVar1[0x1d],1);
  FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),piVar1[0x79],
               CONCAT31((int3)((uint)extraout_ECX_02 >> 8),1));
  (**(code **)(*(int *)piVar1[0x79] + -4))((int *)piVar1[0x79],1);
  FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),piVar1[0x3b6],
               CONCAT31((int3)((uint)extraout_ECX_03 >> 8),1));
  (**(code **)(*(int *)piVar1[0x3b6] + -4))((int *)piVar1[0x3b6],1);
  local_10 = 0;
  uVar3 = extraout_ECX_04;
  do {
    uVar2 = local_10;
    if (6 < local_10) {
      uVar2 = thunk_FUN_00802898(local_10);
      uVar3 = extraout_ECX_05;
    }
    FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),piVar1[uVar2 + 0x29],
                 CONCAT31((int3)((uint)uVar3 >> 8),1));
    uVar2 = local_10;
    if (6 < local_10) {
      uVar2 = thunk_FUN_00802898(local_10);
    }
    (**(code **)(*(int *)piVar1[uVar2 + 0x29] + -4))((int *)piVar1[uVar2 + 0x29],1);
    local_10 = local_10 + 1;
    uVar3 = extraout_ECX_06;
  } while (local_10 != 7);
  local_10 = 0;
  do {
    uVar2 = local_10;
    if (3 < local_10) {
      uVar2 = thunk_FUN_00802898(local_10);
      uVar3 = extraout_ECX_07;
    }
    FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),piVar1[uVar2 + 0x5f],
                 CONCAT31((int3)((uint)uVar3 >> 8),1));
    uVar2 = local_10;
    if (3 < local_10) {
      uVar2 = thunk_FUN_00802898(local_10);
    }
    (**(code **)(*(int *)piVar1[uVar2 + 0x5f] + -4))((int *)piVar1[uVar2 + 0x5f],1);
    local_10 = local_10 + 1;
    uVar3 = extraout_ECX_08;
  } while (local_10 != 4);
  local_10 = 0;
  do {
    uVar2 = local_10;
    if (0x40 < local_10) {
      uVar2 = thunk_FUN_00802898(local_10);
      uVar3 = extraout_ECX_09;
    }
    FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),piVar1[uVar2 + 0xb5],
                 CONCAT31((int3)((uint)uVar3 >> 8),1));
    uVar2 = local_10;
    if (0x40 < local_10) {
      uVar2 = thunk_FUN_00802898(local_10);
    }
    (**(code **)(*(int *)piVar1[uVar2 + 0xb5] + -4))((int *)piVar1[uVar2 + 0xb5],1);
    local_10 = local_10 + 1;
    uVar3 = extraout_ECX_10;
  } while (local_10 != 0x41);
  FUN_00803d80(*(int **)(DAT_008c87b4 + 0x310),piVar1[0x47c],
               CONCAT31((int3)((uint)extraout_ECX_10 >> 8),1));
  (**(code **)(*(int *)piVar1[0x47c] + -4))((int *)piVar1[0x47c],1);
  if ('\0' < extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

