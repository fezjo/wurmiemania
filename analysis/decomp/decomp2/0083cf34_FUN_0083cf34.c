// 0083cf34 FUN_0083cf34 size=79

undefined4 FUN_0083cf34(void)

{
  int iVar1;
  int iVar2;
  undefined4 unaff_EBX;
  undefined4 uVar3;
  int *piVar4;
  int in_stack_00000004;
  
  piVar4 = (int *)(in_stack_00000004 + -4);
  uVar3 = CONCAT31((int3)((uint)unaff_EBX >> 8),1);
  iVar1 = FUN_0083d5b8(*piVar4);
  iVar1 = iVar1 + -1;
  if (-1 < iVar1) {
    do {
      iVar2 = FUN_0083d57c(*piVar4,iVar1);
      if (*(char *)(iVar2 + 0x5b) != '\0') {
        return uVar3;
      }
      iVar2 = FUN_0083d57c(*piVar4,iVar1);
      if (DAT_0083cf84 != *(char *)(iVar2 + 0x61)) {
        return uVar3;
      }
      iVar1 = iVar1 + -1;
    } while (iVar1 != -1);
  }
  return 0;
}

