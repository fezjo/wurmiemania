// 00820344 FUN_00820344 size=125

undefined4 FUN_00820344(void)

{
  bool bVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  undefined4 uVar4;
  int in_stack_00000004;
  
  uVar4 = CONCAT31((int3)((uint)unaff_EBX >> 8),1);
  piVar2 = (int *)FUN_0081574c(*(int **)(in_stack_00000004 + -4),
                               *(undefined4 **)(in_stack_00000004 + -8));
  if ((piVar2 == (int *)0x0) && (bVar1 = FUN_008202ec(), !bVar1)) {
    return 0;
  }
  uVar3 = FUN_00803d10(piVar2,(int)PTR_PTR_00816b04);
  if ((char)uVar3 != '\0') {
    uVar3 = FUN_00803d10(piVar2,(int)PTR_PTR_00817974);
    if (((char)uVar3 == '\0') || ((*(byte *)(piVar2 + 9) & 4) != 0)) {
      uVar4 = 0;
    }
    else {
      bVar1 = FUN_008202ec();
      if ((!bVar1) && (piVar2[2] != 0)) {
        uVar4 = 0;
      }
    }
  }
  return uVar4;
}

