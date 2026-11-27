// 0085f754 FUN_0085f754 size=301

void FUN_0085f754(int param_1)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  bool bVar7;
  byte bVar8;
  undefined4 local_20;
  undefined1 local_1c [4];
  undefined4 local_18;
  undefined1 auStack_14 [4];
  
  bVar8 = 0;
  local_20 = DAT_0085f884;
  local_1c[0] = DAT_0085f888;
  iVar6 = *(int *)(*(int *)(param_1 + 0x34) + 8);
  if (-1 < iVar6 + -1) {
    iVar4 = 0;
    do {
      piVar2 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0x34),iVar4);
      (**(code **)(*piVar2 + 0x1c))();
      iVar3 = FUN_00819334(*(undefined4 **)(param_1 + 0x34),iVar4);
      if (*(char *)(iVar3 + 4) != '\0') {
        local_18 = local_20;
        auStack_14[(uint)bVar8 * -8] = local_1c[(uint)bVar8 * -8];
        iVar3 = FUN_00819334(*(undefined4 **)(param_1 + 0x34),iVar4);
        FUN_008036bc((byte *)&local_18,(byte *)(iVar3 + 0x2038),'\x05');
        local_20 = local_18;
        local_1c[0] = auStack_14[0];
      }
      iVar4 = iVar4 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  uVar5 = 0;
  do {
    bVar1 = (byte)uVar5;
    bVar7 = bVar1 < 0x27;
    if (bVar1 < 0x28) {
      bVar7 = ((byte)local_1c[((int)(uVar5 & 0x7f) >> 3) + -4] >> (uVar5 & 7) & 1) != 0;
    }
    if (bVar7) {
      bVar7 = bVar1 < 0x27;
      if (bVar1 < 0x28) {
        bVar7 = (*(byte *)(param_1 + 0x4c + ((int)(uVar5 & 0x7f) >> 3)) >> (uVar5 & 7) & 1) != 0;
      }
      if (!bVar7) {
        local_18 = *(undefined4 *)(param_1 + 0x51);
        auStack_14[(uint)bVar8 * -8] = *(undefined1 *)(param_1 + 0x55 + (uint)bVar8 * -8);
        if (bVar1 < 0x28) {
          local_1c[((int)(uVar5 & 0x7f) >> 3) + 4] =
               local_1c[((int)(uVar5 & 0x7f) >> 3) + 4] | '\x01' << (uVar5 & 7);
        }
        *(undefined4 *)(param_1 + 0x51) = local_18;
        *(undefined1 *)(param_1 + 0x55) = auStack_14[0];
      }
    }
    bVar7 = bVar1 < 0x27;
    if (bVar1 < 0x28) {
      bVar7 = ((byte)local_1c[((int)(uVar5 & 0x7f) >> 3) + -4] >> (uVar5 & 7) & 1) != 0;
    }
    if (!bVar7) {
      bVar7 = bVar1 < 0x27;
      if (bVar1 < 0x28) {
        bVar7 = (*(byte *)(param_1 + 0x4c + ((int)(uVar5 & 0x7f) >> 3)) >> (uVar5 & 7) & 1) != 0;
      }
      if (bVar7) {
        local_18 = *(undefined4 *)(param_1 + 0x51);
        auStack_14[(uint)bVar8 * -8] = *(undefined1 *)(param_1 + 0x55 + (uint)bVar8 * -8);
        if (bVar1 < 0x28) {
          local_1c[((int)(uVar5 & 0x7f) >> 3) + 4] =
               local_1c[((int)(uVar5 & 0x7f) >> 3) + 4] & ~('\x01' << (uVar5 & 7));
        }
        *(undefined4 *)(param_1 + 0x51) = local_18;
        *(undefined1 *)(param_1 + 0x55) = auStack_14[0];
      }
    }
    uVar5 = uVar5 + 1;
  } while ((char)uVar5 != '$');
  *(undefined4 *)(param_1 + 0x4c) = local_20;
  *(undefined1 *)(param_1 + 0x50) = local_1c[0];
  return;
}

