// 00893844 FUN_00893844 size=59

void FUN_00893844(int param_1,int param_2,undefined4 param_3)

{
  if ((char)param_3 == '\x01') {
    if (param_2 == *(int *)(param_1 + 0x40)) {
      FUN_00893794(param_1,0,param_3);
    }
    else if (param_2 == *(int *)(param_1 + 0x7c)) {
      FUN_00893810(param_1,0);
    }
  }
  FUN_00821da8(param_1,param_2,(char)param_3);
  return;
}

