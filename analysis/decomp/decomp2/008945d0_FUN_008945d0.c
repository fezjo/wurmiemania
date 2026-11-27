// 008945d0 FUN_008945d0 size=173

void FUN_008945d0(undefined4 *param_1,undefined4 *param_2,uint *param_3)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar2;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  uint *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)0x8945e9;
  local_c = param_3;
  local_8 = param_2;
  FUN_00804de4((int)param_3);
  puStack_20 = &LAB_0089467d;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar1 = -1;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  if (*(int *)PTR_DAT_008c3c90 < 1) {
    iVar1 = 0;
    uVar2 = 1;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  }
  else {
    do {
      iVar1 = iVar1 + 1;
      uVar2 = iVar1 == *(int *)PTR_DAT_008c3c90;
      if ((bool)uVar2) break;
      FUN_00804d40(*(uint **)(PTR_DAT_008c3f48 + iVar1 * 0xc),local_c);
    } while (!(bool)uVar2);
  }
  FUN_00804d40(*(uint **)(PTR_DAT_008c3f48 + iVar1 * 0xc),local_c);
  if ((bool)uVar2) {
    *local_8 = *(undefined4 *)(PTR_DAT_008c3f48 + iVar1 * 0xc + 4);
    *param_1 = *(undefined4 *)(PTR_DAT_008c3f48 + iVar1 * 0xc + 8);
  }
  else {
    *local_8 = 0x10;
    *param_1 = 0x10;
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00894684;
  puStack_20 = (undefined1 *)0x89467c;
  FUN_00804934((int *)&local_c);
  return;
}

