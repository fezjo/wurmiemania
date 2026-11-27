// 00808d1c FUN_00808d1c size=37

void FUN_00808d1c(uint param_1,uint param_2,int *param_3)

{
  uint extraout_ECX;
  undefined4 auStack_204 [128];
  
  if (0x20 < param_2) {
    param_2 = 0;
  }
  FUN_00808bbc(param_1,param_2,0x10);
  FUN_00804a24(param_3,auStack_204 + 0x80,extraout_ECX);
  return;
}

