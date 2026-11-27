// 00802ba0 FUN_00802ba0 size=88

int FUN_00802ba0(undefined *param_1,undefined2 param_2)

{
  ushort uVar1;
  int iVar2;
  
  uVar1 = *(ushort *)(param_1 + 4);
  if ((uVar1 < 0xd7b0) || (0xd7b3 < uVar1)) {
    iVar2 = 0x66;
  }
  else {
    if (uVar1 != 0xd7b0) {
      FUN_00802ff4(param_1);
    }
    *(undefined2 *)(param_1 + 4) = param_2;
    if ((param_1[0x48] == '\0') && (*(int *)(param_1 + 0x18) == 0)) {
      *(code **)(param_1 + 0x18) = FUN_00802cb0;
    }
    iVar2 = (**(code **)(param_1 + 0x18))(param_1);
  }
  if (iVar2 != 0) {
    FUN_008028c4(iVar2);
  }
  return iVar2;
}

