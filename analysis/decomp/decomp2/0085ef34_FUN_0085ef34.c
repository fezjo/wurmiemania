// 0085ef34 FUN_0085ef34 size=105

void FUN_0085ef34(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  if ((-1 < param_2) && (param_2 < 0x10f)) {
    if (param_3 < 0) {
      param_3 = 0;
    }
    if (param_2 == 0x20) {
      *(undefined4 *)(param_1 + 0x27c4) = 0xffffffff;
    }
    else {
      *(int *)(param_1 + 0x2744 + param_2 * 4) = param_3;
      if (*(int *)(param_1 + 0x2024) != 0) {
        iVar1 = FUN_0085e958(*(int **)(param_1 + 0x2024));
        if (iVar1 != 0) {
          *(undefined4 *)(param_1 + 0x2744 + param_2 * 4) = 0xffffffff;
        }
      }
    }
  }
  return;
}

