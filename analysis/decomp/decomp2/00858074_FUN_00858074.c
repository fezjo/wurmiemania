// 00858074 FUN_00858074 size=47

void FUN_00858074(HWND param_1,int param_2)

{
  bool bVar1;
  
  bVar1 = FUN_0085801c();
  if (bVar1) {
    FUN_0085804c('\0');
  }
  ShowWindow(param_1,param_2);
  if (bVar1) {
    FUN_0085804c('\x01');
  }
  return;
}

