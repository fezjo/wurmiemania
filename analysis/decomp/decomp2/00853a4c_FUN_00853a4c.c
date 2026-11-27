// 00853a4c FUN_00853a4c size=454

void FUN_00853a4c(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  bool bVar2;
  int iVar3;
  int *piVar4;
  HMENU pHVar5;
  HWND pHVar6;
  HMENU pHVar7;
  undefined4 uVar8;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  int iVar9;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  byte *local_14;
  int local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  uVar8 = 0;
  local_14 = (byte *)0x0;
  puStack_28 = &LAB_00853c12;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  if ((param_2 != (int *)0x0) &&
     (iVar3 = FUN_0085727c(DAT_008c5be0), uVar8 = extraout_ECX, puVar1 = puStack_24, -1 < iVar3 + -1
     )) {
    iVar9 = 0;
    local_8 = iVar3;
    do {
      iVar3 = FUN_00857268(DAT_008c5be0,iVar9);
      uVar8 = extraout_ECX_00;
      if ((param_2 == *(int **)(iVar3 + 0x248)) &&
         (piVar4 = (int *)FUN_00857268(DAT_008c5be0,iVar9), uVar8 = extraout_ECX_01,
         param_1 != piVar4)) {
        local_10 = param_2[2];
        local_c = 0xb;
        piVar4 = &local_10;
        uVar8 = 0;
        FUN_00806798((undefined4 *)PTR_PTR_008c3c64,(int *)&local_14);
        iVar3 = FUN_0080c3e8((int)PTR_DAT_00816994,'\x01',local_14,uVar8,piVar4);
        FUN_00804350(iVar3);
        uVar8 = extraout_ECX_02;
      }
      iVar9 = iVar9 + 1;
      local_8 = local_8 + -1;
      puVar1 = puStack_24;
    } while (local_8 != 0);
  }
  puStack_24 = puVar1;
  if ((int *)param_1[0x92] != (int *)0x0) {
    FUN_0084d584((int *)param_1[0x92],0);
    uVar8 = extraout_ECX_03;
  }
  if (((*(byte *)(param_1 + 7) & 8) != 0) ||
     ((param_2 != (int *)0x0 && ((*(byte *)(param_2 + 7) & 8) != 0)))) {
    param_2 = (int *)0x0;
  }
  param_1[0x92] = (int)param_2;
  if ((param_2 == (int *)0x0) ||
     ((FUN_00821b5c((int)param_2,(int)param_1,uVar8), (*(byte *)(param_1 + 7) & 0x10) == 0 &&
      (*(char *)((int)param_1 + 0x229) == '\x03')))) {
    bVar2 = FUN_00840b60((int)param_1);
    if (bVar2) {
      pHVar5 = (HMENU)0x0;
      pHVar6 = (HWND)FUN_00840888(param_1);
      SetMenu(pHVar6,pHVar5);
    }
  }
  else if (((*(char *)(param_1[0x92] + 0x5c) == '\0') && (*(char *)((int)param_1 + 0x22f) != '\x01')
           ) || ((*(byte *)(param_1 + 7) & 0x10) != 0)) {
    bVar2 = FUN_00840b60((int)param_1);
    if (bVar2) {
      pHVar5 = (HMENU)(**(code **)(*(int *)param_1[0x92] + 0x34))();
      pHVar6 = (HWND)FUN_00840888(param_1);
      pHVar7 = GetMenu(pHVar6);
      if (pHVar5 != pHVar7) {
        pHVar5 = (HMENU)(**(code **)(*(int *)param_1[0x92] + 0x34))();
        pHVar6 = (HWND)FUN_00840888(param_1);
        SetMenu(pHVar6,pHVar5);
      }
      iVar3 = FUN_00840888(param_1);
      FUN_0084d584(param_2,iVar3);
    }
  }
  else if ((*(char *)((int)param_1 + 0x22f) != '\x01') &&
          (bVar2 = FUN_00840b60((int)param_1), bVar2)) {
    pHVar5 = (HMENU)0x0;
    pHVar6 = (HWND)FUN_00840888(param_1);
    SetMenu(pHVar6,pHVar5);
  }
  if (*(char *)((int)param_1 + 0x22e) != '\0') {
    FUN_00854b10((int)param_1,'\x01');
  }
  FUN_00853984(param_1);
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_00853c19;
  puStack_28 = (undefined1 *)0x853c11;
  FUN_00804934((int *)&local_14);
  return;
}

