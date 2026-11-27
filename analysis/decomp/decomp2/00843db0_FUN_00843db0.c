// 00843db0 FUN_00843db0 size=89

void FUN_00843db0(int param_1,int *param_2,undefined4 param_3)

{
  undefined1 auStackY_90 [128];
  
  if (param_2 != (int *)0x0) {
    if ((int *)param_2[2] != (int *)0x0) {
      FUN_00843d7c((int *)param_2[2],param_2,param_3,auStackY_90 + 0x8c);
    }
    if (param_2[6] == 0) {
      if (param_2[5] != 0) {
        *(int *)(param_2[5] + 8) = param_2[3];
      }
    }
    else {
      *(int *)(param_2[6] + 0xc) = param_2[3];
    }
    if (param_2[3] != 0) {
      *(int *)(param_2[3] + 0x18) = param_2[6];
    }
    if (param_2 == *(int **)(param_1 + 100)) {
      *(undefined4 *)(param_1 + 100) = 0;
    }
    FUN_00803b84(param_2);
  }
  return;
}

