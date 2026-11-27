// 008c03ac FUN_008c03ac size=77

uint FUN_008c03ac(void)

{
  int iVar1;
  uint local_c;
  
  local_c = 0;
  while( true ) {
    if (0x1f < local_c) {
      thunk_FUN_00802898(local_c);
    }
    iVar1 = BASS_ChannelIsActive();
    if (iVar1 == 0) break;
    local_c = local_c + 1;
    if (local_c == 0x14) {
      return 0xffffffff;
    }
  }
  return local_c;
}

