// 0080dea8 FUN_0080dea8 size=34

undefined4 FUN_0080dea8(undefined4 *param_1)

{
  int iVar1;
  
  if ((param_1 == (undefined4 *)0x0) || (iVar1 = (**(code **)*param_1)(), iVar1 != 0)) {
    return 0;
  }
  return 1;
}

