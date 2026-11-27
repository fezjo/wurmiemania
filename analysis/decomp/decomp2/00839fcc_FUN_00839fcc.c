// 00839fcc FUN_00839fcc size=59

void FUN_00839fcc(int *param_1,uint param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  if ((char)param_2 != *(char *)((int)param_1 + 0x57)) {
    FUN_00803d80(param_1,param_2,param_3);
    *(char *)((int)param_1 + 0x57) = (char)param_2;
    FUN_0083b254((int)param_1,0xb00b,param_2 & 0xff,0);
    FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
  }
  return;
}

