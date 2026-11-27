// 00818084 FUN_00818084 size=31

undefined4 FUN_00818084(LPCVOID param_1,PVOID param_2)

{
  if (param_2 != (PVOID)0x0) {
    param_1 = FUN_00805c8c(param_1);
    if (param_2 != param_1) {
      return 0;
    }
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

