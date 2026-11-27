// 008bf6e8 FUN_008bf6e8 size=475

void FUN_008bf6e8(void)

{
  uint *puVar1;
  uint uVar2;
  int extraout_EDX;
  int iVar3;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  int local_4284;
  int local_4280 [3];
  undefined1 *local_4274;
  undefined4 local_4270;
  undefined1 local_4264 [260];
  undefined4 local_4160 [74];
  undefined4 local_4038;
  undefined1 local_4025 [11649];
  undefined4 uStack_12a4;
  int *piStack_12a0;
  undefined4 uStack_129c;
  int *piStack_1298;
  int *piStack_1294;
  undefined4 uStack_1290;
  undefined1 *puStack_128c;
  undefined1 *puStack_1288;
  char local_25;
  int local_24;
  int local_20 [2];
  uint *local_18;
  int local_14;
  int local_10;
  int *local_c;
  uint *local_8;
  
  puVar1 = (uint *)0x4;
  do {
    local_8 = puVar1;
    puVar1 = (uint *)((int)local_8 + -1);
  } while ((uint *)((int)local_8 + -1) != (uint *)0x0);
  local_4284 = 0;
  local_18 = (uint *)0x0;
  local_20[1] = 0;
  local_20[0] = 0;
  puStack_1288 = (undefined1 *)0x8bf720;
  FUN_00804de4((int)local_8);
  puStack_128c = &LAB_008bf8c3;
  uStack_1290 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1290;
  local_25 = '\0';
  piStack_1294 = (int *)0x8bf73f;
  puStack_1288 = (undefined1 *)(local_20 + 7);
  FUN_008049cc(local_20,0x8bf8d8);
  piStack_1294 = (int *)0x8bf747;
  uVar2 = thunk_FUN_00804e00(local_20);
  local_4280[0] = 0;
  if ((uVar2 == 0) || (*(int *)(uVar2 - 4) == 0)) {
    piStack_1294 = (int *)0x8bf75b;
    uVar2 = thunk_FUN_00802898(uVar2);
    local_4280[0] = extraout_EDX;
  }
  local_4280[0] = uVar2 + local_4280[0];
  local_4274 = local_4025;
  local_4270 = 0x4000;
  local_4280[1] = 1;
  piStack_1294 = local_4280;
  piStack_1298 = (int *)0x8bf798;
  local_24 = local_4280[0];
  local_c = (int *)RAROpenArchive();
  if (local_4280[2] == 0) {
    piStack_1294 = (int *)0x8bf7b5;
    FUN_008049cc(local_20 + 1,0x8bf8ec);
    piStack_1294 = (int *)0x8bf7bd;
    uVar2 = thunk_FUN_00804e00(local_20 + 1);
    iVar3 = 0;
    if ((uVar2 == 0) || (*(int *)(uVar2 - 4) == 0)) {
      piStack_1294 = (int *)0x8bf7d1;
      uVar2 = thunk_FUN_00802898(uVar2);
      iVar3 = extraout_EDX_00;
    }
    piStack_1294 = (int *)(uVar2 + iVar3);
    piStack_1298 = local_c;
    uStack_129c = 0x8bf7e0;
    RARSetPassword();
    local_4038 = 0;
    piStack_1294 = (int *)local_4264;
    piStack_1298 = local_c;
    uStack_129c = 0x8bf7f8;
    local_10 = RARReadHeader();
    while ((local_10 == 0 && (uVar4 = local_25 == '\0', (bool)uVar4))) {
      piStack_1294 = (int *)0x8bf810;
      FUN_00804a24((int *)&local_18,local_4160,0x104);
      piStack_1294 = (int *)0x8bf81e;
      FUN_00808b08((int)local_18,&local_4284);
      piStack_1294 = (int *)0x8bf82c;
      FUN_008049cc((int *)&local_18,local_4284);
      piStack_1294 = (int *)0x8bf837;
      FUN_00804d40(local_18,local_8);
      if ((bool)uVar4) {
        piStack_1294 = (int *)0x0;
        piStack_1298 = (int *)0x0;
        uStack_129c = 2;
        piStack_12a0 = local_c;
        uStack_12a4 = 0x8bf848;
        local_14 = RARProcessFile();
        local_25 = '\x01';
      }
      else {
        piStack_1294 = (int *)0x0;
        piStack_1298 = (int *)0x0;
        uStack_129c = 0;
        piStack_12a0 = local_c;
        uStack_12a4 = 0x8bf860;
        local_14 = RARProcessFile();
      }
      if (local_14 != 0) goto LAB_008bf895;
      piStack_1294 = (int *)local_4264;
      piStack_1298 = local_c;
      uStack_129c = 0x8bf879;
      local_10 = RARReadHeader();
    }
    piStack_1294 = local_c;
    piStack_1298 = (int *)0x8bf895;
    RARCloseArchive();
  }
LAB_008bf895:
  *in_FS_OFFSET = uStack_1290;
  puStack_1288 = &LAB_008bf8ca;
  puStack_128c = (undefined1 *)0x8bf8ad;
  FUN_00804934(&local_4284);
  puStack_128c = (undefined1 *)0x8bf8ba;
  FUN_00804958(local_20,3);
  puStack_128c = (undefined1 *)0x8bf8c2;
  FUN_00804934((int *)&local_8);
  return;
}

