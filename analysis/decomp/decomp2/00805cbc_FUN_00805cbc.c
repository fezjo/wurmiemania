// 00805cbc FUN_00805cbc size=71

undefined4 FUN_00805cbc(int param_1)

{
  HMODULE pHVar1;
  CHAR local_110 [264];
  
  if (*(int *)(param_1 + 0x10) == 0) {
    GetModuleFileNameA(*(HMODULE *)(param_1 + 4),local_110,0x105);
    pHVar1 = FUN_00805ef8(local_110);
    *(HMODULE *)(param_1 + 0x10) = pHVar1;
    if (pHVar1 == (HMODULE)0x0) {
      *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(param_1 + 4);
    }
  }
  return *(undefined4 *)(param_1 + 0x10);
}

