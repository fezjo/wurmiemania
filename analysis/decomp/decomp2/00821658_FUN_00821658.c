// 00821658 FUN_00821658 size=70

void FUN_00821658(int param_1,undefined *param_2,uint param_3)

{
  undefined4 *puVar1;
  uint local_c;
  
  local_c = param_3;
  local_c = FUN_00804bf4((int)param_2);
  if (0xff < (int)local_c) {
    local_c = 0xff;
  }
  FUN_0081f5e8(param_1,&local_c,1);
  puVar1 = (undefined4 *)FUN_00804df4(param_2);
  FUN_0081f5e8(param_1,puVar1,local_c);
  return;
}

