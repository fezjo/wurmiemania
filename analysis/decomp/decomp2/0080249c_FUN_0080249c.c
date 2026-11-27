// 0080249c FUN_0080249c size=474

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0080249c(int param_1,int param_2)

{
  uint uVar1;
  byte *pbVar2;
  undefined4 uVar3;
  uint *puVar4;
  uint *puVar5;
  uint uVar6;
  uint uVar7;
  uint local_18;
  int local_14;
  
  uVar6 = param_2 + 7U & 0xfffffffc;
  if ((int)uVar6 < 0xc) {
    uVar6 = 0xc;
  }
  puVar5 = (uint *)(param_1 + -4);
  uVar7 = *puVar5 & 0x7ffffffc;
  pbVar2 = (byte *)((int)puVar5 + uVar7);
  if (uVar7 == uVar6) {
    uVar3 = CONCAT31((int3)((uint)pbVar2 >> 8),1);
  }
  else if ((int)uVar6 < (int)uVar7) {
    local_18 = uVar7 - uVar6;
    if (pbVar2 == DAT_008c561c) {
      DAT_008c561c = DAT_008c561c + -local_18;
      DAT_008c5618 = DAT_008c5618 + local_18;
      if (DAT_008c5618 < 0xc) {
        DAT_008c561c = DAT_008c561c + local_18;
        DAT_008c5618 = DAT_008c5618 - local_18;
        uVar6 = uVar7;
      }
    }
    else {
      if ((*pbVar2 & 2) == 0) {
        local_18 = local_18 + *(int *)(pbVar2 + 8);
        FUN_00801c20((int *)pbVar2);
      }
      if ((int)local_18 < 0xc) {
        uVar6 = uVar7;
      }
      else {
        *(uint *)((int)puVar5 + uVar6) = local_18 | 2;
        FUN_00801ce4((int)((uint *)((int)puVar5 + uVar6) + 1));
      }
    }
LAB_00802656:
    _DAT_008c55b4 = _DAT_008c55b4 + (uVar6 - uVar7);
    uVar7 = *puVar5;
    *puVar5 = uVar6 | uVar7 & 0x80000003;
    uVar3 = CONCAT31((int3)((uVar7 & 0x80000003) >> 8),1);
  }
  else {
    do {
      local_14 = uVar6 - uVar7;
      if ((byte *)((int)puVar5 + uVar7) == DAT_008c561c) {
        if (local_14 <= DAT_008c5618) {
          DAT_008c5618 = DAT_008c5618 - local_14;
          DAT_008c561c = DAT_008c561c + local_14;
          if (DAT_008c5618 < 0xc) {
            DAT_008c561c = DAT_008c561c + DAT_008c5618;
            uVar6 = uVar6 + DAT_008c5618;
            DAT_008c5618 = 0;
          }
          _DAT_008c55b4 = _DAT_008c55b4 + (uVar6 - uVar7);
          uVar7 = *puVar5;
          *puVar5 = uVar6 | uVar7 & 0x80000003;
          return CONCAT31((int3)((uVar7 & 0x80000003) >> 8),1);
        }
        FUN_00801f10();
      }
      puVar4 = (uint *)((int)puVar5 + uVar7);
      if ((*puVar4 & 2) == 0) {
        uVar1 = puVar4[2];
        if (local_14 <= (int)uVar1) {
          FUN_00801c20((int *)puVar4);
          uVar1 = uVar1 - local_14;
          if ((int)uVar1 < 0xc) {
            uVar6 = uVar6 + uVar1;
            *(uint *)((int)puVar5 + uVar6) = *(uint *)((int)puVar5 + uVar6) & 0xfffffffe;
          }
          else {
            FUN_00801e88((uint *)((int)puVar5 + uVar6),uVar1);
          }
          goto LAB_00802656;
        }
        puVar4 = (uint *)((int)puVar4 + uVar1);
        local_14 = local_14 - uVar1;
      }
    } while (((*puVar4 & 0x80000000) != 0) &&
            (uVar3 = FUN_00802014((byte *)((*puVar4 & 0x7ffffffc) + (int)puVar4),local_14),
            (char)uVar3 != '\0'));
    uVar3 = 0;
  }
  return uVar3;
}

