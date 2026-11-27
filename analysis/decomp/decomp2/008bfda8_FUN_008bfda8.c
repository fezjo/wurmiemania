// 008bfda8 FUN_008bfda8 size=616

void FUN_008bfda8(void)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  int *piVar4;
  int extraout_EDX;
  int iVar5;
  int extraout_EDX_00;
  uint extraout_EDX_01;
  int extraout_EDX_02;
  uint extraout_EDX_03;
  int extraout_EDX_04;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar6;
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
  iVar5 = 4;
  do {
    local_8 = (int *)iVar5;
    iVar5 = (int)local_8 + -1;
  } while ((int)local_8 + -1 != 0);
  local_4288[0] = 0;
  local_14 = (uint *)0x0;
  local_18 = 0;
  local_1c = 0;
  puStack_1290 = &LAB_008c0010;
  uStack_1294 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1294;
  piStack_1298 = (int *)0x8bfdf0;
  FUN_008049cc(&local_1c,0x8c0024);
  piStack_1298 = (int *)0x8bfdf8;
  uVar1 = thunk_FUN_00804e00(&local_1c);
  local_4280 = 0;
  if ((uVar1 == 0) || (*(int *)(uVar1 - 4) == 0)) {
    piStack_1298 = (int *)0x8bfe0c;
    uVar1 = thunk_FUN_00802898(uVar1);
    local_4280 = extraout_EDX;
  }
  local_4280 = uVar1 + local_4280;
  local_4274 = local_4028;
  local_4270 = 0x4000;
  local_427c = 1;
  piStack_1298 = &local_4280;
  piStack_129c = (int *)0x8bfe49;
  local_20 = local_4280;
  local_8 = (int *)RAROpenArchive();
  if (local_4278 == 0) {
    piStack_1298 = (int *)0x8bfe66;
    FUN_008049cc(&local_18,0x8c003c);
    piStack_1298 = (int *)0x8bfe6e;
    uVar1 = thunk_FUN_00804e00(&local_18);
    iVar5 = 0;
    if ((uVar1 == 0) || (*(int *)(uVar1 - 4) == 0)) {
      piStack_1298 = (int *)0x8bfe82;
      uVar1 = thunk_FUN_00802898(uVar1);
      iVar5 = extraout_EDX_00;
    }
    piStack_1298 = (int *)(uVar1 + iVar5);
    piStack_129c = local_8;
    uStack_12a0 = 0x8bfe91;
    RARSetPassword();
    local_4038 = 0;
    piStack_1298 = (int *)local_4264;
    piStack_129c = local_8;
    uStack_12a0 = 0x8bfea9;
    local_c = RARReadHeader();
    while (local_c == 0) {
      piStack_1298 = (int *)0x8bfec9;
      FUN_00804a24((int *)&local_14,local_4160,0x104);
      piStack_1298 = (int *)0x8bfed7;
      FUN_00808b08((int)local_14,local_4288);
      piStack_1298 = (int *)0x8bfee5;
      FUN_008049cc((int *)&local_14,local_4288[0]);
      piStack_1298 = (int *)0x0;
      piStack_129c = (int *)0x0;
      uStack_12a0 = 2;
      piStack_12a4 = local_8;
      uStack_12a8 = 0x8bfef4;
      local_10 = RARProcessFile();
      if (0 < DAT_0092d11c) {
        uVar1 = DAT_0092d11c - 1;
        if (SBORROW4(DAT_0092d11c,1)) {
          piStack_1298 = (int *)0x8bff13;
          uVar1 = thunk_FUN_00802898(uVar1);
        }
        if (-1 < (int)uVar1) {
          local_28 = uVar1 + 1;
          local_24 = 0;
          do {
            uVar6 = local_24 == 0xfff;
            puVar2 = local_14;
            uVar1 = local_24;
            if (0xfff < local_24) {
              piStack_1298 = (int *)0x8bff39;
              puVar2 = (uint *)thunk_FUN_00802898((uint)local_14);
              uVar1 = extraout_EDX_01;
            }
            iVar5 = (int)((longlong)(int)uVar1 * 5);
            if ((longlong)iVar5 != (longlong)(int)uVar1 * 5) {
              piStack_1298 = (int *)0x8bff43;
              puVar2 = (uint *)thunk_FUN_00802898((uint)puVar2);
              iVar5 = extraout_EDX_02;
            }
            piStack_1298 = (int *)0x8bff4f;
            FUN_00804d40(puVar2,*(uint **)(&DAT_00918f2c + iVar5 * 4));
            if ((bool)uVar6) {
              uVar1 = local_24;
              if (0xfff < local_24) {
                piStack_1298 = (int *)0x8bff60;
                uVar1 = thunk_FUN_00802898(local_24);
              }
              uVar3 = (uint)((longlong)(int)uVar1 * 5);
              if ((longlong)(int)uVar3 != (longlong)(int)uVar1 * 5) {
                piStack_1298 = (int *)0x8bff6a;
                uVar3 = thunk_FUN_00802898(uVar3);
              }
              uVar1 = *(uint *)(&DAT_00918f28 + uVar3 * 4);
              if (0x1f < uVar1) {
                piStack_1298 = (int *)0x8bff7b;
                uVar1 = thunk_FUN_00802898(uVar1);
              }
              piVar4 = *(int **)(&DAT_008c89b8 + uVar1 * 4);
              uVar1 = local_24;
              if (0xfff < local_24) {
                piStack_1298 = (int *)0x8bff92;
                piVar4 = (int *)thunk_FUN_00802898((uint)piVar4);
                uVar1 = extraout_EDX_03;
              }
              iVar5 = (int)((longlong)(int)uVar1 * 5);
              if ((longlong)iVar5 != (longlong)(int)uVar1 * 5) {
                piStack_1298 = (int *)0x8bff9c;
                piVar4 = (int *)thunk_FUN_00802898((uint)piVar4);
                iVar5 = extraout_EDX_04;
              }
              piStack_1298 = (int *)0x8bffa8;
              FUN_0081c17c(piVar4,*(undefined **)(&DAT_00918f2c + iVar5 * 4));
              break;
            }
            local_24 = local_24 + 1;
            local_28 = local_28 + -1;
          } while (local_28 != 0);
        }
      }
      piStack_1298 = (int *)0x8bffbe;
      FUN_00809120((undefined *)local_14);
      if (local_10 != 0) goto LAB_008bffea;
      piStack_1298 = (int *)local_4264;
      piStack_129c = local_8;
      uStack_12a0 = 0x8bffd4;
      local_c = RARReadHeader();
    }
    piStack_129c = (int *)0x8bffea;
    piStack_1298 = local_8;
    RARCloseArchive();
  }
LAB_008bffea:
  *in_FS_OFFSET = uStack_1294;
  puStack_128c = &LAB_008c0017;
  puStack_1290 = (undefined1 *)0x8c0002;
  FUN_00804934(local_4288);
  puStack_1290 = (undefined1 *)0x8c000f;
  FUN_00804958(&local_1c,3);
  return;
}

