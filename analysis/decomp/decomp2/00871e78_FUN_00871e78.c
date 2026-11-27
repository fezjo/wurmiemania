// 00871e78 FUN_00871e78 size=698

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00871e78(int param_1,undefined4 param_2,char param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_58;
  undefined1 *puStack_54;
  undefined1 *puStack_50;
  int local_3c;
  undefined4 *local_38;
  int local_10;
  undefined1 auStack_c [8];
  
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  puStack_50 = (undefined1 *)0x871ea2;
  puVar1 = FUN_00808834(*(uint *)(param_1 + 0x10));
  puStack_54 = &LAB_00872129;
  uStack_58 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_58;
  local_3c = *(int *)(param_1 + 0xc);
  uVar2 = local_3c - 1;
  puStack_50 = auStack_c + 8;
  if (-1 < (int)uVar2) {
    local_10 = 0;
    puStack_50 = auStack_c + 8;
    local_38 = puVar1;
    do {
      FUN_008719d0(param_1,local_10);
      if (param_3 == '\0') {
        if (0 < local_10) {
          FUN_008719d0(param_1,local_10 + -1);
        }
        if (local_10 < *(int *)(param_1 + 0xc) + -1) {
          FUN_008719d0(param_1,local_10 + 1);
        }
      }
      else {
        FUN_008719d0(param_1,local_10 - 1U & uVar2);
        FUN_008719d0(param_1,local_10 + 1U & uVar2);
      }
      iVar4 = *(int *)(param_1 + 8);
      if (-1 < iVar4 + -1) {
        do {
          FUN_008617a8();
          FUN_008618b0();
          iVar3 = FUN_00861854();
          *(char *)local_38 = (char)iVar3;
          FUN_008618b0();
          iVar3 = FUN_00861854();
          *(char *)((int)local_38 + 1) = (char)iVar3;
          FUN_008618b0();
          iVar3 = FUN_00861854();
          *(char *)((int)local_38 + 2) = (char)iVar3;
          *(undefined1 *)((int)local_38 + 3) = 0xff;
          local_38 = local_38 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      local_10 = local_10 + 1;
      local_3c = local_3c + -1;
    } while (local_3c != 0);
  }
  FUN_00802944(puVar1,*(undefined4 **)(param_1 + 4),*(uint *)(param_1 + 0x10));
  *in_FS_OFFSET = uStack_58;
  puStack_50 = (undefined1 *)0x872130;
  puStack_54 = (undefined1 *)0x872128;
  FUN_0080275c((int)puVar1);
  return;
}

