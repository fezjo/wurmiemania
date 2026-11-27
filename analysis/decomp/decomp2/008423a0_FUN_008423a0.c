// 008423a0 FUN_008423a0 size=69

bool FUN_008423a0(int param_1)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = FUN_00846d98(param_1);
  if ((bVar1) && (*(char *)(param_1 + 0x6a) != '\0')) {
    iVar2 = FUN_00842308(param_1);
    ImageList_EndDrag();
    bVar1 = iVar2 != 0;
    *(undefined1 *)(param_1 + 0x6a) = 0;
    FUN_0084222c(param_1,-1);
    ShowCursor(-1);
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

