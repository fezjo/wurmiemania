// 00859df8 FUN_00859df8 size=120

int * FUN_00859df8(int param_1)

{
  int *piVar1;
  HANDLE pvVar2;
  undefined4 extraout_EDX;
  tagPOINT tStack_14;
  
  GetCursorPos(&tStack_14);
  piVar1 = FUN_00838968(&tStack_14,CONCAT31((int3)((uint)extraout_EDX >> 8),1));
  pvVar2 = FUN_00837264();
  if (piVar1 != *(int **)(param_1 + 0x48)) {
    if (((*(int *)(param_1 + 0x48) != 0) && (pvVar2 == (HANDLE)0x0)) ||
       ((pvVar2 != (HANDLE)0x0 && (pvVar2 == *(HANDLE *)(param_1 + 0x48))))) {
      FUN_0083b254(*(int *)(param_1 + 0x48),0xb014,0,0);
    }
    *(int **)(param_1 + 0x48) = piVar1;
    if (((*(int *)(param_1 + 0x48) != 0) && (pvVar2 == (HANDLE)0x0)) ||
       ((pvVar2 != (HANDLE)0x0 && (pvVar2 == *(HANDLE *)(param_1 + 0x48))))) {
      FUN_0083b254(*(int *)(param_1 + 0x48),0xb013,0,0);
    }
  }
  return piVar1;
}

