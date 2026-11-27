// 0084db80 FUN_0084db80 size=42

void FUN_0084db80(int *param_1)

{
  (**(code **)(*param_1 + 0x38))(param_1,0,0,0);
  if ((HWND)param_1[0xe] != (HWND)0x0) {
    SendMessageA((HWND)param_1[0xe],0xb015,0,0);
  }
  return;
}

