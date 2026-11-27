// 008c15e4 FUN_008c15e4 size=67

undefined1 FUN_008c15e4(void)

{
  uint uVar1;
  uint local_c;
  
  local_c = 0;
  while( true ) {
    uVar1 = local_c;
    if (0x50 < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    if ((&DAT_0092d2e0)[uVar1] == '\0') break;
    local_c = local_c + 1;
    if (local_c == 0x51) {
      return 0;
    }
  }
  DAT_0092d338 = local_c;
  return 1;
}

