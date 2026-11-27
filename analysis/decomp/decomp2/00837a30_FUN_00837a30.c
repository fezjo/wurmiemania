// 00837a30 FUN_00837a30 size=408

undefined1 FUN_00837a30(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  HWND pHVar1;
  int *piVar2;
  DWORD dwThreadId;
  undefined4 uVar3;
  BOOL BVar4;
  DWORD extraout_ECX;
  code *lpfn;
  RECT local_40;
  tagRECT local_30;
  int local_20;
  HWND local_1c;
  HWND local_18;
  undefined4 local_14;
  undefined4 local_10;
  char local_c;
  undefined1 local_5;
  
  local_5 = 1;
  local_18 = FUN_00837e80((POINT *)(param_4 + -9));
  pHVar1 = GetWindow(local_18,4);
  if (pHVar1 != *(HWND *)(*(int *)PTR_DAT_008c3eb8 + 0x30)) {
    piVar2 = FUN_00836f9c(local_18,*(int *)PTR_DAT_008c3eb8,extraout_ECX);
    if (piVar2 == (int *)0x0) {
      return local_5;
    }
    while ((int *)piVar2[0xc] != (int *)0x0) {
      piVar2 = (int *)piVar2[0xc];
    }
    local_18 = (HWND)FUN_00840888(piVar2);
  }
  if (local_18 != (HWND)0x0) {
    piVar2 = param_1;
    while ((int *)piVar2[0xc] != (int *)0x0) {
      piVar2 = (int *)piVar2[0xc];
    }
    local_1c = (HWND)FUN_00840888(piVar2);
    if (local_1c != local_18) {
      piVar2 = *(int **)(*(int *)(param_4 + -0x10) + 0x30);
      if (piVar2 == (int *)0x0) {
        uVar3 = FUN_00803d10(*(int **)(param_4 + -0x10),(int)PTR_LAB_008364a4);
        if ((char)uVar3 == '\0') {
          local_20 = 0;
        }
        else {
          local_20 = FUN_00840888(*(int **)(param_4 + -0x10));
        }
      }
      else {
        while ((int *)piVar2[0xc] != (int *)0x0) {
          piVar2 = (int *)piVar2[0xc];
        }
        local_20 = FUN_00840888(piVar2);
      }
      local_c = '\0';
      local_14 = *(undefined4 *)(param_4 + -9);
      local_10 = *(undefined4 *)(param_4 + -5);
      piVar2 = &local_20;
      lpfn = FUN_008379c4;
      dwThreadId = GetCurrentThreadId();
      EnumThreadWindows(dwThreadId,lpfn,(LPARAM)piVar2);
      if (local_c != '\0') {
        GetWindowRect(local_18,&local_30);
        FUN_00803d80(param_1,*(undefined4 *)(param_4 + -0x10),&local_40);
        uVar3 = FUN_00803d10(DAT_008c5b5c,(int)PTR_PTR_00835224);
        if (((((char)uVar3 == '\0') || (*(int *)(DAT_008c5b5c[0xe] + 0xa0) == 0)) ||
            (pHVar1 = (HWND)FUN_00840888(*(int **)(DAT_008c5b5c[0xe] + 0xa0)), pHVar1 != local_18))
           && (BVar4 = IntersectRect(&local_30,&local_30,&local_40), BVar4 != 0)) {
          local_5 = 0;
        }
      }
    }
  }
  return local_5;
}

