// 008c02c0 FUN_008c02c0 size=138

void FUN_008c02c0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_008c034a;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  DAT_008c8a38 = '\x01';
  uVar1 = FUN_00807604(2,CONCAT22((short)((uint)param_2 >> 0x10),1));
  uVar2 = BASS_GetVersion();
  if (uVar1 != uVar2) {
    DAT_008c8a38 = '\0';
  }
  iVar3 = BASS_Init();
  if (iVar3 == 0) {
    DAT_008c8a38 = '\0';
  }
  if ((DAT_008c8a38 != '\0') && (0 < DAT_0092d118)) {
    FUN_008bfb28();
  }
  *in_FS_OFFSET = 1;
  FUN_00804934(&local_8);
  return;
}

