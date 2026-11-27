// 00856524 FUN_00856524 size=110

void FUN_00856524(int param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  
  if (*(char *)(param_1 + 0x1a6) != '\0') {
    iVar1 = FUN_0083d5b8(param_1);
    if (-1 < iVar1 + -1) {
      iVar4 = 0;
      do {
        piVar2 = (int *)FUN_0083d57c(param_1,iVar4);
        if (((*(byte *)((int)piVar2 + 0x51) & 0x80) != 0) && (*(char *)((int)piVar2 + 0x57) != '\0')
           ) {
          (**(code **)(*piVar2 + 0x78))();
        }
        uVar3 = FUN_00803d10(piVar2,(int)PTR_LAB_008364a4);
        if ((char)uVar3 != '\0') {
          FUN_00856524((int)piVar2);
        }
        iVar4 = iVar4 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  return;
}

