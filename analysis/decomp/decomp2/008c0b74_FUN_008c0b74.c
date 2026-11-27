// 008c0b74 FUN_008c0b74 size=389

void FUN_008c0b74(void)

{
  uint uVar1;
  undefined4 *in_FS_OFFSET;
  bool bVar2;
  undefined4 uStack_1ec;
  undefined1 *puStack_1e8;
  undefined1 *puStack_1e4;
  undefined4 local_1e0 [115];
  int local_14;
  uint local_10;
  uint local_c;
  byte *local_8;
  
  puStack_1e4 = (undefined1 *)(local_1e0 + 0x77);
  local_8 = (byte *)0x0;
  puStack_1e8 = &LAB_008c0cf9;
  uStack_1ec = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1ec;
  FUN_008bf900("sounds.dat",(undefined4 *)"dat.pak");
  FUN_00802e5c(local_1e0,"sounds.dat");
  FUN_00802bf8((undefined *)local_1e0);
  FUN_008028a4();
  local_c = 0;
  do {
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    *(undefined4 *)(&DAT_00910f28 + uVar1 * 8) = 0;
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    FUN_00804934((int *)(&DAT_00910f2c + uVar1 * 8));
    local_c = local_c + 1;
  } while (local_c != 0x1000);
  local_c = 0;
  FUN_0080334c((undefined *)local_1e0,(int *)&local_8);
  FUN_008033b8((undefined *)local_1e0);
  FUN_008028a4();
  while (local_8 != (byte *)0x0) {
    local_10 = FUN_008035a4(local_8,&local_14);
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    *(uint *)(&DAT_00910f28 + uVar1 * 8) = local_10;
    FUN_0080334c((undefined *)local_1e0,(int *)&local_8);
    FUN_008033b8((undefined *)local_1e0);
    FUN_008028a4();
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    uVar1 = FUN_00804988((int *)(&DAT_00910f2c + uVar1 * 8),(undefined4 *)local_8);
    bVar2 = SCARRY4(local_c,1);
    local_c = local_c + 1;
    if (bVar2) {
      thunk_FUN_00802898(uVar1);
    }
    FUN_0080334c((undefined *)local_1e0,(int *)&local_8);
    FUN_008033b8((undefined *)local_1e0);
    FUN_008028a4();
  }
  FUN_00802ff4((undefined *)local_1e0);
  FUN_008028a4();
  DAT_0092d118 = local_c;
  FUN_00809120("sounds.dat");
  *in_FS_OFFSET = uStack_1ec;
  puStack_1e4 = &LAB_008c0d00;
  puStack_1e8 = (undefined1 *)0x8c0cf8;
  FUN_00804934((int *)&local_8);
  return;
}

