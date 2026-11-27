// 008b41b0 FUN_008b41b0 size=129

void FUN_008b41b0(void)

{
  uint uVar1;
  undefined3 extraout_var;
  undefined4 *in_FS_OFFSET;
  bool bVar2;
  undefined4 uStack_118;
  undefined1 *puStack_114;
  undefined1 *puStack_110;
  byte local_10c [256];
  int local_c;
  undefined4 local_8;
  
  puStack_110 = local_10c + 0x108;
  local_c = 0;
  puStack_114 = &LAB_008b4231;
  uStack_118 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_118;
  uVar1 = 0;
  local_8 = 0;
  do {
    bVar2 = SCARRY4(local_8,1);
    local_8 = local_8 + 1;
    if (bVar2) {
      thunk_FUN_00802898(uVar1);
    }
    if (local_8 == 0xff) break;
    bVar2 = FUN_0085dd8c(*(int *)(*(int *)(DAT_008c87b4 + 0x308) + 0x44),local_8);
    uVar1 = CONCAT31(extraout_var,bVar2);
  } while (!bVar2);
  FUN_00803598(local_8,(char *)local_10c);
  FUN_00804b98(&local_c,local_10c);
  *in_FS_OFFSET = uStack_118;
  puStack_110 = &LAB_008b4238;
  puStack_114 = (undefined1 *)0x8b4230;
  FUN_00804934(&local_c);
  return;
}

