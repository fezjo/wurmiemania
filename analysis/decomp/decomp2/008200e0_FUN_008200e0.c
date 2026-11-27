// 008200e0 FUN_008200e0 size=47

undefined4 FUN_008200e0(int param_1,int *param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((param_1 != 0) && (param_3 != (undefined4 *)0x0)) {
    iVar1 = FUN_00803acc(param_3);
    uVar2 = thunk_FUN_00803db4(*param_2,iVar1);
    if ((char)uVar2 != '\0') {
      return CONCAT31((int3)((uint)uVar2 >> 8),1);
    }
  }
  return 0;
}

