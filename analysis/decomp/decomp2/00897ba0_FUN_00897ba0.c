// 00897ba0 FUN_00897ba0 size=81

undefined1 FUN_00897ba0(uint param_1)

{
  uint uVar1;
  uint extraout_EDX;
  uint uVar2;
  uint local_10;
  undefined1 local_9;
  
  local_9 = 0;
  local_10 = 0;
  do {
    uVar1 = local_10;
    if (6 < local_10) {
      uVar1 = thunk_FUN_00802898(local_10);
    }
    uVar2 = param_1;
    if (0xc < param_1) {
      uVar1 = thunk_FUN_00802898(uVar1);
      uVar2 = extraout_EDX;
    }
    if (*(char *)((&DAT_00905370)[uVar2] + 0x168 + uVar1) != '\0') {
      local_9 = 1;
    }
    local_10 = local_10 + 1;
  } while (local_10 != 7);
  return local_9;
}

