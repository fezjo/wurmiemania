// 008c0d28 FUN_008c0d28 size=696

void FUN_008c0d28(void)

{
  uint uVar1;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined4 uStack_1f0;
  undefined1 *puStack_1ec;
  undefined1 *puStack_1e8;
  undefined4 local_1e4 [115];
  uint local_18;
  int local_14;
  uint local_10;
  uint local_c;
  byte *local_8;
  
  puStack_1e8 = (undefined1 *)(local_1e4 + 0x78);
  local_8 = (byte *)0x0;
  puStack_1ec = &LAB_008c0fe0;
  uStack_1f0 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1f0;
  FUN_008bf900("music.dat",(undefined4 *)"dat.pak");
  FUN_00802e5c(local_1e4,"music.dat");
  FUN_00802bf8((undefined *)local_1e4);
  FUN_008028a4();
  local_c = 0;
  do {
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 5);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 5) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    *(undefined4 *)(&DAT_00918f28 + uVar2 * 4) = 0;
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 5);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 5) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    FUN_00804934((int *)(&DAT_00918f2c + uVar2 * 4));
    local_c = local_c + 1;
  } while (local_c != 0x1000);
  local_c = 0;
  FUN_0080334c((undefined *)local_1e4,(int *)&local_8);
  FUN_008033b8((undefined *)local_1e4);
  FUN_008028a4();
  while (local_8 != (byte *)0x0) {
    local_10 = FUN_008035a4(local_8,&local_14);
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 5);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 5) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    *(uint *)(&DAT_00918f28 + uVar2 * 4) = local_10;
    FUN_0080334c((undefined *)local_1e4,(int *)&local_8);
    FUN_008033b8((undefined *)local_1e4);
    FUN_008028a4();
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 5);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 5) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    FUN_00804988((int *)(&DAT_00918f2c + uVar2 * 4),(undefined4 *)local_8);
    FUN_0080334c((undefined *)local_1e4,(int *)&local_8);
    FUN_008033b8((undefined *)local_1e4);
    FUN_008028a4();
    local_18 = FUN_008035a4(local_8,&local_14);
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 5);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 5) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    *(uint *)(&DAT_00918f30 + uVar2 * 4) = local_18;
    FUN_0080334c((undefined *)local_1e4,(int *)&local_8);
    FUN_008033b8((undefined *)local_1e4);
    FUN_008028a4();
    local_18 = FUN_008035a4(local_8,&local_14);
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 5);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 5) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    *(uint *)(&DAT_00918f34 + uVar2 * 4) = local_18;
    FUN_0080334c((undefined *)local_1e4,(int *)&local_8);
    FUN_008033b8((undefined *)local_1e4);
    FUN_008028a4();
    local_18 = FUN_008035a4(local_8,&local_14);
    uVar1 = local_c;
    if (0xfff < local_c) {
      uVar1 = thunk_FUN_00802898(local_c);
    }
    uVar2 = (uint)((longlong)(int)uVar1 * 5);
    if ((longlong)(int)uVar2 != (longlong)(int)uVar1 * 5) {
      uVar2 = thunk_FUN_00802898(uVar2);
    }
    *(uint *)(&DAT_00918f38 + uVar2 * 4) = local_18;
    FUN_0080334c((undefined *)local_1e4,(int *)&local_8);
    FUN_008033b8((undefined *)local_1e4);
    uVar1 = FUN_008028a4();
    bVar3 = SCARRY4(local_c,1);
    local_c = local_c + 1;
    if (bVar3) {
      thunk_FUN_00802898(uVar1);
    }
    FUN_0080334c((undefined *)local_1e4,(int *)&local_8);
    FUN_008033b8((undefined *)local_1e4);
    FUN_008028a4();
  }
  FUN_00802ff4((undefined *)local_1e4);
  FUN_008028a4();
  DAT_0092d11c = local_c;
  FUN_00809120("music.dat");
  *in_FS_OFFSET = uStack_1f0;
  puStack_1e8 = &LAB_008c0fe7;
  puStack_1ec = (undefined1 *)0x8c0fdf;
  FUN_00804934((int *)&local_8);
  return;
}

