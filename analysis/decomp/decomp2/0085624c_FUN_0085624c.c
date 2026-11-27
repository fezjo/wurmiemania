// 0085624c FUN_0085624c size=488

void FUN_0085624c(int *param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  HWND pHVar4;
  HWND pHVar5;
  undefined4 extraout_ECX;
  uint extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  uint uVar6;
  undefined4 uVar7;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  UINT UVar8;
  WPARAM WVar9;
  LPARAM LVar10;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 *local_24;
  HWND local_20;
  undefined4 local_1c;
  undefined2 local_16;
  undefined4 local_14;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = (undefined4 *)0x0;
  puStack_34 = &LAB_00856514;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_8 = param_1;
  FUN_0083891c();
  if (*(char *)((int)local_8 + 0x57) == '\0') {
    cVar2 = (**(code **)(*local_8 + 0x50))();
    if (((cVar2 != '\0') && ((*(byte *)(local_8 + 0xbd) & 8) == 0)) &&
       (*(char *)((int)local_8 + 0x22f) != '\x01')) goto LAB_008562bd;
  }
  FUN_00806798((undefined4 *)PTR_PTR_008c3d94,(int *)&local_24);
  piVar3 = FUN_0080c3ac((int *)PTR_DAT_00816994,'\x01',local_24);
  FUN_00804350((int)piVar3);
LAB_008562bd:
  pHVar4 = GetCapture();
  if (pHVar4 != (HWND)0x0) {
    LVar10 = 0;
    WVar9 = 0;
    UVar8 = 0x1f;
    pHVar4 = GetCapture();
    uStack_4c = (undefined1 *)0x8562d7;
    SendMessageA(pHVar4,UVar8,WVar9,LVar10);
  }
  ReleaseCapture();
  FUN_008586ec(DAT_008c5bdc);
  *in_FS_OFFSET = (int)register0x00000010 + -0x44;
  *(byte *)(local_8 + 0xbd) = *(byte *)(local_8 + 0xbd) | 8;
  local_20 = GetActiveWindow();
  local_14 = DAT_008c2d5c;
  FUN_008193b0(*(int **)(DAT_008c5be0 + 0x7c),0,*(int *)(DAT_008c5be0 + 0x78));
  *(int **)(DAT_008c5be0 + 0x78) = local_8;
  local_16 = *(undefined2 *)(DAT_008c5be0 + 0x44);
  FUN_0085771c(DAT_008c5be0,0);
  local_1c = *(undefined4 *)(DAT_008c5be0 + 0x48);
  local_10 = FUN_00850624(0);
  uStack_4c = &LAB_008564d5;
  uStack_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_50;
  puStack_54 = (undefined1 *)0x856374;
  FUN_0085619c(local_8,0,extraout_ECX);
  puStack_58 = &LAB_00856434;
  uStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_5c;
  LVar10 = 0;
  WVar9 = 0;
  UVar8 = 0xb000;
  puStack_54 = (undefined1 *)((int)register0x00000010 + -4);
  pHVar4 = (HWND)FUN_00840888(local_8);
  SendMessageA(pHVar4,UVar8,WVar9,LVar10);
  uVar7 = 0;
  local_8[0x93] = 0;
  uVar6 = extraout_ECX_00;
  do {
    FUN_008595a0(DAT_008c5bdc,uVar7,uVar6);
    uVar6 = extraout_ECX_01;
    uVar7 = extraout_EDX;
    if (*(char *)(DAT_008c5bdc + 0x9c) == '\0') {
      if (local_8[0x93] != 0) {
        FUN_008560fc(local_8);
        uVar6 = extraout_ECX_02;
        uVar7 = extraout_EDX_00;
      }
    }
    else {
      local_8[0x93] = 2;
    }
    local_c = local_8[0x93];
  } while (local_c == 0);
  LVar10 = 0;
  WVar9 = 0;
  UVar8 = 0xb001;
  pHVar4 = (HWND)FUN_00840888(local_8);
  SendMessageA(pHVar4,UVar8,WVar9,LVar10);
  pHVar4 = (HWND)FUN_00840888(local_8);
  pHVar5 = GetActiveWindow();
  puVar1 = puStack_54;
  if (pHVar4 != pHVar5) {
    local_20 = (HWND)0x0;
  }
  *in_FS_OFFSET = uStack_5c;
  puStack_54 = &LAB_0085643b;
  puStack_58 = (undefined1 *)0x856433;
  FUN_00856194(local_8,uStack_5c,puVar1);
  return;
}

