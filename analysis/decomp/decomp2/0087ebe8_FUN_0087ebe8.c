// 0087ebe8 FUN_0087ebe8 size=40

int FUN_0087ebe8(int *param_1)

{
  int *piVar1;
  
  if (param_1[0x20] == 0) {
    piVar1 = FUN_0087eda4((int *)PTR_PTR_0087a4e0,'\x01',param_1);
    param_1[0x20] = (int)piVar1;
  }
  return param_1[0x20];
}

