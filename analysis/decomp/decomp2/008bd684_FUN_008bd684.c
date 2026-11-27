// 008bd684 FUN_008bd684 size=64

uint FUN_008bd684(void)

{
  uint uVar1;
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
      local_8 = local_c;
    }
    local_c = local_c + 1;
  } while (local_c != 0xc);
  return local_8;
}

