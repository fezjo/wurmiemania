// 00868e0c FUN_00868e0c size=56

void FUN_00868e0c(int param_1,int param_2)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x10) < param_2) {
    FUN_00868de4(param_1,param_2);
  }
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 < param_2) {
    FUN_0080315c((undefined4 *)(*(int *)(param_1 + 8) + iVar1 * 4),(param_2 - iVar1) * 4,0);
  }
  *(int *)(param_1 + 0xc) = param_2;
  return;
}

