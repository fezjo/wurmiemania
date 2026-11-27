// 008b9eec FUN_008b9eec size=235

uint FUN_008b9eec(int param_1)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  char acStack_14 [4];
  uint local_10;
  uint local_c;
  int local_8;
  
  local_8 = param_1;
  local_c = 0xffffffff;
  local_10 = 0;
  do {
    uVar2 = local_10;
    if (3 < local_10) {
      uVar2 = thunk_FUN_00802898(local_10);
    }
    acStack_14[uVar2] = '\0';
    local_10 = local_10 + 1;
  } while (local_10 != 4);
  local_10 = 0;
  do {
    uVar2 = local_10;
    if (0xb < local_10) {
      uVar2 = thunk_FUN_00802898(local_10);
    }
    uVar3 = (uint)((longlong)(int)uVar2 * 3);
    if ((longlong)(int)uVar3 != (longlong)(int)uVar2 * 3) {
      uVar3 = thunk_FUN_00802898(uVar3);
    }
    if ((&DAT_009084cc)[uVar3 * 4] != '\x01') {
      uVar2 = local_10;
      if (0xb < local_10) {
        uVar2 = thunk_FUN_00802898(local_10);
      }
      uVar3 = (uint)((longlong)(int)uVar2 * 3);
      if ((longlong)(int)uVar3 != (longlong)(int)uVar2 * 3) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      uVar2 = (byte)(&DAT_009084d7)[uVar3 * 4] - 1;
      if (SBORROW4((uint)(byte)(&DAT_009084d7)[uVar3 * 4],1)) {
        uVar2 = thunk_FUN_00802898(uVar2);
      }
      if (3 < uVar2) {
        uVar2 = thunk_FUN_00802898(uVar2);
      }
      acStack_14[uVar2] = '\x01';
    }
    local_10 = local_10 + 1;
  } while (local_10 != 0xc);
  bVar1 = false;
  local_10 = 0;
  do {
    uVar2 = local_10;
    if (3 < local_10) {
      uVar2 = thunk_FUN_00802898(local_10);
    }
    if (acStack_14[uVar2] != '\0') {
      if ((local_8 == 0) && (!bVar1)) {
        local_c = local_10;
        bVar1 = true;
        uVar2 = local_10;
      }
      if (0 < local_8) {
        bVar4 = SBORROW4(local_8,1);
        local_8 = local_8 + -1;
        if (bVar4) {
          thunk_FUN_00802898(uVar2);
        }
      }
    }
    local_10 = local_10 + 1;
  } while (local_10 != 4);
  return local_c;
}

