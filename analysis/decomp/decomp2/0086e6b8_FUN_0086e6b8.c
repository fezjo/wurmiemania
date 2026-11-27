// 0086e6b8 FUN_0086e6b8 size=49

int FUN_0086e6b8(undefined4 param_1)

{
  int iVar1;
  
  if ((DAT_008c3540 == (undefined4 *)0x0) || ((int)DAT_008c3540[2] < 1)) {
    return 0;
  }
  iVar1 = FUN_00819334(DAT_008c3540,0);
  iVar1 = (**(code **)(iVar1 + 8))(iVar1,1);
  *(undefined4 *)(iVar1 + 0x28) = param_1;
  return iVar1;
}

