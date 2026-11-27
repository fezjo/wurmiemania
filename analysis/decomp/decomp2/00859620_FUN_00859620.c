// 00859620 FUN_00859620 size=124

void FUN_00859620(int param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  if (*(char *)(param_1 + 0xa4) == '\0') {
    if (*(HWND *)(param_1 + 0x30) != (HWND)0x0) {
      SendMessageA(*(HWND *)(param_1 + 0x30),0xb020,1,(LPARAM)&param_4);
    }
  }
  else {
    iVar3 = *(int *)(*(int *)(param_1 + 0xa8) + 8);
    if (-1 < iVar3 + -1) {
      iVar2 = 0;
      do {
        piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0xa8),iVar2);
        if ((*piVar1 == param_4) && (param_5 == piVar1[1])) {
          FUN_0080275c((int)piVar1);
          FUN_008191d4(*(int **)(param_1 + 0xa8),iVar2);
          return;
        }
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  return;
}

