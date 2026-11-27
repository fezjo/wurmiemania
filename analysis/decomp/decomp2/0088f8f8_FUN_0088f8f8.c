// 0088f8f8 FUN_0088f8f8 size=418

void FUN_0088f8f8(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  HWND pHVar3;
  uint uVar4;
  HDC pHVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  uint extraout_EDX_00;
  int iVar6;
  
  if (*(int *)(param_1 + 0x54) != 0) {
    FUN_00804914("Assertion failure");
  }
  uVar1 = FUN_0088f220(*(int *)(param_1 + 0x34),*(int *)(param_1 + 0x38),
                       *(int *)(&DAT_008c3af0 + (uint)*(byte *)(param_1 + 0x58) * 4));
  if ((byte)uVar1 == 0) {
    piVar2 = FUN_0080c3ac((int *)PTR_DAT_00807bec,'\x01',(undefined4 *)"Unsupported video mode");
    FUN_00804350((int)piVar2);
  }
  piVar2 = (int *)FUN_00851e44((int *)PTR_PTR_0084f3b0,'\x01',0);
  *(int **)(param_1 + 0x54) = piVar2;
  if (*(char *)(param_1 + 0xc0) == '\0') {
    FUN_00853904(piVar2,0,extraout_ECX);
  }
  else {
    FUN_00853904(piVar2,CONCAT31((int3)((uint)extraout_EDX >> 8),3),extraout_ECX);
  }
  FUN_00853608((int)piVar2,'\x02');
  iVar6 = -0x10;
  pHVar3 = (HWND)FUN_00840888(piVar2);
  uVar4 = GetWindowLongA(pHVar3,iVar6);
  uVar4 = uVar4 & 0xff3fffff;
  iVar6 = -0x10;
  pHVar3 = (HWND)FUN_00840888(piVar2);
  SetWindowLongA(pHVar3,iVar6,uVar4);
  FUN_0083a2b8((int)piVar2,*(short *)(param_1 + 200));
  FUN_0083a064(piVar2,*(int **)(param_1 + 0xcc));
  FUN_00852c28(piVar2,*(int *)(param_1 + 0x34));
  FUN_00852c58(piVar2,*(int *)(param_1 + 0x38));
  FUN_00853d80(piVar2,2);
  FUN_0088fbcc(param_1);
  *(int *)(param_1 + 0xb8) = piVar2[0xe];
  *(int *)(param_1 + 0xbc) = piVar2[0xf];
  piVar2[0xf] = param_1;
  piVar2[0xe] = (int)&LAB_0088fd30;
  iVar6 = 0;
  pHVar3 = FindWindowA("Shell_TrayWnd",(LPCSTR)0x0);
  ShowWindow(pHVar3,iVar6);
  iVar6 = FUN_008571fc();
  if (iVar6 == *(int *)(param_1 + 0x34)) {
    iVar6 = FUN_008571f0();
    if (iVar6 == *(int *)(param_1 + 0x38)) {
      iVar6 = FUN_00870ec4();
      uVar4 = (uint)*(byte *)(param_1 + 0x58);
      if (iVar6 == *(int *)(&DAT_008c3af0 + uVar4 * 4)) {
        *(undefined1 *)(param_1 + 0x5a) = 0;
        uVar1 = extraout_ECX_00;
        goto LAB_0088fa62;
      }
    }
  }
  FUN_0088f2d8((byte)uVar1,*(uint *)(param_1 + 0xc4));
  *(undefined1 *)(param_1 + 0x5a) = 1;
  uVar1 = extraout_ECX_01;
  uVar4 = extraout_EDX_00;
LAB_0088fa62:
  FUN_0085619c(*(int **)(param_1 + 0x54),uVar4,uVar1);
  FUN_00881f08(*(int *)(param_1 + 0x30),*(int *)(param_1 + 0x34),*(int *)(param_1 + 0x38));
  pHVar3 = (HWND)FUN_00840888(*(int **)(param_1 + 0x54));
  pHVar5 = GetDC(pHVar3);
  FUN_00881cd4(*(int *)(param_1 + 0x30),pHVar5,'\0');
  *(undefined1 *)(param_1 + 0x59) = 1;
  return;
}

