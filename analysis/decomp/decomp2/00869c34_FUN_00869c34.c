// 00869c34 FUN_00869c34 size=215

void FUN_00869c34(int param_1,int param_2,int param_3,undefined4 *param_4)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int local_8;
  
  local_8 = param_1;
  if (param_2 - param_1 < 2) {
    if ((0 < param_2 - param_1) &&
       (*(float *)(*(int *)(param_3 + 0x24) + param_2 * 4) <
        *(float *)(*(int *)(param_3 + 0x24) + param_1 * 4))) {
      FUN_0086a08c(param_3,param_1,param_2);
      FUN_008192c4(param_4,param_1,param_2);
    }
  }
  else {
    do {
      fVar1 = *(float *)(*(int *)(param_3 + 0x24) + ((uint)(param_2 + local_8) >> 1) * 4);
      iVar2 = local_8;
      iVar3 = param_2;
      do {
        for (; *(float *)(*(int *)(param_3 + 0x24) + iVar2 * 4) < fVar1; iVar2 = iVar2 + 1) {
        }
        for (; fVar1 < *(float *)(*(int *)(param_3 + 0x24) + iVar3 * 4); iVar3 = iVar3 + -1) {
        }
        if (iVar2 <= iVar3) {
          FUN_0086a08c(param_3,iVar2,iVar3);
          FUN_008192c4(param_4,iVar2,iVar3);
          iVar2 = iVar2 + 1;
          iVar3 = iVar3 + -1;
        }
      } while (iVar2 <= iVar3);
      if (local_8 < iVar3) {
        FUN_00869c34(local_8,iVar3,param_3,param_4);
      }
      local_8 = iVar2;
    } while (iVar2 < param_2);
  }
  return;
}

