// 00818828 FUN_00818828 size=101

void FUN_00818828(undefined **param_1)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined4 uStack_c;
  
  uStack_c = (undefined1 *)0x818838;
  FUN_00818444(DAT_008c585c);
  puStack_10 = &LAB_0081888d;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  uStack_c = (undefined1 *)((int)register0x00000010 + -4);
  while( true ) {
    uVar1 = FUN_00818468(DAT_008c585c,(int)param_1);
    if ((char)uVar1 != '\0') break;
    FUN_00818450(DAT_008c585c,(int)param_1);
    if (param_1 == (undefined **)PTR_PTR_00816b04) break;
    param_1 = (undefined **)FUN_00803b10((int)param_1);
  }
  *in_FS_OFFSET = uStack_14;
  uStack_c = &LAB_00818894;
  puStack_10 = (undefined1 *)0x81888c;
  FUN_008184fc(DAT_008c585c);
  return;
}

