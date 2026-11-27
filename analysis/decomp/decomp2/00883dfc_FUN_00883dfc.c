// 00883dfc FUN_00883dfc size=43

void FUN_00883dfc(int param_1)

{
  float10 in_ST0;
  
  FUN_00883d34(param_1);
  *(double *)(param_1 + 0x68) =
       (double)((in_ST0 - (float10)*(double *)(param_1 + 0x70)) *
               (float10)*(double *)(param_1 + 0x38));
  return;
}

