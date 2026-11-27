// 0083dfbc FUN_0083dfbc size=135

void FUN_0083dfbc(int *param_1,HWND param_2)

{
  undefined4 uVar1;
  undefined2 extraout_var;
  undefined4 uVar2;
  
  if ((param_1[0xc] == 0) && (param_2 != (HWND)param_1[100])) {
    if ((param_1[0x60] == 0) || ((param_1[100] == 0 || (param_2 == (HWND)0x0)))) {
      FUN_0083dde0(param_1);
      param_1[100] = (int)param_2;
    }
    else {
      param_1[100] = (int)param_2;
      SetParent((HWND)param_1[0x60],param_2);
      if ((4 < *(int *)PTR_DAT_008c3cbc) && (*(int *)PTR_DAT_008c40f0 == 2)) {
        uVar2 = 0;
        uVar1 = FUN_00807694(CONCAT22((short)((uint)PTR_DAT_008c40f0 >> 0x10),3),
                             CONCAT22(extraout_var,3));
        FUN_0083b254((int)param_1,0x127,uVar1,uVar2);
      }
    }
    FUN_0083df7c(param_1);
  }
  return;
}

