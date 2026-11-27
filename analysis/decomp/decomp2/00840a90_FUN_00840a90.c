// 00840a90 FUN_00840a90 size=93

void FUN_00840a90(int param_1,char param_2)

{
  bool bVar1;
  uint uVar2;
  
  if (param_2 != *(char *)(param_1 + 0x1a4)) {
    *(char *)(param_1 + 0x1a4) = param_2;
    bVar1 = FUN_00840b60(param_1);
    if (bVar1) {
      uVar2 = GetWindowLongA(*(HWND *)(param_1 + 0x180),-0x10);
      uVar2 = uVar2 & 0xfffeffff;
      if (param_2 != '\0') {
        uVar2 = uVar2 | 0x10000;
      }
      SetWindowLongA(*(HWND *)(param_1 + 0x180),-0x10,uVar2);
    }
    FUN_0083b254(param_1,0xb028,0,0);
  }
  return;
}

