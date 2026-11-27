// 00873d60 FUN_00873d60 size=157

void FUN_00873d60(byte *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined4 *)0x0;
  puStack_20 = &LAB_00873dfd;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_2;
  iVar1 = FUN_00805a60(DAT_008c870c);
  FUN_00805c1c(&DAT_008c870c,(int)PTR_DAT_00873d18,1,iVar1 + 1);
  FUN_00805c1c(&DAT_008c8710,(int)PTR_DAT_00873d3c,1,iVar1 + 1);
  FUN_008088f4(param_1,(int *)&local_c);
  FUN_00804988((int *)(DAT_008c870c + iVar1 * 4),local_c);
  *(undefined4 *)(DAT_008c8710 + iVar1 * 4) = local_8;
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00873e04;
  puStack_20 = (undefined1 *)0x873dfc;
  FUN_00804934((int *)&local_c);
  return;
}

