// 0085666c FUN_0085666c size=123

undefined4 FUN_0085666c(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int iVar4;
  
  if ((*(char *)(param_1 + 0x1a6) != '\0') && (iVar1 = FUN_0083d5b8(param_1), -1 < iVar1 + -1)) {
    iVar4 = 0;
    do {
      piVar2 = (int *)FUN_0083d57c(param_1,iVar4);
      if (((*(char *)((int)piVar2 + 0x57) != '\0') &&
          (uVar3 = FUN_0085663c(piVar2,extraout_EDX,extraout_ECX,param_4), (char)uVar3 != '\0')) ||
         ((uVar3 = FUN_00803d10(piVar2,(int)PTR_LAB_008364a4), (char)uVar3 != '\0' &&
          (uVar3 = FUN_0085666c((int)piVar2,extraout_EDX_00,extraout_ECX_00,param_4),
          (char)uVar3 != '\0')))) {
        return CONCAT31((int3)((uint)uVar3 >> 8),1);
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return 0;
}

