// 00808a2c FUN_00808a2c size=51

void FUN_00808a2c(undefined *param_1,int *param_2)

{
  uint cchLength;
  undefined4 *puVar1;
  
  cchLength = FUN_00804bf4((int)param_1);
  puVar1 = (undefined4 *)FUN_00804df4(param_1);
  FUN_00804a24(param_2,puVar1,cchLength);
  if (0 < (int)cchLength) {
    CharLowerBuffA((LPSTR)*param_2,cchLength);
  }
  return;
}

