// 0084d584 FUN_0084d584 size=56

void FUN_0084d584(int *param_1,int param_2)

{
  DWORD extraout_ECX;
  undefined4 extraout_EDX;
  
  param_1[0xe] = param_2;
  FUN_0084d474(param_1);
  if ((PTR_DAT_008c4104[0xd] != '\0') && (param_2 != 0)) {
    if (*(char *)((int)param_1 + 0x41) == '\0') {
      FUN_0084d508(param_1);
    }
    else {
      FUN_0084da3c(param_1,extraout_EDX,extraout_ECX);
    }
  }
  return;
}

