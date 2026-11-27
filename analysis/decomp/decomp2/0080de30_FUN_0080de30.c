// 0080de30 FUN_0080de30 size=104

DWORD FUN_0080de30(int param_1,undefined4 param_2,DWORD param_3)

{
  DWORD DVar1;
  DWORD DVar2;
  DWORD local_8;
  
  local_8 = param_3;
  FUN_0080db10(*(int *)(param_1 + 0x20),&local_8);
  *(int *)(local_8 + 0xc) = *(int *)(local_8 + 0xc) + -1;
  DVar1 = local_8;
  if (*(int *)(local_8 + 0xc) == 0) {
    FUN_0080db88(*(undefined4 *)(param_1 + 0x20),(int *)&local_8);
    DVar1 = GetCurrentThreadId();
    if (DVar1 != *(DWORD *)(param_1 + 0x24)) {
      DVar2 = FUN_0080da80((int *)(param_1 + 0xc));
      if (DVar2 == 0xffff) {
        DVar1 = FUN_0080dcac(param_1);
      }
      else {
        DVar1 = DVar2;
        if (((int)DVar2 < 1) && (DVar1 = (int)DVar2 / 0xffff, (int)DVar2 % 0xffff == 0)) {
          DVar1 = FUN_0080dcac(param_1);
        }
      }
    }
  }
  return DVar1;
}

