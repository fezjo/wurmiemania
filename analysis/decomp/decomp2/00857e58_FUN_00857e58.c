// 00857e58 FUN_00857e58 size=56

void FUN_00857e58(void)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if (DAT_008c5bdc != 0) {
    puStack_18 = &LAB_00857e89;
    uStack_1c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_1c;
    FUN_0085a34c(DAT_008c5bdc);
    *in_FS_OFFSET = uStack_1c;
  }
  return;
}

