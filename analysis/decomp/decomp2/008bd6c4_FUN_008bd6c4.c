// 008bd6c4 FUN_008bd6c4 size=102

uint FUN_008bd6c4(void)

{
  uint uVar1;
  uint uVar2;
  uint local_c;
  uint local_8;
  
  local_8 = 0;
  local_c = 0;
  do {
    uVar1 = local_c;
    if (0xc < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    if (*(char *)((&DAT_00905370)[uVar1] + 4) != '\0') {
      uVar1 = local_c;
      if (0xb < local_c) {
        uVar1 = thunk_FUN_00802898(local_c);
      }
      uVar2 = (uint)((longlong)(int)uVar1 * 3);
      if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 3) {
        uVar2 = thunk_FUN_00802898(uVar2);
      }
      local_8 = (byte)(&DAT_009084d7)[uVar2 * 4] - 1;
      if (SBORROW4((uint)(byte)(&DAT_009084d7)[uVar2 * 4],1)) {
        local_8 = thunk_FUN_00802898(local_8);
      }
    }
    local_c = local_c + 1;
  } while (local_c != 0xc);
  return local_8;
}

