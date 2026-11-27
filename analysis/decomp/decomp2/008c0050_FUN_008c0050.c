// 008c0050 FUN_008c0050 size=543

void FUN_008c0050(void)

{
  bool bVar1;
  uint uVar2;
  undefined3 extraout_var;
  int extraout_EDX;
  int iVar3;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  bool bVar5;
  int local_428c [3];
  int local_4280;
  undefined4 local_427c;
  int local_4278;
  undefined1 *local_4274;
  undefined4 local_4270;
  undefined1 local_4264 [260];
  undefined4 local_4160 [74];
  undefined4 local_4038;
  undefined1 local_4028 [11644];
  undefined4 uStack_12ac;
  undefined1 *puStack_12a8;
  undefined1 *puStack_12a4;
  undefined1 *puStack_12a0;
  undefined4 uStack_1298;
  undefined1 *puStack_1294;
  undefined1 *puStack_1290;
  uint *local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  uint *local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_1290 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = 4;
  do {
    local_8 = (undefined1 *)iVar3;
    iVar3 = (int)local_8 + -1;
  } while ((int)local_8 + -1 != 0);
  local_428c[0] = 0;
  local_14 = (uint *)0x0;
  local_18 = 0;
  local_1c = 0;
  local_28 = (uint *)0x0;
  puStack_1294 = &LAB_008c026f;
  uStack_1298 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1298;
  FUN_008049cc(&local_1c,0x8c0284);
  uVar2 = thunk_FUN_00804e00(&local_1c);
  local_4280 = 0;
  if ((uVar2 == 0) || (*(int *)(uVar2 - 4) == 0)) {
    uVar2 = thunk_FUN_00802898(uVar2);
    local_4280 = extraout_EDX;
  }
  local_4280 = uVar2 + local_4280;
  local_24 = 0;
  local_4274 = local_4028;
  local_4270 = 0x4000;
  local_427c = 1;
  puStack_12a0 = (undefined1 *)0x8c00f9;
  local_20 = local_4280;
  local_8 = (undefined1 *)RAROpenArchive();
  if (local_4278 == 0) {
    FUN_008049cc(&local_18,0x8c029c);
    uVar2 = thunk_FUN_00804e00(&local_18);
    if ((uVar2 == 0) || (*(int *)(uVar2 - 4) == 0)) {
      thunk_FUN_00802898(uVar2);
    }
    puStack_12a0 = local_8;
    puStack_12a4 = (undefined1 *)0x8c0141;
    RARSetPassword();
    local_4038 = 0;
    puStack_12a0 = local_8;
    puStack_12a4 = (undefined1 *)0x8c0159;
    local_c = RARReadHeader();
    while (local_c == 0) {
      FUN_00804a24((int *)&local_14,local_4160,0x104);
      FUN_00808b08((int)local_14,local_428c);
      FUN_008049cc((int *)&local_14,local_428c[0]);
      puStack_12a0 = (undefined1 *)0x0;
      puStack_12a4 = (undefined1 *)0x2;
      puStack_12a8 = local_8;
      uStack_12ac = 0x8c01a4;
      local_10 = RARProcessFile();
      FUN_008049cc((int *)&local_28,(int)local_14);
      uVar2 = FUN_00804bf4((int)local_28);
      iVar3 = uVar2 - 6;
      uVar4 = iVar3 == 0;
      if (SBORROW4(uVar2,6)) {
        thunk_FUN_00802898(uVar2);
        iVar3 = extraout_EDX_00;
      }
      FUN_00804e94((int *)&local_28,iVar3,7);
      puStack_12a0 = (undefined1 *)0x8c01eb;
      FUN_00879894(*(int *)(DAT_008c87b4 + 0x32c),local_28,local_14,'\x01');
      puStack_12a0 = (undefined1 *)0x8c01f8;
      FUN_00804d40(local_28,(uint *)"empty");
      if ((bool)uVar4) {
        DAT_0092d120 = local_24;
      }
      puStack_12a0 = (undefined1 *)0x8c020a;
      bVar1 = FUN_00809120((undefined *)local_14);
      bVar5 = SCARRY4(local_24,1);
      local_24 = local_24 + 1;
      if (bVar5) {
        puStack_12a0 = (undefined1 *)0x8c0215;
        thunk_FUN_00802898(CONCAT31(extraout_var,bVar1));
      }
      if (local_10 != 0) goto LAB_008c0241;
      puStack_12a0 = local_4264;
      puStack_12a4 = local_8;
      puStack_12a8 = (undefined1 *)0x8c022b;
      local_c = RARReadHeader();
    }
    puStack_12a0 = (undefined1 *)0x8c0241;
    RARCloseArchive();
  }
LAB_008c0241:
  *in_FS_OFFSET = uStack_1298;
  puStack_1290 = &LAB_008c0276;
  puStack_1294 = (undefined1 *)0x8c0259;
  FUN_00804934(local_428c);
  puStack_1294 = (undefined1 *)0x8c0261;
  FUN_00804934((int *)&local_28);
  puStack_1294 = (undefined1 *)0x8c026e;
  FUN_00804958(&local_1c,3);
  return;
}

