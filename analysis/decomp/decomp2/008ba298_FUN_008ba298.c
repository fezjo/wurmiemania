// 008ba298 FUN_008ba298 size=75

int FUN_008ba298(void)

{
  uint uVar1;
  bool bVar2;
  int local_10;
  uint local_c;
  
  local_10 = 0;
  local_c = 0;
  do {
    uVar1 = local_c;
    if (0xc < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    if (*(char *)((&DAT_00905370)[uVar1] + 4) != '\0') {
      bVar2 = SCARRY4(local_10,1);
      local_10 = local_10 + 1;
      if (bVar2) {
        thunk_FUN_00802898((&DAT_00905370)[uVar1]);
      }
    }
    local_c = local_c + 1;
  } while (local_c != 0xc);
  return local_10;
}

