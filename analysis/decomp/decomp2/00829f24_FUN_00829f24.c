// 00829f24 FUN_00829f24 size=33

void FUN_00829f24(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  FUN_0082a218(param_1,param_2,param_3);
  iVar1 = param_1[10];
  *(undefined4 *)(iVar1 + 0x50) = 0;
  *(undefined4 *)(iVar1 + 0x54) = 0;
  FUN_0080de98((undefined4 *)(iVar1 + 0x6c));
  return;
}

