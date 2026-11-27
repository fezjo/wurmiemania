// 0080765c FUN_0080765c size=12

uint FUN_0080765c(uint param_1,uint param_2)

{
  return param_1 | (param_2 & 0xff0000) << 8;
}

