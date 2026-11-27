// 00881fcc FUN_00881fcc size=305

void FUN_00881fcc(int param_1)

{
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar1;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  uint local_c;
  undefined1 local_8 [4];
  
  FUN_008742ac(*(int *)(param_1 + 0x118));
  glLightModelfv();
  if ((*(byte *)(param_1 + 0x11f) & 8) == 0) {
    glLightModeli();
    uVar1 = extraout_EDX_00;
  }
  else {
    glLightModeli();
    uVar1 = extraout_EDX;
  }
  FUN_00881f94('\x01',CONCAT31((int3)((uint)uVar1 >> 8),0xc),0xba1,(int)(local_8 + 4));
  FUN_00881f94(*(char *)(param_1 + 0x10f),CONCAT31((int3)((uint)extraout_EDX_01 >> 8),5),0xb71,
               (int)(local_8 + 4));
  FUN_00881f94(*(char *)(param_1 + 0x10c),CONCAT31((int3)((uint)extraout_EDX_02 >> 8),4),0xb44,
               (int)(local_8 + 4));
  FUN_00881f94(*(char *)(param_1 + 0x10e),CONCAT31((int3)((uint)extraout_EDX_03 >> 8),8),0xb50,
               (int)(local_8 + 4));
  FUN_00881f94(*(char *)(param_1 + 0x10d),CONCAT31((int3)((uint)extraout_EDX_04 >> 8),7),0xb60,
               (int)(local_8 + 4));
  glGetIntegerv();
  FUN_00881f94(local_c < 8,CONCAT31((int3)((uint)extraout_EDX_05 >> 8),6),0xbd0,(int)(local_8 + 4));
  glDepthFunc();
  glHint();
  if (*(byte *)(param_1 + 0x121) < 2) {
    glShadeModel();
  }
  else if (*(byte *)(param_1 + 0x121) == 2) {
    glShadeModel();
  }
  else {
    FUN_00804914("Assertion failure");
  }
  return;
}

