// 008c0718 FUN_008c0718 size=259

void FUN_008c0718(uint *param_1,undefined4 param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  uint extraout_EDX;
  int iVar4;
  int extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar5;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_1c;
  int local_18;
  char local_11;
  undefined4 local_10;
  uint local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)0x8c072c;
  local_1c = param_2;
  local_8 = param_1;
  FUN_00804de4((int)param_1);
  puStack_24 = &LAB_008c081b;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  if (((DAT_008c8a38 != '\0') && (0 < DAT_0092d11c)) && (DAT_0090856b != '\0')) {
    local_11 = '\0';
    if (0 < DAT_0092d11c) {
      uVar1 = DAT_0092d11c - 1;
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      if (SBORROW4(DAT_0092d11c,1)) {
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        uVar1 = thunk_FUN_00802898(uVar1);
      }
      if (-1 < (int)uVar1) {
        local_18 = uVar1 + 1;
        local_c = 0;
        do {
          uVar5 = local_c == 0xfff;
          puVar2 = local_8;
          uVar1 = local_c;
          if (0xfff < local_c) {
            puVar2 = (uint *)thunk_FUN_00802898((uint)local_8);
            uVar1 = extraout_EDX;
          }
          iVar4 = (int)((longlong)(int)uVar1 * 5);
          if ((longlong)iVar4 != (longlong)(int)uVar1 * 5) {
            puVar2 = (uint *)thunk_FUN_00802898((uint)puVar2);
            iVar4 = extraout_EDX_00;
          }
          FUN_00804d40(puVar2,*(uint **)(&DAT_00918f2c + iVar4 * 4));
          if ((bool)uVar5) {
            local_11 = '\x01';
            uVar1 = local_c;
            if (0xfff < local_c) {
              uVar1 = thunk_FUN_00802898(local_c);
            }
            uVar3 = (uint)((longlong)(int)uVar1 * 5);
            if ((longlong)(int)uVar3 != (longlong)(int)uVar1 * 5) {
              uVar3 = thunk_FUN_00802898(uVar3);
            }
            local_10 = *(undefined4 *)(&DAT_00918f28 + uVar3 * 4);
            break;
          }
          local_c = local_c + 1;
          local_18 = local_18 + -1;
        } while (local_18 != 0);
      }
    }
    if (local_11 != '\0') {
      DAT_0092d139 = 1;
      DAT_0092d13c = local_10;
      DAT_0092d140 = local_c;
    }
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_008c0822;
  puStack_24 = (undefined1 *)0x8c081a;
  FUN_00804934(&local_8);
  return;
}

