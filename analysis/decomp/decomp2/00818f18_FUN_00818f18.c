// 00818f18 FUN_00818f18 size=143

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00818f18(undefined4 *param_1,undefined4 param_2)

{
  undefined **ppuVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined1 *puVar2;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  char local_e;
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  puVar2 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_14 = (undefined1 *)0x818f2e;
  local_c = param_2;
  local_8 = param_1;
  (**(code **)(*DAT_008c5848 + 0x14))();
  puStack_18 = &LAB_00818fc6;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  local_e = DAT_00818fd8 == (*(ushort *)(local_8 + 7) & _DAT_00818fd4);
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if ((bool)local_e) {
    puStack_20 = (undefined1 *)0x818f63;
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00818d8c();
  }
  puStack_24 = &LAB_00818fa7;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  ppuVar1 = (undefined **)FUN_00803acc(local_8);
  local_d = FUN_00818e70(ppuVar1,extraout_EDX,extraout_ECX,(int)puVar2);
  if (local_e != '\0') {
    FUN_00818de4();
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00818fae;
  if (local_e != '\0') {
    puStack_24 = (undefined1 *)0x818fa6;
    FUN_00818e14();
  }
  return;
}

