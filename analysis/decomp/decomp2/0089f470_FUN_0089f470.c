// 0089f470 FUN_0089f470 size=86

bool FUN_0089f470(void)

{
  uint uVar1;
  bool bVar2;
  int local_10;
  uint local_c;
  
  local_10 = 0;
  local_c = 0;
  do {
    uVar1 = local_c;
    if (0xff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    if (((&DAT_009053a4)[uVar1] != '\0') &&
       (bVar2 = SCARRY4(local_10,1), local_10 = local_10 + 1, bVar2)) {
      thunk_FUN_00802898(uVar1);
    }
    local_c = local_c + 1;
  } while (local_c != 0x100);
  return local_10 == 1;
}

