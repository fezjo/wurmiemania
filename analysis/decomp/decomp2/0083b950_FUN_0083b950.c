// 0083b950 FUN_0083b950 size=120

void FUN_0083b950(int *param_1,int param_2)

{
  byte bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  tagPOINT tStack_10;
  
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  if ((*(byte *)((int)param_1 + 0x51) & 0x10) == 0) {
    if ((param_1[0x12] < 0x8001) && (param_1[0x13] < 0x8001)) {
      bVar1 = FUN_0085089c(CONCAT22(*(short *)(param_2 + 10) >> 0xf,*(undefined2 *)(param_2 + 4)));
      FUN_00803d80(param_1,CONCAT31(extraout_var_00,bVar1),(int)*(short *)(param_2 + 8));
    }
    else {
      FUN_0083b120(param_1,&tStack_10);
      bVar1 = FUN_0085089c(CONCAT22(tStack_10.y._2_2_,*(undefined2 *)(param_2 + 4)));
      FUN_00803d80(param_1,CONCAT31(extraout_var,bVar1),tStack_10.x);
    }
  }
  return;
}

