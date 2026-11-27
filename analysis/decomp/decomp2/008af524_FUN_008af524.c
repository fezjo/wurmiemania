// 008af524 FUN_008af524 size=68

undefined1 FUN_008af524(void)

{
  uint uVar1;
  uint uVar2;
  uint local_c;
  undefined1 local_5;
  
  local_5 = 0;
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
    if ((&DAT_009084cc)[uVar2 * 4] == '\x02') {
      local_5 = 1;
    }
    local_c = local_c + 1;
  } while (local_c != 0xc);
  return local_5;
}

