// 00857c8c FUN_00857c8c size=86

undefined4 FUN_00857c8c(void)

{
  int iVar1;
  int iVar2;
  undefined4 unaff_EBX;
  int in_stack_00000004;
  
  iVar1 = FUN_00857298(*(int *)(in_stack_00000004 + -0x10));
  iVar1 = iVar1 + -1;
  if (-1 < iVar1) {
    do {
      iVar2 = FUN_00857284(*(int *)(in_stack_00000004 + -0x10),iVar1);
      if ((((*(int *)(iVar2 + 0x30) == 0) && ((*(byte *)(iVar2 + 0x1c) & 0x10) == 0)) &&
          (*(char *)(iVar2 + 0x5b) != '\0')) &&
         ((*(char *)(iVar2 + 0x57) != '\0' && (*(char *)(iVar2 + 0x22b) != '\x01')))) {
        return CONCAT31((int3)((uint)unaff_EBX >> 8),1);
      }
      iVar1 = iVar1 + -1;
    } while (iVar1 != -1);
  }
  return 0;
}

