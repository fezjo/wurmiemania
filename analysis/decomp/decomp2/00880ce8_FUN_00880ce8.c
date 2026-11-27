// 00880ce8 FUN_00880ce8 size=78

void FUN_00880ce8(int param_1,int *param_2)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_LAB_0087b760);
  if ((char)uVar1 != '\0') {
    FUN_00880c90(param_1,(int)param_2);
  }
  iVar2 = FUN_0087d104((int)param_2);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      piVar3 = (int *)FUN_0087d0e4((int)param_2,iVar4);
      FUN_00880ce8(param_1,piVar3);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

