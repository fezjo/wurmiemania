// 0080cf18 FUN_0080cf18 size=96

int FUN_0080cf18(undefined *param_1,int param_2)

{
  int iVar1;
  int local_10;
  int local_c;
  
  local_10 = 0;
  if (0 < param_2) {
    iVar1 = FUN_00804bf4((int)param_1);
    if (iVar1 < param_2) {
      param_2 = FUN_00804bf4((int)param_1);
    }
    if (DAT_008c574c == '\0') {
      local_10 = param_2;
    }
    else {
      FUN_0080ce24(param_1,param_2,&local_c,&local_10);
      iVar1 = FUN_00804bf4((int)param_1);
      if (iVar1 < local_10) {
        local_10 = FUN_00804bf4((int)param_1);
      }
    }
  }
  return local_10;
}

