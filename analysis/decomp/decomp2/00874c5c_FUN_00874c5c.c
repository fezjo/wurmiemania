// 00874c5c FUN_00874c5c size=43

undefined4 FUN_00874c5c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  
  if (*(int *)(param_1 + 0x2c) == 0) {
    piVar1 = FUN_00827b30((int *)PTR_PTR_00823bf0,'\x01',param_3);
    *(int **)(param_1 + 0x2c) = piVar1;
    piVar1[5] = param_1;
    piVar1[4] = (int)&LAB_00874c50;
  }
  return *(undefined4 *)(param_1 + 0x2c);
}

