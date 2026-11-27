// 00834eb4 FUN_00834eb4 size=82

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00834eb4(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 *in_FS_OFFSET;
  bool bVar2;
  undefined4 uStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_c = &LAB_00834f06;
  uStack_10 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_10;
  bVar2 = _DAT_008c5b30 == 0;
  _DAT_008c5b30 = _DAT_008c5b30 + -1;
  if (bVar2) {
    DAT_008c5b34 = FUN_00834dc8((int *)PTR_DAT_00834324,'\x01',param_3);
    piVar1 = FUN_008062d4(DAT_008c5b34 + 7);
    FUN_0082d190(DAT_008c5b38,piVar1);
  }
  *in_FS_OFFSET = uStack_10;
  return;
}

