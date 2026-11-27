// 008b9e20 FUN_008b9e20 size=204

int FUN_008b9e20(void)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  char acStack_14 [4];
  int local_10;
  uint local_c;
  
  local_c = 0;
  do {
    uVar1 = local_c;
    if (3 < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    acStack_14[uVar1] = '\0';
    local_c = local_c + 1;
  } while (local_c != 4);
  local_c = 0;
  do {
    uVar1 = local_c;
    if (0xb < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 3);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    if ((&DAT_009084cc)[uVar2 * 4] != '\x01') {
      uVar1 = local_c;
      if (0xb < local_c) {
        uVar1 = thunk_FUN_00802898(local_c);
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
      acStack_14[uVar1] = '\x01';
    }
    local_c = local_c + 1;
  } while (local_c != 0xc);
  local_10 = 0;
  local_c = 0;
  do {
    uVar1 = local_c;
    if (3 < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    if (acStack_14[uVar1] != '\0') {
      bVar3 = SCARRY4(local_10,1);
      local_10 = local_10 + 1;
      if (bVar3) {
        thunk_FUN_00802898(uVar1);
      }
    }
    local_c = local_c + 1;
  } while (local_c != 4);
  return local_10;
}

