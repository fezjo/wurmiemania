// 0083d42c FUN_0083d42c size=210

void FUN_0083d42c(int *param_1,int *param_2,undefined4 param_3)

{
  bool bVar1;
  undefined4 uVar2;
  
  FUN_00803d80(param_2,param_1,param_3);
  FUN_0083b254((int)param_1,0xb02c,param_2,1);
  FUN_0083d398((int)param_1,param_2);
  if ((*(byte *)(param_2 + 7) & 2) == 0) {
    FUN_0083b254((int)param_2,0xb009,0,0);
    FUN_0083b254((int)param_2,0xb008,0,0);
    FUN_0083b254((int)param_2,0xb023,0,0);
    FUN_0083b254((int)param_2,0xb03d,0,0);
    uVar2 = FUN_00803d10(param_2,(int)PTR_LAB_008364a4);
    if ((char)uVar2 == '\0') {
      bVar1 = FUN_00840b60((int)param_1);
      if (bVar1) {
        (**(code **)(*param_2 + 0x7c))();
      }
    }
    else {
      FUN_0083b254((int)param_2,0xb011,0,0);
      FUN_0083df7c(param_1);
    }
    FUN_0083d08c(param_1,param_2);
  }
  FUN_0083b254((int)param_1,0xb036,param_2,1);
  return;
}

