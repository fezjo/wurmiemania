// 008454b4 FUN_008454b4 size=134

void FUN_008454b4(void)

{
  FUN_00803b84(*(int **)PTR_DAT_008c3eb8);
  *(undefined4 *)PTR_DAT_008c3eb8 = 0;
  FUN_00803b84(*(int **)PTR_DAT_008c40cc);
  *(undefined4 *)PTR_DAT_008c40cc = 0;
  FUN_00803b84(DAT_008c5b3c);
  DAT_008c5b3c = (int *)0x0;
  FUN_00803b84(DAT_008c5b8c);
  GlobalDeleteAtom(DAT_008c5b4a);
  FUN_00804934(&DAT_008c5b50);
  GlobalDeleteAtom(DAT_008c5b48);
  FUN_00804934(&DAT_008c5b4c);
  if (DAT_008c2c38 != (HMODULE)0x0) {
    FreeLibrary(DAT_008c2c38);
  }
  return;
}

