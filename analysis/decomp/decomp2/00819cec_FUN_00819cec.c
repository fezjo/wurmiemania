// 00819cec FUN_00819cec size=46

void FUN_00819cec(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  (**(code **)(*piVar1 + 0x10))(piVar1,0);
  FUN_00819930(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

