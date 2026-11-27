// 008705b0 FUN_008705b0 size=127

void FUN_008705b0(int param_1,undefined4 param_2,int param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int extraout_ECX;
  int iVar4;
  int iVar5;
  
  iVar5 = (*(int **)(param_1 + 0x1c))[2];
  iVar4 = param_3;
  if (iVar5 <= param_4) {
    FUN_00869f64(*(int **)(param_1 + 0x1c),param_4 + 1);
    iVar2 = *(int *)(*(int *)(param_1 + 0x1c) + 0x24);
    iVar3 = *(int *)(*(int *)(param_1 + 0x1c) + 8) + -1;
    iVar4 = extraout_ECX;
    if (iVar5 <= iVar3) {
      iVar3 = (iVar3 - iVar5) + 1;
      do {
        *(undefined4 *)(iVar2 + iVar5 * 4) = 0xffffffff;
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + -1;
        iVar4 = iVar2;
      } while (iVar3 != 0);
    }
  }
  piVar1 = (int *)(*(int *)(*(int *)(param_1 + 0x1c) + 0x24) + param_4 * 4);
  if (*piVar1 == -1) {
    iVar5 = FUN_0086a85c(*(int **)(param_3 + 4),
                         (undefined4 *)(*(int *)(*(int *)(param_1 + 0x20) + 0x24) + param_4 * 0xc),
                         iVar4,0x3f800000);
    *piVar1 = iVar5;
  }
  return;
}

