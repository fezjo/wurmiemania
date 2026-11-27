// 00891ea4 FUN_00891ea4 size=46

void FUN_00891ea4(int param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 extraout_ECX;
  
  FUN_00803b84(*(int **)(param_1 + 0x10));
  if (param_2 == (int *)0x0) {
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  else {
    uVar1 = FUN_00803d80(param_2,param_1,extraout_ECX);
    *(undefined4 *)(param_1 + 0x10) = uVar1;
  }
  return;
}

