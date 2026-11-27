// 0080ceb4 FUN_0080ceb4 size=100

int FUN_0080ceb4(undefined *param_1,int param_2)

{
  int iVar1;
  int local_10;
  int local_c;
  
  local_10 = 0;
  if (0 < param_2) {
    iVar1 = FUN_00804bf4((int)param_1);
    if (param_2 <= iVar1) {
      if ((param_2 < 2) || (DAT_008c574c == '\0')) {
        local_10 = param_2;
      }
      else {
        FUN_0080ce24(param_1,param_2 + -1,&local_c,&local_10);
        if ((param_2 + -1 <= local_c) && (iVar1 = FUN_00804bf4((int)param_1), local_10 < iVar1)) {
          return local_10 + 1;
        }
        local_10 = 0;
      }
    }
  }
  return local_10;
}

