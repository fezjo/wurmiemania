// 00885c60 FUN_00885c60 size=58

void FUN_00885c60(int *param_1,int param_2,char param_3)

{
  int iVar1;
  
  if ((param_3 == '\x01') && (param_1[0x82] != 0)) {
    iVar1 = FUN_00885d58((int)param_1);
    if (param_2 == iVar1) {
      FUN_00885d4c((int)param_1,(int *)0x0);
    }
  }
  FUN_0083958c(param_1,param_2,param_3);
  return;
}

