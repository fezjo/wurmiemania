// 0080f92c FUN_0080f92c size=91

undefined4 FUN_0080f92c(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = CONCAT31((int3)((uint)param_2 >> 8),1);
  piVar1 = (int *)(param_4 + -0x100 + param_1 * 4);
  *piVar1 = *piVar1 + 1;
  iVar2 = *(int *)(param_4 + -0x2fc + param_1 * 8);
  if (iVar2 + *(int *)(param_4 + -0x300 + param_1 * 8) <= *(int *)(param_4 + -0x100 + param_1 * 4))
  {
    if (param_1 == 0) {
      uVar3 = 0;
    }
    else {
      *(int *)(param_4 + -0x100 + param_1 * 4) = iVar2;
      uVar3 = FUN_0080f92c(param_1 + -1,param_4,iVar2,param_4);
    }
  }
  return uVar3;
}

