// 00869e7c FUN_00869e7c size=63

void FUN_00869e7c(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00869694);
  if ((char)uVar1 == '\0') {
    FUN_00868580(param_1,param_2);
  }
  else {
    (**(code **)(*param_1 + 0x1c))(param_1,param_2[2]);
    param_1[4] = param_2[4];
    param_1[2] = param_1[3];
  }
  return;
}

