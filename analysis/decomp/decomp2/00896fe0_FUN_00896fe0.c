// 00896fe0 FUN_00896fe0 size=1

void FUN_00896fe0(int param_1)

{
  uint uStack_c;
  
  FUN_0088f8e0(*(int *)(param_1 + 0x2fc),'\0');
  uStack_c = 0;
  do {
    if (0x1f < uStack_c) {
      thunk_FUN_00802898(uStack_c);
    }
    BASS_ChannelStop();
    if (0x1f < uStack_c) {
      thunk_FUN_00802898(uStack_c);
    }
    BASS_StreamFree();
    uStack_c = uStack_c + 1;
  } while (uStack_c != 0x14);
  BASS_ChannelStop();
  BASS_StreamFree();
  return;
}

