// 0081ce60 FUN_0081ce60 size=102

int FUN_0081ce60(int param_1,int *param_2,undefined4 *param_3)

{
  int local_114;
  char local_110 [4];
  byte local_10c [256];
  
  FUN_00804bd0(local_10c,param_3,0xff);
  local_114 = FUN_00803e08(*param_2,local_10c);
  local_110[0] = local_114 == 0;
  if (*(short *)(param_1 + 0x3a) != 0) {
    (**(code **)(param_1 + 0x38))
              (*(undefined4 *)(param_1 + 0x3c),param_1,param_3,local_110,&local_114);
  }
  if (local_110[0] != '\0') {
    FUN_0081cc6c();
  }
  return local_114;
}

