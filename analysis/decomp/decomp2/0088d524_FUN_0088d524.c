// 0088d524 FUN_0088d524 size=41

undefined4 FUN_0088d524(int param_1,byte param_2)

{
  int iVar1;
  
  iVar1 = FUN_00805a60(*(int *)(param_1 + 0x6c));
  if (iVar1 == 0) {
    FUN_0088d5ac(param_1,-1);
  }
  return *(undefined4 *)(*(int *)(param_1 + 0x6c) + (uint)param_2 * 4);
}

