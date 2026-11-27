// 00881420 FUN_00881420 size=62

undefined4 FUN_00881420(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 local_38 [16];
  undefined4 local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 auStack_14 [16];
  
  local_24 = 0x60ad78ec;
  local_28 = 0;
  if (param_4 == 0) {
    local_20 = (undefined1 *)0x0;
  }
  else {
    local_20 = local_38;
  }
  local_1c = param_3;
  local_18 = param_2;
  FUN_0088132c(*(int *)(param_1 + 0x34),local_20,param_3,(int)(auStack_14 + 0x10));
  return local_28;
}

