// 0082ae34 FUN_0082ae34 size=110

void FUN_0082ae34(int param_1,int *param_2,int param_3)

{
  short local_70 [7];
  undefined4 local_62 [21];
  
  FUN_0082a534(param_1);
  if (param_3 == 0) {
    FUN_0080315c(local_62,0x54,0);
    FUN_0082a7a4(param_1,0,0,(int *)0x0,0,local_62);
  }
  else {
    FUN_0081ba78(param_2,local_70,0xe);
    if (local_70[0] != 0x4d42) {
      FUN_00825fc0();
    }
    FUN_0082a8cc(param_1,param_2,param_3 + -0xe,(undefined1 *)local_70);
  }
  return;
}

