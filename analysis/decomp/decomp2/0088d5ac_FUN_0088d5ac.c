// 0088d5ac FUN_0088d5ac size=71

void FUN_0088d5ac(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = FUN_00805a60(*(int *)(param_1 + 0x6c));
  if (iVar1 == 0) {
    FUN_00805c1c((int *)(param_1 + 0x6c),(int)PTR_DAT_0088cb94,1,0x100);
  }
  if (param_2 < 0) {
    param_2 = *(int *)(param_1 + 0x38);
  }
  iVar1 = 0;
  do {
    *(int *)(*(int *)(param_1 + 0x6c) + iVar1 * 4) = param_2;
    iVar1 = iVar1 + 1;
  } while (iVar1 != 0x100);
  return;
}

