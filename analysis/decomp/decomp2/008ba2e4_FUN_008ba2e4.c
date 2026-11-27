// 008ba2e4 FUN_008ba2e4 size=554

void FUN_008ba2e4(void)

{
  uint uVar1;
  int *piVar2;
  uint extraout_EDX;
  int iVar3;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  bool bVar4;
  undefined4 uStack_1ec;
  undefined1 *puStack_1e8;
  undefined1 *puStack_1e4;
  undefined4 local_1e0 [115];
  int local_14;
  undefined4 *local_10;
  uint local_c;
  uint local_8;
  
  puStack_1e4 = (undefined1 *)(local_1e0 + 0x77);
  local_10 = (undefined4 *)0x0;
  puStack_1e8 = &LAB_008ba50e;
  uStack_1ec = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1ec;
  DAT_00908f24 = 0;
  FUN_008bf900("preload.dat",(undefined4 *)"dat.pak");
  FUN_00802e5c(local_1e0,"preload.dat");
  FUN_00802bf8((undefined *)local_1e0);
  FUN_008028a4();
  local_8 = 0;
  do {
    uVar1 = local_8;
    if (0xfff < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
    }
    FUN_00804934((int *)(&DAT_00908f28 + uVar1 * 8));
    uVar1 = local_8;
    if (0xfff < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
    }
    FUN_00804934((int *)(&DAT_00908f2c + uVar1 * 8));
    local_8 = local_8 + 1;
  } while (local_8 != 0x1000);
  local_8 = 0;
  FUN_0080334c((undefined *)local_1e0,(int *)&local_10);
  FUN_008033b8((undefined *)local_1e0);
  FUN_008028a4();
  while (local_10 != (undefined4 *)0x0) {
    uVar1 = local_8;
    if (0xfff < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
    }
    FUN_00804988((int *)(&DAT_00908f2c + uVar1 * 8),local_10);
    FUN_0080334c((undefined *)local_1e0,(int *)&local_10);
    FUN_008033b8((undefined *)local_1e0);
    FUN_008028a4();
    uVar1 = local_8;
    if (0xfff < local_8) {
      uVar1 = thunk_FUN_00802898(local_8);
    }
    uVar1 = FUN_00804988((int *)(&DAT_00908f28 + uVar1 * 8),local_10);
    bVar4 = SCARRY4(local_8,1);
    local_8 = local_8 + 1;
    if (bVar4) {
      thunk_FUN_00802898(uVar1);
    }
    FUN_0080334c((undefined *)local_1e0,(int *)&local_10);
    FUN_008033b8((undefined *)local_1e0);
    FUN_008028a4();
  }
  FUN_00802ff4((undefined *)local_1e0);
  FUN_008028a4();
  FUN_00809120("preload.dat");
  if (0 < DAT_009054c8) {
    uVar1 = DAT_009054c8 - 1;
    if (SBORROW4(DAT_009054c8,1)) {
      uVar1 = thunk_FUN_00802898(uVar1);
    }
    if (-1 < (int)uVar1) {
      local_14 = uVar1 + 1;
      local_c = 0;
      do {
        uVar1 = local_8;
        if (0xfff < local_8) {
          uVar1 = thunk_FUN_00802898(local_8);
        }
        FUN_00804988((int *)(&DAT_00908f28 + uVar1 * 8),(undefined4 *)"GLMLmenu");
        uVar1 = local_8;
        if (0xfff < local_8) {
          uVar1 = thunk_FUN_00802898(local_8);
        }
        piVar2 = (int *)(&DAT_00908f2c + uVar1 * 8);
        uVar1 = local_c;
        if (0x3ff < local_c) {
          piVar2 = (int *)thunk_FUN_00802898((uint)piVar2);
          uVar1 = extraout_EDX;
        }
        iVar3 = (int)((longlong)(int)uVar1 * 3);
        if ((longlong)iVar3 != (longlong)(int)uVar1 * 3) {
          piVar2 = (int *)thunk_FUN_00802898((uint)piVar2);
          iVar3 = extraout_EDX_00;
        }
        uVar1 = FUN_00804988(piVar2,(undefined4 *)(&DAT_009054cc)[iVar3]);
        bVar4 = SCARRY4(local_8,1);
        local_8 = local_8 + 1;
        if (bVar4) {
          thunk_FUN_00802898(uVar1);
        }
        local_c = local_c + 1;
        local_14 = local_14 + -1;
      } while (local_14 != 0);
    }
  }
  uVar1 = local_8 - 1;
  if (SBORROW4(local_8,1)) {
    uVar1 = thunk_FUN_00802898(uVar1);
  }
  DAT_00908f20 = uVar1;
  *in_FS_OFFSET = uStack_1ec;
  puStack_1e4 = &LAB_008ba515;
  puStack_1e8 = (undefined1 *)0x8ba50d;
  FUN_00804934((int *)&local_10);
  return;
}

