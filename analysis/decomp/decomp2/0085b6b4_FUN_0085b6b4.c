// 0085b6b4 FUN_0085b6b4 size=60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0085b6b4(void)

{
  double *pdVar1;
  int iVar2;
  float10 fVar3;
  
  iVar2 = 0;
  pdVar1 = (double *)&DAT_008c76d8;
  do {
    fVar3 = _DAT_0085b6f8 * ((float10)iVar2 / (float10)_DAT_0085b6f0) * (float10)_DAT_0085b6f4;
    FUN_00802b1c();
    *pdVar1 = (double)fVar3;
    iVar2 = iVar2 + 1;
    pdVar1 = pdVar1 + 1;
  } while (iVar2 != 0x100);
  return;
}

