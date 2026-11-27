// 008b9ca0 FUN_008b9ca0 size=381

uint FUN_008b9ca0(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint extraout_EDX;
  uint extraout_EDX_00;
  uint extraout_EDX_01;
  uint extraout_EDX_02;
  bool bVar3;
  uint auStack_58 [13];
  int local_24;
  int local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  int local_10;
  uint local_8;
  
  local_8 = param_1;
  local_18 = 0;
  local_14 = 0;
  do {
    uVar1 = local_14;
    if (0xb < local_14) {
      uVar1 = thunk_FUN_00802898(local_14);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 3);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if ((&DAT_009084cc)[uVar2 * 4] != '\x01') {
      uVar1 = local_18;
      if (0xb < local_18) {
        uVar1 = thunk_FUN_00802898(local_18);
      }
      auStack_58[uVar1] = local_14;
      bVar3 = SCARRY4(local_18,1);
      local_18 = local_18 + 1;
      if (bVar3) {
        thunk_FUN_00802898(uVar1);
      }
    }
    local_14 = local_14 + 1;
  } while (local_14 != 0xc);
  if ((1 < (int)local_18) && (-1 < (int)local_18)) {
    local_20 = local_18 + 1;
    local_10 = 0;
    do {
      uVar1 = local_18 - 2;
      if (SBORROW4(local_18,2)) {
        uVar1 = thunk_FUN_00802898(uVar1);
      }
      if (-1 < (int)uVar1) {
        local_24 = uVar1 + 1;
        local_14 = 0;
        do {
          uVar1 = local_14;
          if (0xb < local_14) {
            uVar1 = thunk_FUN_00802898(local_14);
          }
          uVar1 = auStack_58[uVar1];
          if (0xb < uVar1) {
            uVar1 = thunk_FUN_00802898(uVar1);
          }
          uVar1 = *(uint *)(&DAT_0092cf64 + uVar1 * 4);
          uVar2 = local_14 + 1;
          if (SCARRY4(local_14,1)) {
            uVar1 = thunk_FUN_00802898(uVar1);
            uVar2 = extraout_EDX;
          }
          if (0xb < uVar2) {
            uVar1 = thunk_FUN_00802898(uVar1);
            uVar2 = extraout_EDX_00;
          }
          uVar2 = auStack_58[uVar2];
          if (0xb < uVar2) {
            uVar1 = thunk_FUN_00802898(uVar1);
            uVar2 = extraout_EDX_01;
          }
          if ((int)uVar1 < *(int *)(&DAT_0092cf64 + uVar2 * 4)) {
            uVar1 = local_14;
            if (0xb < local_14) {
              uVar1 = thunk_FUN_00802898(local_14);
            }
            local_1c = auStack_58[uVar1];
            uVar1 = local_14 + 1;
            if (SCARRY4(local_14,1)) {
              uVar1 = thunk_FUN_00802898(uVar1);
            }
            if (0xb < uVar1) {
              uVar1 = thunk_FUN_00802898(uVar1);
            }
            uVar1 = auStack_58[uVar1];
            uVar2 = local_14;
            if (0xb < local_14) {
              uVar1 = thunk_FUN_00802898(uVar1);
              uVar2 = extraout_EDX_02;
            }
            auStack_58[uVar2] = uVar1;
            uVar1 = local_14 + 1;
            if (SCARRY4(local_14,1)) {
              uVar1 = thunk_FUN_00802898(uVar1);
            }
            if (0xb < uVar1) {
              uVar1 = thunk_FUN_00802898(uVar1);
            }
            auStack_58[uVar1] = local_1c;
          }
          local_14 = local_14 + 1;
          local_24 = local_24 + -1;
        } while (local_24 != 0);
      }
      local_10 = local_10 + 1;
      local_20 = local_20 + -1;
    } while (local_20 != 0);
  }
  if (0xb < local_8) {
    local_8 = thunk_FUN_00802898(local_8);
  }
  return auStack_58[local_8];
}

