// 00804574 FUN_00804574 size=40

void FUN_00804574(void)

{
  int *piVar1;
  int *in_FS_OFFSET;
  
  if (DAT_008c5638 != (int *)0x0) {
    piVar1 = (int *)*in_FS_OFFSET;
    if (DAT_008c5638 == piVar1) {
      *in_FS_OFFSET = *DAT_008c5638;
      return;
    }
    for (; piVar1 != (int *)0xffffffff; piVar1 = (int *)*piVar1) {
      if ((int *)*piVar1 == DAT_008c5638) {
        *piVar1 = *DAT_008c5638;
        return;
      }
    }
  }
  return;
}

