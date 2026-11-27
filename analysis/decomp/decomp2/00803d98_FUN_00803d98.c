// 00803d98 FUN_00803d98 size=22

undefined4 FUN_00803d98(int *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined1 in_ZF;
  
  FUN_00803d50(*param_1);
  if ((bool)in_ZF) {
    uVar1 = FUN_00802b84();
    return uVar1;
  }
  return param_2;
}

