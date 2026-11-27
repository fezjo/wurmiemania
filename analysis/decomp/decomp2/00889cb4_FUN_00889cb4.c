// 00889cb4 FUN_00889cb4 size=84

void FUN_00889cb4(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00886f5c);
  if ((char)uVar1 != '\0') {
    FUN_00889c3c(param_1);
    *(char *)(param_1 + 0x2b) = (char)param_2[0x2b];
    FUN_00874174((int *)param_1[0x2c],(undefined4 *)(param_2[0x2c] + 0x18));
  }
  FUN_00889788(param_1,param_2);
  return;
}

