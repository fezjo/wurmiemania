// 0085470c FUN_0085470c size=69

void FUN_0085470c(int *param_1,int param_2,char param_3)

{
  bool bVar1;
  undefined4 extraout_ECX;
  
  if (param_3 != '\0') {
    bVar1 = thunk_FUN_0083d369(param_2,param_1[0x89]);
    if (bVar1) {
      param_1[0x89] = *(int *)(param_2 + 0x30);
    }
  }
  bVar1 = thunk_FUN_0083d369(param_2,param_1[0x88]);
  if (bVar1) {
    FUN_00854654(param_1,(int *)0x0,extraout_ECX);
  }
  return;
}

