// 008583bc FUN_008583bc size=417

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008583bc(int param_1)

{
  ATOM AVar1;
  undefined1 *puVar2;
  BOOL BVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  LPCSTR pCVar7;
  LPARAM lParam;
  LONG dwNewLong;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  LPVOID pvVar8;
  HINSTANCE pHVar9;
  HMENU pHVar10;
  HWND pHVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  undefined4 uStack_40;
  undefined1 *puStack_3c;
  undefined1 *puStack_38;
  undefined4 *local_30;
  tagWNDCLASSA local_2c;
  
  puStack_38 = (undefined1 *)((int)register0x00000010 + -4);
  local_30 = (undefined4 *)0x0;
  puStack_3c = &LAB_0085855d;
  uStack_40 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_40;
  if ((*(char *)(param_1 + 0xa4) == '\0') && (*PTR_DAT_008c3f4c == '\0')) {
    puVar2 = FUN_00822b1c();
    *(undefined1 **)(param_1 + 0x40) = puVar2;
    PTR_DefWindowProcA_008c2e40 = DefWindowProcA;
    BVar3 = GetClassInfoA(DAT_008c5664,PTR_s_TApplication_008c2e60,&local_2c);
    if (BVar3 == 0) {
      _DAT_008c2e4c = DAT_008c5664;
      AVar1 = RegisterClassA((WNDCLASSA *)&DAT_008c2e3c);
      if (AVar1 == 0) {
        FUN_00806798((undefined4 *)PTR_PTR_008c3bf0,(int *)&local_30);
        piVar4 = FUN_0080c3ac((int *)PTR_DAT_00816938,'\x01',local_30);
        FUN_00804350((int)piVar4);
      }
    }
    iVar14 = 0;
    (**(code **)PTR_DAT_008c3cd8)();
    uVar5 = (**(code **)PTR_DAT_008c3cd8)();
    iVar6 = (int)uVar5 >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((uVar5 & 1) != 0);
    }
    iVar13 = 0;
    iVar12 = 0;
    pHVar11 = (HWND)0x0;
    pHVar10 = (HMENU)0x0;
    pvVar8 = (LPVOID)0x0;
    pHVar9 = DAT_008c5664;
    pCVar7 = FUN_00804df4(*(undefined **)(param_1 + 0x8c));
    pHVar11 = FUN_008076fc(PTR_s_TApplication_008c2e60,pCVar7,0x84ca0000,pvVar8,pHVar9,pHVar10,
                           pHVar11,iVar12,iVar13,iVar6,iVar14);
    *(HWND *)(param_1 + 0x30) = pHVar11;
    FUN_00804934((int *)(param_1 + 0x8c));
    *(undefined1 *)(param_1 + 0xa4) = 1;
    SetWindowLongA(*(HWND *)(param_1 + 0x30),-4,*(LONG *)(param_1 + 0x40));
    if (*PTR_DAT_008c3d70 != '\0') {
      lParam = FUN_00859040(param_1,extraout_EDX,extraout_ECX);
      SendMessageA(*(HWND *)(param_1 + 0x30),0x80,1,lParam);
      dwNewLong = FUN_00859040(param_1,extraout_EDX_00,extraout_ECX_00);
      SetClassLongA(*(HWND *)(param_1 + 0x30),-0xe,dwNewLong);
    }
    pHVar10 = GetSystemMenu(*(HWND *)(param_1 + 0x30),0);
    DeleteMenu(pHVar10,0xf030,0);
    DeleteMenu(pHVar10,0xf000,0);
    if (*PTR_DAT_008c3d70 != '\0') {
      DeleteMenu(pHVar10,0xf010,0);
    }
  }
  *in_FS_OFFSET = uStack_40;
  puStack_38 = &LAB_00858564;
  puStack_3c = (undefined1 *)0x85855c;
  FUN_00804934((int *)&local_30);
  return;
}

