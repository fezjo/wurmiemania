// 00822c8c FUN_00822c8c size=38

void FUN_00822c8c(HWND param_1)

{
  code *pcVar1;
  
  pcVar1 = (code *)GetWindowLongA(param_1,-4);
  DestroyWindow(param_1);
  if (pcVar1 != DefWindowProcA) {
    FUN_00822bb4((int)pcVar1);
  }
  return;
}

