// 00850e10 FUN_00850e10 size=127

int FUN_00850e10(int param_1)

{
  HWND hWnd;
  int iVar1;
  int extraout_ECX;
  undefined2 extraout_var;
  int iVar2;
  undefined1 local_10 [12];
  
  iVar2 = -0x10;
  hWnd = (HWND)FUN_00840888(*(int **)(param_1 + 4));
  GetWindowLongA(hWnd,iVar2);
  if (*(char *)(param_1 + 0x18) == '\x01') {
    iVar1 = FUN_00850d94(0,CONCAT22(extraout_var,0x15),extraout_ECX,(int)(local_10 + 0xc));
    iVar2 = FUN_00839b04(*(int **)(param_1 + 4));
    iVar1 = iVar1 + iVar2;
  }
  else {
    iVar1 = FUN_00850d94(1,CONCAT22(extraout_var,0x14),extraout_ECX,(int)(local_10 + 0xc));
    iVar2 = FUN_00839ac0(*(int **)(param_1 + 4));
    iVar1 = iVar1 + iVar2;
  }
  return iVar1;
}

