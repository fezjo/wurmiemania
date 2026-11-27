// 0084daf0 FUN_0084daf0 size=88

void FUN_0084daf0(int *param_1,undefined4 param_2,int param_3,undefined1 param_4)

{
  undefined4 uVar1;
  
  if (param_1[0xe] != 0) {
    uVar1 = FUN_0084d474(param_1);
    if (param_3 == 0) {
      SendMessageA((HWND)param_1[0xe],0xb015,0,0);
    }
    if ((char)uVar1 != '\0') {
      DrawMenuBar((HWND)param_1[0xe]);
    }
  }
  FUN_0084d5ec(param_1,param_2,param_3,param_4);
  return;
}

