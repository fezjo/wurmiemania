// 00818ca4 FUN_00818ca4 size=63

int FUN_00818ca4(undefined4 param_1)

{
  code *pcVar1;
  int iVar2;
  int iVar3;
  
  if ((DAT_008c5860 != (undefined4 *)0x0) && (iVar3 = DAT_008c5860[2] + -1, -1 < iVar3)) {
    do {
      pcVar1 = (code *)FUN_00819334(DAT_008c5860,iVar3);
      iVar2 = (*pcVar1)(param_1);
      if (iVar2 != 0) {
        return iVar2;
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  return 0;
}

