// 008b996c FUN_008b996c size=328

void FUN_008b996c(void)

{
  uint uVar1;
  undefined4 *in_FS_OFFSET;
  bool bVar2;
  undefined4 uStack_1e8;
  undefined1 *puStack_1e4;
  undefined1 *puStack_1e0;
  undefined4 local_1dc [115];
  int local_10;
  undefined1 local_a;
  byte local_9;
  byte *local_8;
  
  puStack_1e0 = (undefined1 *)(local_1dc + 0x76);
  local_8 = (byte *)0x0;
  puStack_1e4 = &LAB_008b9ab4;
  uStack_1e8 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1e8;
  FUN_008bf900("keys.dat",(undefined4 *)"dat.pak");
  FUN_00802e5c(local_1dc,"keys.dat");
  FUN_00802bf8((undefined *)local_1dc);
  FUN_008028a4();
  local_9 = 0;
  do {
    (&DAT_00908570)[(uint)local_9 * 8] = 0;
    FUN_00804934((int *)(&DAT_00908574 + (uint)local_9 * 8));
    local_9 = local_9 + 1;
  } while (local_9 != 0);
  local_9 = 0;
  FUN_0080334c((undefined *)local_1dc,(int *)&local_8);
  FUN_008033b8((undefined *)local_1dc);
  FUN_008028a4();
  while (local_8 != (byte *)0x0) {
    uVar1 = FUN_008035a4(local_8,&local_10);
    local_a = (undefined1)uVar1;
    (&DAT_00908570)[(uint)local_9 * 8] = local_a;
    FUN_0080334c((undefined *)local_1dc,(int *)&local_8);
    FUN_008033b8((undefined *)local_1dc);
    FUN_008028a4();
    uVar1 = FUN_00804988((int *)(&DAT_00908574 + (uint)local_9 * 8),(undefined4 *)local_8);
    bVar2 = local_9 == 0xff;
    local_9 = local_9 + 1;
    if (bVar2) {
      thunk_FUN_00802898(uVar1);
    }
    FUN_0080334c((undefined *)local_1dc,(int *)&local_8);
    FUN_008033b8((undefined *)local_1dc);
    FUN_008028a4();
  }
  FUN_00802ff4((undefined *)local_1dc);
  FUN_008028a4();
  FUN_00809120("keys.dat");
  *in_FS_OFFSET = uStack_1e8;
  puStack_1e0 = &LAB_008b9abb;
  puStack_1e4 = (undefined1 *)0x8b9ab3;
  FUN_00804934((int *)&local_8);
  return;
}

