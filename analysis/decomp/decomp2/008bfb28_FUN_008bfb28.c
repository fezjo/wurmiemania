// 008bfb28 FUN_008bfb28 size=578

void FUN_008bfb28(void)

{
  uint uVar1;
  uint *puVar2;
  int *piVar3;
  int extraout_EDX;
  int iVar4;
  int extraout_EDX_00;
  uint extraout_EDX_01;
  uint extraout_EDX_02;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  int local_4288 [2];
  int local_4280;
  undefined4 local_427c;
  int local_4278;
  undefined1 *local_4274;
  undefined4 local_4270;
  undefined1 local_4264 [260];
  undefined4 local_4160 [74];
  undefined4 local_4038;
  undefined1 local_4028 [11648];
  undefined4 uStack_12a8;
  int *piStack_12a4;
  undefined4 uStack_12a0;
  int *piStack_129c;
  int *piStack_1298;
  undefined4 uStack_1294;
  undefined1 *puStack_1290;
  undefined1 *puStack_128c;
  int local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  uint *local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_128c = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = 4;
  do {
    local_8 = (int *)iVar4;
    iVar4 = (int)local_8 + -1;
  } while ((int)local_8 + -1 != 0);
  local_4288[0] = 0;
  local_14 = (uint *)0x0;
  local_18 = 0;
  local_1c = 0;
  puStack_1290 = &LAB_008bfd6a;
  uStack_1294 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1294;
  piStack_1298 = (int *)0x8bfb70;
  FUN_008049cc(&local_1c,0x8bfd80);
  piStack_1298 = (int *)0x8bfb78;
  uVar1 = thunk_FUN_00804e00(&local_1c);
  local_4280 = 0;
  if ((uVar1 == 0) || (*(int *)(uVar1 - 4) == 0)) {
    piStack_1298 = (int *)0x8bfb8c;
    uVar1 = thunk_FUN_00802898(uVar1);
    local_4280 = extraout_EDX;
  }
  local_4280 = uVar1 + local_4280;
  local_4274 = local_4028;
  local_4270 = 0x4000;
  local_427c = 1;
  piStack_1298 = &local_4280;
  piStack_129c = (int *)0x8bfbc9;
  local_20 = local_4280;
  local_8 = (int *)RAROpenArchive();
  if (local_4278 == 0) {
    piStack_1298 = (int *)0x8bfbe6;
    FUN_008049cc(&local_18,0x8bfd94);
    piStack_1298 = (int *)0x8bfbee;
    uVar1 = thunk_FUN_00804e00(&local_18);
    iVar4 = 0;
    if ((uVar1 == 0) || (*(int *)(uVar1 - 4) == 0)) {
      piStack_1298 = (int *)0x8bfc02;
      uVar1 = thunk_FUN_00802898(uVar1);
      iVar4 = extraout_EDX_00;
    }
    piStack_1298 = (int *)(uVar1 + iVar4);
    piStack_129c = local_8;
    uStack_12a0 = 0x8bfc11;
    RARSetPassword();
    local_4038 = 0;
    piStack_1298 = (int *)local_4264;
    piStack_129c = local_8;
    uStack_12a0 = 0x8bfc29;
    local_c = RARReadHeader();
    while (local_c == 0) {
      piStack_1298 = (int *)0x8bfc49;
      FUN_00804a24((int *)&local_14,local_4160,0x104);
      piStack_1298 = (int *)0x8bfc57;
      FUN_00808b08((int)local_14,local_4288);
      piStack_1298 = (int *)0x8bfc65;
      FUN_008049cc((int *)&local_14,local_4288[0]);
      piStack_1298 = (int *)0x0;
      piStack_129c = (int *)0x0;
      uStack_12a0 = 2;
      piStack_12a4 = local_8;
      uStack_12a8 = 0x8bfc74;
      local_10 = RARProcessFile();
      if (0 < DAT_0092d118) {
        uVar1 = DAT_0092d118 - 1;
        if (SBORROW4(DAT_0092d118,1)) {
          piStack_1298 = (int *)0x8bfc93;
          uVar1 = thunk_FUN_00802898(uVar1);
        }
        if (-1 < (int)uVar1) {
          local_28 = uVar1 + 1;
          local_24 = 0;
          do {
            uVar5 = local_24 == 0xfff;
            puVar2 = local_14;
            uVar1 = local_24;
            if (0xfff < local_24) {
              piStack_1298 = (int *)0x8bfcb5;
              puVar2 = (uint *)thunk_FUN_00802898((uint)local_14);
              uVar1 = extraout_EDX_01;
            }
            piStack_1298 = (int *)0x8bfcc1;
            FUN_00804d40(puVar2,*(uint **)(&DAT_00910f2c + uVar1 * 8));
            if ((bool)uVar5) {
              uVar1 = local_24;
              if (0xfff < local_24) {
                piStack_1298 = (int *)0x8bfcd2;
                uVar1 = thunk_FUN_00802898(local_24);
              }
              uVar1 = *(uint *)(&DAT_00910f28 + uVar1 * 8);
              if (0x7f < uVar1) {
                piStack_1298 = (int *)0x8bfce3;
                uVar1 = thunk_FUN_00802898(uVar1);
              }
              piVar3 = *(int **)(&DAT_008c87b8 + uVar1 * 4);
              uVar1 = local_24;
              if (0xfff < local_24) {
                piStack_1298 = (int *)0x8bfcfa;
                piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
                uVar1 = extraout_EDX_02;
              }
              piStack_1298 = (int *)0x8bfd06;
              FUN_0081c17c(piVar3,*(undefined **)(&DAT_00910f2c + uVar1 * 8));
              break;
            }
            local_24 = local_24 + 1;
            local_28 = local_28 + -1;
          } while (local_28 != 0);
        }
      }
      piStack_1298 = (int *)0x8bfd18;
      FUN_00809120((undefined *)local_14);
      if (local_10 != 0) goto LAB_008bfd44;
      piStack_1298 = (int *)local_4264;
      piStack_129c = local_8;
      uStack_12a0 = 0x8bfd2e;
      local_c = RARReadHeader();
    }
    piStack_129c = (int *)0x8bfd44;
    piStack_1298 = local_8;
    RARCloseArchive();
  }
LAB_008bfd44:
  *in_FS_OFFSET = uStack_1294;
  puStack_128c = &LAB_008bfd71;
  puStack_1290 = (undefined1 *)0x8bfd5c;
  FUN_00804934(local_4288);
  puStack_1290 = (undefined1 *)0x8bfd69;
  FUN_00804958(&local_1c,3);
  return;
}

