// 00896c10 FUN_00896c10 size=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00896c10(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  int iStack_14;
  uint *puStack_10;
  uint uStack_c;
  undefined4 uStack_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_10 = (uint *)0x0;
  puStack_20 = &LAB_00896d0f;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar1 = *(int *)(param_1 + 0x304);
  DAT_008c8a4c = *(undefined4 *)(iVar1 + 0x68);
  DAT_008c8a50 = *(undefined4 *)(iVar1 + 0x6c);
  _DAT_008c8a44 = *(double *)(iVar1 + 0x68) - (double)CONCAT44(_DAT_008c8a40,_DAT_008c8a3c);
  uStack_18 = param_2;
  uStack_8 = param_1;
  FUN_008a60e0(iVar1,DAT_008c8a50,0);
  FUN_008af568(uStack_8);
  FUN_00804934((int *)&puStack_10);
  uStack_c = 0;
  do {
    if (0x1f < uStack_c) {
      thunk_FUN_00802898(uStack_c);
    }
    iStack_14 = BASS_ChannelIsActive();
    if (iStack_14 == 0) {
      FUN_00804bfc((int *)&puStack_10,(undefined4 *)&DAT_00896d24);
    }
    else {
      FUN_00804bfc((int *)&puStack_10,(undefined4 *)&DAT_00896d30);
    }
    uStack_c = uStack_c + 1;
  } while (uStack_c != 0x14);
  FUN_0083a0dc(*(int *)(*(int *)PTR_DAT_008c408c + 0x30c),puStack_10);
  FUN_008b41b0();
  FUN_008c1010();
  _DAT_008c8a3c = *(undefined4 *)(*(int *)(uStack_8 + 0x304) + 0x68);
  _DAT_008c8a40 = *(undefined4 *)(*(int *)(uStack_8 + 0x304) + 0x6c);
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00896d16;
  puStack_20 = (undefined1 *)0x896d0e;
  FUN_00804934((int *)&puStack_10);
  return;
}

