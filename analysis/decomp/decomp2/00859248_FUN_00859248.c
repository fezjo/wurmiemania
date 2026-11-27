// 00859248 FUN_00859248 size=75

void FUN_00859248(int param_1,int *param_2)

{
  uint uVar1;
  CHAR local_108 [256];
  
  if (*(char *)(param_1 + 0xa4) == '\0') {
    FUN_00804988(param_2,*(undefined4 **)(param_1 + 0x8c));
  }
  else {
    uVar1 = GetWindowTextA(*(HWND *)(param_1 + 0x30),local_108,0x100);
    FUN_00804a24(param_2,(undefined4 *)local_108,uVar1);
  }
  return;
}

