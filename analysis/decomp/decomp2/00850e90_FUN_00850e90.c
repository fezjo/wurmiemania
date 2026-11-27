// 00850e90 FUN_00850e90 size=22

bool FUN_00850e90(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_00850e10(param_1);
  return iVar1 < *(int *)(param_1 + 0x10);
}

