// 0081f0d8 FUN_0081f0d8 size=72

void FUN_0081f0d8(int param_1,uint param_2)

{
  undefined4 auStack_108 [64];
  
  while (0 < (int)param_2) {
    if ((int)param_2 < 0x101) {
      FUN_0081d194(param_1,auStack_108,param_2);
      param_2 = 0;
    }
    else {
      FUN_0081d194(param_1,auStack_108,0x100);
      param_2 = param_2 - 0x100;
    }
  }
  return;
}

