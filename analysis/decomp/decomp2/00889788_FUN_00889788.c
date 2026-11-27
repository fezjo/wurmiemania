// 00889788 FUN_00889788 size=90

void FUN_00889788(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00886db4);
  if ((char)uVar1 == '\0') {
    FUN_0087f2f8(param_1,param_2);
    return;
  }
  param_1[0x26] = param_2[0x26];
  *(short *)(param_1 + 0x27) = (short)param_2[0x27];
  param_1[0x28] = param_2[0x28];
  *(char *)(param_1 + 0x29) = (char)param_2[0x29];
  return;
}

