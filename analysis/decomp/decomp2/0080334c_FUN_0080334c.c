// 0080334c FUN_0080334c size=106

undefined4 * FUN_0080334c(undefined *param_1,int *param_2)

{
  undefined4 *local_10c;
  byte local_108 [252];
  undefined4 uStack_c;
  
  uStack_c = 0x803359;
  FUN_00804934(param_2);
  local_10c = (undefined4 *)0x80336d;
  FUN_00803340(param_1,local_108,0xff);
  local_10c = (undefined4 *)0x803376;
  local_10c = (undefined4 *)FUN_00804b98(param_2,local_108);
  while (local_108[0] == 0xff) {
    local_10c = (undefined4 *)0x80338a;
    FUN_00803340(param_1,local_108,0xff);
    local_10c = (undefined4 *)0x0;
    FUN_00804b98((int *)&local_10c,local_108);
    FUN_00804bfc(param_2,local_10c);
    FUN_00804934((int *)&local_10c);
  }
  return local_10c;
}

