// 0080dcd8 FUN_0080dcd8 size=156

bool FUN_0080dcd8(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  DWORD DVar2;
  int iVar3;
  bool bVar4;
  int local_14;
  
  bVar4 = true;
  local_14 = param_3;
  DVar2 = GetCurrentThreadId();
  if (DVar2 != *(DWORD *)(param_1 + 0x24)) {
    FUN_0080dc94(param_1);
    iVar1 = *(int *)(param_1 + 0x28);
    FUN_0080db10(*(int *)(param_1 + 0x20),&local_14);
    bVar4 = *(int *)(local_14 + 0xc) != 0;
    if (bVar4) {
      FUN_0080da80((int *)(param_1 + 0xc));
    }
    while( true ) {
      iVar3 = FUN_0080daa0((int *)(param_1 + 0xc),-0xffff);
      if (iVar3 == 0xffff) break;
      iVar3 = FUN_0080daa0((int *)(param_1 + 0xc),0xffff);
      if (iVar3 != 0) {
        FUN_0080dcc8(param_1);
      }
    }
    FUN_0080dc94(param_1);
    if (bVar4) {
      FUN_0080da8c((int *)(param_1 + 0xc));
    }
    *(DWORD *)(param_1 + 0x24) = DVar2;
    iVar3 = FUN_0080da80((int *)(param_1 + 0x28));
    bVar4 = iVar3 + -1 == iVar1;
  }
  *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 1;
  return bVar4;
}

