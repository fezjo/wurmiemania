// 008b9bd4 FUN_008b9bd4 size=82

int FUN_008b9bd4(void)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  int local_10;
  uint local_c;
  
  local_10 = 0;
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
      bVar3 = SCARRY4(local_10,1);
      local_10 = local_10 + 1;
      if (bVar3) {
        thunk_FUN_00802898(uVar2);
      }
    }
    local_c = local_c + 1;
  } while (local_c != 0xc);
  return local_10;
}

