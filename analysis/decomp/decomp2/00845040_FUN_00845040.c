// 00845040 FUN_00845040 size=25

void FUN_00845040(int param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)PTR_DAT_008c3cd8)();
  *(char *)(param_1 + 0xc) = '\x01' - (iVar1 == 0);
  return;
}

