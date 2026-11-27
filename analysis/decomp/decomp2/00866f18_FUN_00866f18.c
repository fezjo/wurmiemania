// 00866f18 FUN_00866f18 size=112

void FUN_00866f18(void)

{
  undefined *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined *local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined *)0x0;
  local_c = (undefined *)0x0;
  puStack_18 = &LAB_00866f88;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if ((DAT_008c8544 == 0) || (DAT_008c8548 == 0)) {
    FUN_00806798(&PTR_DAT_008620cc,&local_8);
    puVar1 = local_8;
    FUN_00806798(&PTR_DAT_008620c4,(int *)&local_c);
    FUN_00866f98(local_c,puVar1);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00866f8f;
  puStack_18 = (undefined1 *)0x866f87;
  FUN_00804958((int *)&local_c,2);
  return;
}

