// 008c0468 FUN_008c0468 size=510

void FUN_008c0468(uint *param_1,int param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  uint extraout_EDX;
  int extraout_EDX_00;
  uint extraout_EDX_01;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_1c;
  char local_15;
  uint local_14;
  uint local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)0x8c047c;
  local_c = param_2;
  local_8 = param_1;
  FUN_00804de4((int)param_1);
  puStack_24 = &LAB_008c0666;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if (((DAT_008c8a38 != '\0') && (0 < DAT_0092d118)) && (DAT_00908568 != '\0')) {
    local_15 = '\0';
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    if (0 < DAT_0092d118) {
      uVar1 = DAT_0092d118 - 1;
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      if (SBORROW4(DAT_0092d118,1)) {
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        uVar1 = thunk_FUN_00802898(uVar1);
      }
      if (-1 < (int)uVar1) {
        local_1c = uVar1 + 1;
        local_10 = 0;
        do {
          uVar5 = local_10 == 0xfff;
          puVar2 = local_8;
          uVar1 = local_10;
          if (0xfff < local_10) {
            puVar2 = (uint *)thunk_FUN_00802898((uint)local_8);
            uVar1 = extraout_EDX;
          }
          FUN_00804d40(puVar2,*(uint **)(&DAT_00910f2c + uVar1 * 8));
          if ((bool)uVar5) {
            local_15 = '\x01';
            uVar1 = local_10;
            if (0xfff < local_10) {
              uVar1 = thunk_FUN_00802898(local_10);
            }
            local_14 = *(uint *)(&DAT_00910f28 + uVar1 * 8);
            break;
          }
          local_10 = local_10 + 1;
          local_1c = local_1c + -1;
        } while (local_1c != 0);
      }
    }
    if (local_15 != '\0') {
      local_10 = FUN_008c03ac();
      if ((-1 < (int)local_10) && ((int)local_10 < 0x14)) {
        uVar1 = local_14;
        if (0x7f < local_14) {
          uVar1 = thunk_FUN_00802898(local_14);
        }
        uVar1 = (**(code **)**(undefined4 **)(&DAT_008c87b8 + uVar1 * 4))();
        if (extraout_EDX_00 != 0) {
          thunk_FUN_00802898(uVar1);
        }
        if (0x7f < local_14) {
          thunk_FUN_00802898(local_14);
        }
        uVar3 = BASS_StreamCreateFile();
        uVar1 = local_10;
        if (0x1f < local_10) {
          uVar3 = thunk_FUN_00802898(uVar3);
          uVar1 = extraout_EDX_01;
        }
        *(uint *)(&DAT_0092d3a4 + uVar1 * 4) = uVar3;
        iVar4 = BASS_ErrorGetCode();
        if (iVar4 == 0) {
          if (DAT_0090856c == '\0') {
            if (0x1f < local_10) {
              thunk_FUN_00802898(local_10);
            }
            BASS_ChannelSetAttributes();
          }
          else if (local_c == -0x65) {
            if (0x1f < local_10) {
              thunk_FUN_00802898(local_10);
            }
            BASS_ChannelSetAttributes();
          }
          else {
            uVar1 = (uint)-(longlong)local_c;
            if ((longlong)(int)uVar1 != -(longlong)local_c) {
              thunk_FUN_00802898(uVar1);
            }
            if (0x1f < local_10) {
              thunk_FUN_00802898(local_10);
            }
            BASS_ChannelSetAttributes();
          }
        }
        if (0x1f < local_10) {
          thunk_FUN_00802898(local_10);
        }
        BASS_ChannelPlay();
      }
    }
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_008c066d;
  puStack_24 = (undefined1 *)0x8c0665;
  FUN_00804934(&local_8);
  return;
}

