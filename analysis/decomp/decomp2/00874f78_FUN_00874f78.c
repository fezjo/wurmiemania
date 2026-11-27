// 00874f78 FUN_00874f78 size=46

void FUN_00874f78(int *param_1,uint *param_2)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined1 in_ZF;
  
  FUN_00804d40(param_2,(uint *)param_1[0xe]);
  if (!(bool)in_ZF) {
    FUN_00804988(param_1 + 0xe,param_2);
    *(undefined1 *)(param_1 + 0xf) = 0;
    FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
  }
  return;
}

