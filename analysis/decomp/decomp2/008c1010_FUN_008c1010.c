// 008c1010 FUN_008c1010 size=688

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008c1010(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int extraout_EDX;
  
  iVar1 = BASS_ChannelIsActive();
  DAT_0092d138 = iVar1 != 0;
  if ((!(bool)DAT_0092d138) && (DAT_0092d139 != '\0')) {
    DAT_0092d12c = 0;
  }
  if (DAT_0092d12c == 0) {
    if (DAT_0092d139 != '\0') {
      DAT_0092d139 = 0;
      uVar2 = DAT_0092d13c;
      if (0x1f < DAT_0092d13c) {
        uVar2 = thunk_FUN_00802898(DAT_0092d13c);
      }
      uVar2 = (**(code **)**(undefined4 **)(&DAT_008c89b8 + uVar2 * 4))();
      if (extraout_EDX != 0) {
        thunk_FUN_00802898(uVar2);
      }
      if (0x1f < DAT_0092d13c) {
        thunk_FUN_00802898(DAT_0092d13c);
      }
      DAT_0092d424 = BASS_MusicLoad();
      BASS_ChannelSetAttributes();
      BASS_ChannelPlay();
      uVar2 = DAT_0092d140;
      if (0xfff < DAT_0092d140) {
        uVar2 = thunk_FUN_00802898(DAT_0092d140);
      }
      uVar3 = (uint)((longlong)(int)uVar2 * 5);
      if ((longlong)(int)uVar3 != (longlong)(int)uVar2 * 5) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      uVar2 = (uint)((longlong)*(int *)(&DAT_00918f30 + uVar3 * 4) * 1000);
      if ((longlong)(int)uVar2 != (longlong)*(int *)(&DAT_00918f30 + uVar3 * 4) * 1000) {
        uVar2 = thunk_FUN_00802898(uVar2);
      }
      if ((int)uVar2 < 0) {
        thunk_FUN_00802898(uVar2);
      }
      BASS_ChannelSlideAttributes();
      uVar2 = DAT_0092d140;
      if (0xfff < DAT_0092d140) {
        uVar2 = thunk_FUN_00802898(DAT_0092d140);
      }
      uVar3 = (uint)((longlong)(int)uVar2 * 5);
      if ((longlong)(int)uVar3 != (longlong)(int)uVar2 * 5) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      _DAT_0092d130 = (double)*(int *)(&DAT_00918f38 + uVar3 * 4) + _DAT_008c8a4c;
      DAT_0092d12c = 1;
      return;
    }
  }
  else if (DAT_0092d12c == 1) {
    if (((bool)DAT_0092d138) && (_DAT_0092d130 < _DAT_008c8a4c)) {
      uVar2 = DAT_0092d140;
      if (0xfff < DAT_0092d140) {
        uVar2 = thunk_FUN_00802898(DAT_0092d140);
      }
      uVar3 = (uint)((longlong)(int)uVar2 * 5);
      if ((longlong)(int)uVar3 != (longlong)(int)uVar2 * 5) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      uVar2 = (uint)((longlong)*(int *)(&DAT_00918f34 + uVar3 * 4) * 1000);
      if ((longlong)(int)uVar2 != (longlong)*(int *)(&DAT_00918f34 + uVar3 * 4) * 1000) {
        uVar2 = thunk_FUN_00802898(uVar2);
      }
      if ((int)uVar2 < 0) {
        thunk_FUN_00802898(uVar2);
      }
      BASS_ChannelSlideAttributes();
      DAT_0092d12c = 2;
      uVar2 = DAT_0092d140;
      if (0xfff < DAT_0092d140) {
        uVar2 = thunk_FUN_00802898(DAT_0092d140);
      }
      uVar3 = (uint)((longlong)(int)uVar2 * 5);
      if ((longlong)(int)uVar3 != (longlong)(int)uVar2 * 5) {
        uVar3 = thunk_FUN_00802898(uVar3);
      }
      _DAT_0092d130 = (double)*(int *)(&DAT_00918f34 + uVar3 * 4) + _DAT_008c8a4c;
    }
    if ((DAT_0092d138 != '\0') && (DAT_0092d139 != '\0')) {
      BASS_ChannelSlideAttributes();
      DAT_0092d12c = 3;
      _DAT_0092d130 = _DAT_008c8a4c + (double)_DAT_008c12c0;
      return;
    }
  }
  else if (DAT_0092d12c == 2) {
    if (((bool)DAT_0092d138) && (_DAT_0092d130 < _DAT_008c8a4c)) {
      BASS_ChannelStop();
      return;
    }
  }
  else if (((DAT_0092d12c == 3) && ((bool)DAT_0092d138)) && (_DAT_0092d130 < _DAT_008c8a4c)) {
    BASS_ChannelStop();
  }
  return;
}

