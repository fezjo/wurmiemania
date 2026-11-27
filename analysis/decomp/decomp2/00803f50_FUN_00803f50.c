// 00803f50 FUN_00803f50 size=15

int * FUN_00803f50(int *param_1,char param_2)

{
  if (param_2 < '\x01') {
    return param_1;
  }
  (**(code **)(*param_1 + -0x18))();
  return param_1;
}

