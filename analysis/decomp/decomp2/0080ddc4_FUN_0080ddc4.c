// 0080ddc4 FUN_0080ddc4 size=106

void FUN_0080ddc4(int param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  DWORD DVar2;
  int iVar3;
  int local_c;
  
  local_c = param_3;
  FUN_0080db10(*(int *)(param_1 + 0x20),&local_c);
  *(int *)(local_c + 0xc) = *(int *)(local_c + 0xc) + 1;
  uVar1 = *(uint *)(local_c + 0xc);
  DVar2 = GetCurrentThreadId();
  if ((DVar2 != *(DWORD *)(param_1 + 0x24)) && (uVar1 < 2)) {
    FUN_0080dcb8(param_1);
    while( true ) {
      iVar3 = FUN_0080da8c((int *)(param_1 + 0xc));
      if (0 < iVar3) break;
      iVar3 = FUN_0080da80((int *)(param_1 + 0xc));
      if (iVar3 == 0xffff) {
        FUN_0080dcac(param_1);
      }
      Sleep(0);
      FUN_0080dcb8(param_1);
    }
  }
  return;
}

