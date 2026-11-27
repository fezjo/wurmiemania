// 008bd834 FUN_008bd834 size=72

void FUN_008bd834(void)

{
  uint uVar1;
  uint uVar2;
  uint extraout_EDX;
  uint local_8;
  
  local_8 = 0;
  do {
    uVar1 = local_8;
    if (0xc < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
    }
    uVar2 = FUN_008bd72c(*(uint *)((&DAT_00905370)[uVar1] + 0x4c));
    uVar1 = local_8;
    if (0xc < local_8) {
      uVar2 = thunk_FUN_00802898(uVar2);
      uVar1 = extraout_EDX;
    }
    *(uint *)((&DAT_00905370)[uVar1] + 0x50) = uVar2;
    local_8 = local_8 + 1;
  } while (local_8 != 0xd);
  return;
}

