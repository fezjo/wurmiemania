// 00869d0c FUN_00869d0c size=241

void FUN_00869d0c(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_8;
  
  iVar1 = *(int *)(param_3 + 0x24);
  local_8 = param_1;
  if (param_1 + 1 < param_2) {
    do {
      iVar2 = *(int *)(*(int *)(param_3 + 0x24) + ((uint)(param_2 + local_8) >> 1) * 4);
      iVar5 = local_8;
      iVar6 = param_2;
      do {
        for (; *(int *)(iVar1 + iVar5 * 4) < iVar2; iVar5 = iVar5 + 1) {
        }
        for (; iVar2 < *(int *)(iVar1 + iVar6 * 4); iVar6 = iVar6 + -1) {
        }
        if (iVar5 <= iVar6) {
          uVar3 = *(undefined4 *)(iVar1 + iVar5 * 4);
          *(undefined4 *)(iVar1 + iVar5 * 4) = *(undefined4 *)(iVar1 + iVar6 * 4);
          *(undefined4 *)(iVar1 + iVar6 * 4) = uVar3;
          iVar4 = *(int *)(param_4 + 8);
          uVar3 = *(undefined4 *)(iVar4 + iVar5 * 4);
          *(undefined4 *)(iVar4 + iVar5 * 4) = *(undefined4 *)(iVar4 + iVar6 * 4);
          *(undefined4 *)(iVar4 + iVar6 * 4) = uVar3;
          iVar5 = iVar5 + 1;
          iVar6 = iVar6 + -1;
        }
      } while (iVar5 <= iVar6);
      if (local_8 < iVar6) {
        FUN_00869d0c(local_8,iVar6,param_3,param_4);
      }
      local_8 = iVar5;
    } while (iVar5 < param_2);
  }
  else if ((param_1 < param_2) && (*(int *)(iVar1 + param_2 * 4) < *(int *)(iVar1 + param_1 * 4))) {
    uVar3 = *(undefined4 *)(iVar1 + param_2 * 4);
    *(undefined4 *)(iVar1 + param_2 * 4) = *(undefined4 *)(iVar1 + param_1 * 4);
    *(undefined4 *)(iVar1 + param_1 * 4) = uVar3;
    iVar1 = *(int *)(param_4 + 8);
    uVar3 = *(undefined4 *)(iVar1 + param_2 * 4);
    *(undefined4 *)(iVar1 + param_2 * 4) = *(undefined4 *)(iVar1 + param_1 * 4);
    *(undefined4 *)(iVar1 + param_1 * 4) = uVar3;
  }
  return;
}

