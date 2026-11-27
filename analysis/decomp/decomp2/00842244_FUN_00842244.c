// 00842244 FUN_00842244 size=96

bool FUN_00842244(int *param_1,HWND param_2,int param_3,int param_4)

{
  bool bVar1;
  bool bVar2;
  
  bVar2 = false;
  bVar1 = FUN_00846d98((int)param_1);
  if (bVar1) {
    if (*(char *)((int)param_1 + 0x6a) == '\0') {
      FUN_008421e4(param_1,param_1[0x1e],param_1[0x1c],param_1[0x1d]);
    }
    FUN_00842118((int)param_1);
    bVar2 = FUN_008422a4((int)param_1,param_2,param_3,param_4);
    if (bVar2) {
      ShowCursor(0);
    }
  }
  return bVar2;
}

