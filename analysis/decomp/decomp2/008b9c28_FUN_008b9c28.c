// 008b9c28 FUN_008b9c28 size=119

uint FUN_008b9c28(int param_1)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  int local_14;
  uint local_10;
  uint local_c;
  
  local_c = 0xffffffff;
  bVar1 = false;
  local_10 = 0;
  local_14 = param_1;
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
      if ((local_14 == 0) && (!bVar1)) {
        local_c = local_10;
        bVar1 = true;
        uVar3 = local_10;
      }
      if (0 < local_14) {
        bVar4 = SBORROW4(local_14,1);
        local_14 = local_14 + -1;
        if (bVar4) {
          thunk_FUN_00802898(uVar3);
        }
      }
    }
    local_10 = local_10 + 1;
  } while (local_10 != 0xc);
  return local_c;
}

