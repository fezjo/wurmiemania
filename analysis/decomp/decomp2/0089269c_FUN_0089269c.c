// 0089269c FUN_0089269c size=57

void FUN_0089269c(int param_1,int param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  char cVar1;
  
  cVar1 = (char)param_3;
  if (cVar1 == '\x01') {
    if (param_2 == *(int *)(param_1 + 0x38)) {
      FUN_00892bd0(param_1,0,param_3);
      param_3 = extraout_ECX;
    }
    if (param_2 == *(int *)(param_1 + 0x74)) {
      FUN_00892a90(param_1,0,param_3);
    }
  }
  FUN_00821da8(param_1,param_2,cVar1);
  return;
}

