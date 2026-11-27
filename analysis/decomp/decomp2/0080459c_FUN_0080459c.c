// 0080459c FUN_0080459c size=75

void FUN_0080459c(void)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  iVar3 = DAT_008c5640;
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  if (DAT_008c563c != 0) {
    iVar1 = *(int *)(DAT_008c563c + 4);
    puStack_18 = &LAB_008045e2;
    uStack_1c = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_1c;
    while (0 < iVar3) {
      iVar3 = iVar3 + -1;
      pcVar2 = *(code **)(iVar1 + 4 + iVar3 * 8);
      DAT_008c5640 = iVar3;
      if (pcVar2 != (code *)0x0) {
        (*pcVar2)();
      }
    }
    *in_FS_OFFSET = uStack_1c;
  }
  return;
}

