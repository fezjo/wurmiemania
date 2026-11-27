// 0084e2a4 FUN_0084e2a4 size=73

uint FUN_0084e2a4(int param_1)

{
  int *piVar1;
  undefined4 extraout_ECX;
  uint uVar2;
  undefined4 extraout_EDX;
  
  uVar2 = 0;
  if (PTR_DAT_008c4104[0xd] != '\0') {
    if (*(char *)(param_1 + 0x41) == '\0') {
      uVar2 = (uint)(*(char *)(param_1 + 0x30) == '\x01');
    }
    else {
      piVar1 = FUN_008490a8((POINT *)(param_1 + 0x58));
      if (piVar1 == (int *)0x0) {
        uVar2 = FUN_008587d8(*(int *)PTR_DAT_008c3eb8);
      }
      else {
        uVar2 = FUN_00803d80(piVar1,extraout_EDX,extraout_ECX);
      }
    }
  }
  return uVar2;
}

