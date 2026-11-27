// 0089f518 FUN_0089f518 size=83

uint FUN_0089f518(void)

{
  uint uVar1;
  uint local_10;
  uint local_c;
  
  local_10 = 0;
  local_c = 0;
  do {
    uVar1 = local_c;
    if (0xff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    if ((&DAT_009053a4)[uVar1] != '\0') {
      local_10 = local_c;
    }
    local_c = local_c + 1;
  } while (local_c != 0x100);
  if (0xff < local_10) {
    local_10 = thunk_FUN_00802898(local_10);
  }
  return local_10;
}

