// 008bf900 FUN_008bf900 size=494

void FUN_008bf900(undefined4 param_1,undefined4 *param_2)

{
  uint *puVar1;
  uint uVar2;
  int extraout_EDX;
  int iVar3;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar4;
  int local_4288;
  int local_4284 [3];
  undefined1 *local_4278;
  undefined4 local_4274;
  undefined1 local_4268 [260];
  undefined4 local_4164 [74];
  undefined4 local_403c;
  undefined1 local_4029 [11649];
  undefined4 uStack_12a8;
  int *piStack_12a4;
  undefined4 uStack_12a0;
  int *piStack_129c;
  int *piStack_1298;
  undefined4 uStack_1294;
  undefined1 *puStack_1290;
  undefined1 *puStack_128c;
  char local_29;
  int local_28;
  int local_24 [2];
  uint *local_1c;
  int local_18;
  int local_14;
  int *local_10;
  undefined4 *local_c;
  uint *local_8;
  
  puVar1 = (uint *)0x4;
  do {
    local_8 = puVar1;
    puVar1 = (uint *)((int)local_8 + -1);
  } while ((uint *)((int)local_8 + -1) != (uint *)0x0);
  local_4288 = 0;
  local_1c = (uint *)0x0;
  local_24[1] = 0;
  local_24[0] = 0;
  puStack_128c = (undefined1 *)0x8bf93b;
  local_c = param_2;
  FUN_00804de4((int)local_8);
  puStack_128c = (undefined1 *)0x8bf943;
  FUN_00804de4((int)local_c);
  puStack_1290 = &LAB_008bfaee;
  uStack_1294 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1294;
  local_29 = '\0';
  piStack_1298 = (int *)0x8bf965;
  puStack_128c = (undefined1 *)(local_24 + 8);
  FUN_00804c40(local_24,(undefined4 *)&DAT_008bfb04,local_c);
  piStack_1298 = (int *)0x8bf96d;
  uVar2 = thunk_FUN_00804e00(local_24);
  local_4284[0] = 0;
  if ((uVar2 == 0) || (*(int *)(uVar2 - 4) == 0)) {
    piStack_1298 = (int *)0x8bf981;
    uVar2 = thunk_FUN_00802898(uVar2);
    local_4284[0] = extraout_EDX;
  }
  local_4284[0] = uVar2 + local_4284[0];
  local_4278 = local_4029;
  local_4274 = 0x4000;
  local_4284[1] = 1;
  piStack_1298 = local_4284;
  piStack_129c = (int *)0x8bf9be;
  local_28 = local_4284[0];
  local_10 = (int *)RAROpenArchive();
  if (local_4284[2] == 0) {
    piStack_1298 = (int *)0x8bf9db;
    FUN_008049cc(local_24 + 1,0x8bfb14);
    piStack_1298 = (int *)0x8bf9e3;
    uVar2 = thunk_FUN_00804e00(local_24 + 1);
    iVar3 = 0;
    if ((uVar2 == 0) || (*(int *)(uVar2 - 4) == 0)) {
      piStack_1298 = (int *)0x8bf9f7;
      uVar2 = thunk_FUN_00802898(uVar2);
      iVar3 = extraout_EDX_00;
    }
    piStack_1298 = (int *)(uVar2 + iVar3);
    piStack_129c = local_10;
    uStack_12a0 = 0x8bfa06;
    RARSetPassword();
    local_403c = 0;
    piStack_1298 = (int *)local_4268;
    piStack_129c = local_10;
    uStack_12a0 = 0x8bfa1e;
    local_14 = RARReadHeader();
    while ((local_14 == 0 && (uVar4 = local_29 == '\0', (bool)uVar4))) {
      piStack_1298 = (int *)0x8bfa36;
      FUN_00804a24((int *)&local_1c,local_4164,0x104);
      piStack_1298 = (int *)0x8bfa44;
      FUN_00808b08((int)local_1c,&local_4288);
      piStack_1298 = (int *)0x8bfa52;
      FUN_008049cc((int *)&local_1c,local_4288);
      piStack_1298 = (int *)0x8bfa5d;
      FUN_00804d40(local_1c,local_8);
      if ((bool)uVar4) {
        piStack_1298 = (int *)0x0;
        piStack_129c = (int *)0x0;
        uStack_12a0 = 2;
        piStack_12a4 = local_10;
        uStack_12a8 = 0x8bfa6e;
        local_18 = RARProcessFile();
        local_29 = '\x01';
      }
      else {
        piStack_1298 = (int *)0x0;
        piStack_129c = (int *)0x0;
        uStack_12a0 = 0;
        piStack_12a4 = local_10;
        uStack_12a8 = 0x8bfa86;
        local_18 = RARProcessFile();
      }
      if (local_18 != 0) goto LAB_008bfabb;
      piStack_1298 = (int *)local_4268;
      piStack_129c = local_10;
      uStack_12a0 = 0x8bfa9f;
      local_14 = RARReadHeader();
    }
    piStack_1298 = local_10;
    piStack_129c = (int *)0x8bfabb;
    RARCloseArchive();
  }
LAB_008bfabb:
  *in_FS_OFFSET = uStack_1294;
  puStack_128c = &LAB_008bfaf5;
  puStack_1290 = (undefined1 *)0x8bfad3;
  FUN_00804934(&local_4288);
  puStack_1290 = (undefined1 *)0x8bfae0;
  FUN_00804958(local_24,3);
  puStack_1290 = (undefined1 *)0x8bfaed;
  FUN_00804958((int *)&local_c,2);
  return;
}

