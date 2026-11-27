// 0083ed64 FUN_0083ed64 size=189

void FUN_0083ed64(int *param_1,int param_2)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  BOOL BVar4;
  
  if ((((*(char *)((int)param_1 + 0x1a5) == '\0') || ((*(byte *)(param_1 + 0x14) & 0x10) == 0)) ||
      (param_1[0xc] == 0)) || ((*(byte *)(*(int *)(param_2 + 8) + 0x18) & 8) != 0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if ((*(byte *)(*(int *)(param_2 + 8) + 0x18) & 2) == 0) {
    BVar4 = IsWindowVisible((HWND)param_1[0x60]);
    if (BVar4 == 0) goto LAB_0083eda9;
    bVar2 = true;
  }
  else {
LAB_0083eda9:
    bVar2 = false;
  }
  if ((*(byte *)(*(int *)(param_2 + 8) + 0x18) & 1) == 0) {
    BVar4 = IsWindowVisible((HWND)param_1[0x60]);
    if (BVar4 != 0) {
      bVar3 = true;
      goto LAB_0083edd1;
    }
  }
  bVar3 = false;
LAB_0083edd1:
  if ((bVar1) && (bVar2 || bVar3)) {
    FUN_00840790((int)param_1);
  }
  if ((*(byte *)((int)param_1 + 0x55) & 2) == 0) {
    FUN_00840b6c((int)param_1);
  }
  FUN_0083bb88(param_1,param_2);
  if ((bVar1) && ((bVar2 || bVar3 || ((*(byte *)(*(int *)(param_2 + 8) + 0x18) & 0xc0) != 0)))) {
    FUN_00840790((int)param_1);
  }
  return;
}

