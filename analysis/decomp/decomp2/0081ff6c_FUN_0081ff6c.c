// 0081ff6c FUN_0081ff6c size=87

void FUN_0081ff6c(int param_1,undefined4 param_2,undefined4 param_3,uint param_4,int param_5)

{
  if (param_5 == -1) {
    if (param_4 < 0x80000000) goto LAB_0081ffa6;
  }
  else if (param_5 < -1) goto LAB_0081ffa6;
  if (param_5 == 0) {
    if (param_4 < 0x80000000) {
LAB_0081ff98:
      FUN_0081fef8(param_1,param_4,param_3);
      return;
    }
  }
  else if (param_5 < 1) goto LAB_0081ff98;
LAB_0081ffa6:
  FUN_00821840(param_1,0x13,param_3);
  FUN_0081f5e8(param_1,&param_4,8);
  return;
}

