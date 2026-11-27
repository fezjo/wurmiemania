// 00818964 FUN_00818964 size=71

void FUN_00818964(int param_1,int param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined4 uStack_10;
  
  uStack_10 = (undefined1 *)0x818977;
  FUN_00818444(DAT_008c585c);
  puStack_14 = &LAB_008189ab;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  uStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_0081837c(DAT_008c585c,param_1,param_2);
  *in_FS_OFFSET = uStack_18;
  uStack_10 = &LAB_008189b2;
  puStack_14 = (undefined1 *)0x8189aa;
  FUN_008184fc(DAT_008c585c);
  return;
}

