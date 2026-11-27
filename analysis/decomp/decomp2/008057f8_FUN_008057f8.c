// 008057f8 FUN_008057f8 size=53

uint FUN_008057f8(uint param_1,uint param_2,undefined4 param_3,uint param_4,uint param_5)

{
  uint uVar1;
  
  if (((param_5 & param_4) == 0xffffffff) && ((param_1 | param_2) == 0x80000000)) {
    return 0x7fffffff;
  }
  uVar1 = FUN_0080577c(param_1,param_2,param_3,param_4,param_5);
  return uVar1;
}

