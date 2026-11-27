// 0083a4f4 FUN_0083a4f4 size=138

void FUN_0083a4f4(int param_1,char param_2,char param_3)

{
  byte bVar1;
  bool bVar2;
  char cVar3;
  HWND hWnd;
  RECT *lpRect;
  int bErase;
  RECT local_18;
  int local_8;
  
  if (param_2 == '\0') {
    if ((*(byte *)(param_1 + 0x1c) & 0x10) == 0) {
      return;
    }
    if ((*(byte *)(param_1 + 0x51) & 4) != 0) {
      return;
    }
  }
  if (*(int *)(param_1 + 0x30) == 0) {
    return;
  }
  local_8 = param_1;
  bVar2 = FUN_00840b60(*(int *)(param_1 + 0x30));
  if (bVar2) {
    FUN_00839a5c(local_8,&local_18.left);
    if (((param_3 == '\0') && ((*(byte *)(*(int *)(local_8 + 0x30) + 0x50) & 0x40) == 0)) &&
       (cVar3 = FUN_0083a468(), cVar3 == '\0')) {
      bVar1 = 1;
    }
    else {
      bVar1 = 0;
    }
    bErase = -(uint)bVar1;
    lpRect = &local_18;
    hWnd = (HWND)FUN_00840888(*(int **)(local_8 + 0x30));
    InvalidateRect(hWnd,lpRect,bErase);
    return;
  }
  return;
}

