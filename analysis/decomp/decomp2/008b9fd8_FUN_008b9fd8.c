// 008b9fd8 FUN_008b9fd8 size=503

uint FUN_008b9fd8(uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint extraout_EDX;
  uint extraout_EDX_00;
  uint extraout_EDX_01;
  uint extraout_EDX_02;
  bool bVar3;
  uint auStack_3c [5];
  int local_28;
  int local_24;
  uint local_20;
  uint local_1c;
  char acStack_18 [4];
  int local_14;
  uint local_10;
  uint local_8;
  
  local_8 = param_1;
  local_10 = 0;
  do {
    uVar1 = local_10;
    if (3 < local_10) {
      uVar1 = thunk_FUN_00802898(local_10);
    }
    acStack_18[uVar1] = '\0';
    local_10 = local_10 + 1;
  } while (local_10 != 4);
  local_10 = 0;
  do {
    uVar1 = local_10;
    if (0xb < local_10) {
      uVar1 = thunk_FUN_00802898(local_10);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 3);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if ((&DAT_009084cc)[uVar2 * 4] != '\x01') {
      uVar1 = local_10;
      if (0xb < local_10) {
        uVar1 = thunk_FUN_00802898(local_10);
      }
      uVar2 = (uint)((longlong)(int)uVar1 * 3);
      if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
        uVar2 = thunk_FUN_00802898(uVar2);
      }
      uVar1 = (byte)(&DAT_009084d7)[uVar2 * 4] - 1;
      if (SBORROW4((uint)(byte)(&DAT_009084d7)[uVar2 * 4],1)) {
        uVar1 = thunk_FUN_00802898(uVar1);
      }
      if (3 < uVar1) {
        uVar1 = thunk_FUN_00802898(uVar1);
      }
      acStack_18[uVar1] = '\x01';
    }
    local_10 = local_10 + 1;
  } while (local_10 != 0xc);
  local_20 = 0;
  local_10 = 0;
  do {
    uVar1 = local_10;
    if (3 < local_10) {
      uVar1 = thunk_FUN_00802898(local_10);
    }
    if (acStack_18[uVar1] != '\0') {
      uVar1 = local_20;
      if (3 < local_20) {
        uVar1 = thunk_FUN_00802898(local_20);
      }
      auStack_3c[uVar1] = local_10;
      bVar3 = SCARRY4(local_20,1);
      local_20 = local_20 + 1;
      if (bVar3) {
        thunk_FUN_00802898(uVar1);
      }
    }
    local_10 = local_10 + 1;
  } while (local_10 != 4);
  if ((1 < (int)local_20) && (-1 < (int)local_20)) {
    local_24 = local_20 + 1;
    local_14 = 0;
    do {
      uVar1 = local_20 - 2;
      if (SBORROW4(local_20,2)) {
        uVar1 = thunk_FUN_00802898(uVar1);
      }
      if (-1 < (int)uVar1) {
        local_28 = uVar1 + 1;
        local_10 = 0;
        do {
          uVar1 = local_10;
          if (3 < local_10) {
            uVar1 = thunk_FUN_00802898(local_10);
          }
          uVar1 = auStack_3c[uVar1];
          if (3 < uVar1) {
            uVar1 = thunk_FUN_00802898(uVar1);
          }
          uVar1 = *(uint *)(&DAT_0092cf98 + uVar1 * 4);
          uVar2 = local_10 + 1;
          if (SCARRY4(local_10,1)) {
            uVar1 = thunk_FUN_00802898(uVar1);
            uVar2 = extraout_EDX;
          }
          if (3 < uVar2) {
            uVar1 = thunk_FUN_00802898(uVar1);
            uVar2 = extraout_EDX_00;
          }
          uVar2 = auStack_3c[uVar2];
          if (3 < uVar2) {
            uVar1 = thunk_FUN_00802898(uVar1);
            uVar2 = extraout_EDX_01;
          }
          if ((int)uVar1 < *(int *)(&DAT_0092cf98 + uVar2 * 4)) {
            uVar1 = local_10;
            if (3 < local_10) {
              uVar1 = thunk_FUN_00802898(local_10);
            }
            local_1c = auStack_3c[uVar1];
            uVar1 = local_10 + 1;
            if (SCARRY4(local_10,1)) {
              uVar1 = thunk_FUN_00802898(uVar1);
            }
            if (3 < uVar1) {
              uVar1 = thunk_FUN_00802898(uVar1);
            }
            uVar1 = auStack_3c[uVar1];
            uVar2 = local_10;
            if (3 < local_10) {
              uVar1 = thunk_FUN_00802898(uVar1);
              uVar2 = extraout_EDX_02;
            }
            auStack_3c[uVar2] = uVar1;
            uVar1 = local_10 + 1;
            if (SCARRY4(local_10,1)) {
              uVar1 = thunk_FUN_00802898(uVar1);
            }
            if (3 < uVar1) {
              uVar1 = thunk_FUN_00802898(uVar1);
            }
            auStack_3c[uVar1] = local_1c;
          }
          local_10 = local_10 + 1;
          local_28 = local_28 + -1;
        } while (local_28 != 0);
      }
      local_14 = local_14 + 1;
      local_24 = local_24 + -1;
    } while (local_24 != 0);
  }
  if (3 < local_8) {
    local_8 = thunk_FUN_00802898(local_8);
  }
  return auStack_3c[local_8];
}

