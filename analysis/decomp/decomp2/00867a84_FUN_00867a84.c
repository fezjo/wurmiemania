// 00867a84 FUN_00867a84 size=32

undefined4 FUN_00867a84(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 == (undefined4 *)0x0) {
    return 0;
  }
  iVar1 = FUN_00803acc(param_1);
  uVar2 = (**(code **)(iVar1 + 0xc))(iVar1,1,param_2);
  return uVar2;
}

