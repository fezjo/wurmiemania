// 0081dd4c FUN_0081dd4c size=66

int FUN_0081dd4c(int param_1,undefined4 param_2,uint param_3)

{
  char cVar1;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  int local_c [2];
  
  cVar1 = FUN_0081d170(param_1,param_2,param_3);
  if (cVar1 == '\x13') {
    FUN_0081ebd0(param_1,extraout_EDX,extraout_ECX);
    FUN_0081d194(param_1,local_c,8);
  }
  else {
    local_c[0] = FUN_0081dce0(param_1,extraout_EDX,extraout_ECX);
  }
  return local_c[0];
}

