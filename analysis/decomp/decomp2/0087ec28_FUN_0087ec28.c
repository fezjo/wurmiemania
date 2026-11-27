// 0087ec28 FUN_0087ec28 size=40

int FUN_0087ec28(int *param_1)

{
  int *piVar1;
  
  if (param_1[0x21] == 0) {
    piVar1 = FUN_0087efe4((int *)PTR_LAB_0087a70c,'\x01',param_1);
    param_1[0x21] = (int)piVar1;
  }
  return param_1[0x21];
}

