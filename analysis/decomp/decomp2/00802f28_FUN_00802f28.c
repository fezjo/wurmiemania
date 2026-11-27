// 00802f28 FUN_00802f28 size=140

uint FUN_00802f28(undefined4 *param_1,undefined4 param_2,uint param_3,undefined4 param_4,
                 undefined *param_5,uint param_6,uint *param_7)

{
  int iVar1;
  DWORD DVar2;
  uint local_8;
  
  local_8 = param_3;
  if (param_6 == (*(ushort *)(param_1 + 1) & param_6)) {
    iVar1 = (*(code *)param_5)(*param_1,(int)((ulonglong)
                                              ((longlong)(int)param_1[2] * (longlong)(int)param_3)
                                             >> 0x20),param_3,*param_1,param_2,
                               (int)((longlong)(int)param_1[2] * (longlong)(int)param_3),&local_8,0)
    ;
    if (iVar1 == 0) {
      DVar2 = GetLastError();
      FUN_008028c4(DVar2);
      local_8 = 0;
    }
    else {
      local_8 = local_8 / (uint)param_1[2];
      if (param_7 == (uint *)0x0) {
        if (param_3 != local_8) {
          FUN_008028c4(param_4);
          local_8 = 0;
        }
      }
      else {
        *param_7 = local_8;
      }
    }
  }
  else {
    FUN_008028c4(0x67);
    local_8 = 0;
  }
  return local_8;
}

