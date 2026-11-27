// 00849b28 FUN_00849b28 size=603

void FUN_00849b28(int param_1,HMENU param_2,byte param_3)

{
  char cVar1;
  ushort uVar2;
  int iVar3;
  undefined4 uVar4;
  DWORD DVar5;
  LPCSTR pCVar6;
  UINT_PTR uIDNewItem;
  uint uVar7;
  int *in_FS_OFFSET;
  byte bVar8;
  int iStack_68;
  int iStack_5c;
  undefined1 *puStack_58;
  int iStack_54;
  int local_44;
  MENUITEMINFOA local_3d;
  byte local_d;
  undefined *local_c;
  byte local_5;
  
  iStack_54 = (int)register0x00000010 + -4;
  local_44 = 0;
  local_c = (undefined *)0x0;
  puStack_58 = &LAB_00849d83;
  iStack_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_5c;
  iVar3 = (int)register0x00000010 + -4;
  local_5 = param_3;
  if (*(char *)(param_1 + 0x3e) == '\0') goto LAB_00849d65;
  FUN_008049cc((int *)&local_c,*(int *)(param_1 + 0x30));
  iVar3 = FUN_0084baa4(param_1);
  if (iVar3 < 1) {
    if (*(short *)(param_1 + 0x60) != 0) {
      iVar3 = *(int *)(param_1 + 100);
      if ((iVar3 != 0) && (*(int *)(iVar3 + 100) == 0)) {
        uVar4 = FUN_00803d10(*(int **)(iVar3 + 4),(int)PTR_PTR_00848a1c);
        if ((char)uVar4 != '\0') goto LAB_00849bc4;
      }
      FUN_0084918c(*(ushort *)(param_1 + 0x60),&local_44);
      iStack_68 = local_44;
      FUN_00804cb4((int *)&local_c,3);
    }
  }
  else {
    local_3d.hSubMenu = (HMENU)FUN_0084a038(param_1);
  }
LAB_00849bc4:
  DVar5 = GetVersion();
  uVar2 = (ushort)DVar5 & 0xff;
  bVar8 = uVar2 == 4;
  if (uVar2 < 4) {
    FUN_00804d40(*(uint **)(param_1 + 0x30),(uint *)&DAT_00849da8);
    uVar7 = *(uint *)(&DAT_008c2cdc + (bVar8 & 0x7f) * 4) |
            *(uint *)(&DAT_008c2cd0 + (uint)*(byte *)(param_1 + 0x48) * 4) |
            *(uint *)(&DAT_008c2cc0 + (uint)*(byte *)(param_1 + 0x38) * 4) |
            *(uint *)(&DAT_008c2cc8 + (uint)*(byte *)(param_1 + 0x39) * 4);
    iVar3 = FUN_0084baa4(param_1);
    if (iVar3 < 1) {
      pCVar6 = FUN_00804df4(local_c);
      InsertMenuA(param_2,0xffffffff,uVar7 | 0x400,(uint)*(ushort *)(param_1 + 0x50),pCVar6);
      iVar3 = iStack_54;
    }
    else {
      pCVar6 = FUN_00804df4(*(undefined **)(param_1 + 0x30));
      uIDNewItem = FUN_0084a038(param_1);
      InsertMenuA(param_2,0xffffffff,uVar7 | 0x410,uIDNewItem,pCVar6);
      iVar3 = iStack_54;
    }
    goto LAB_00849d65;
  }
  local_3d.cbSize = 0x2c;
  local_3d.fMask = 0x3f;
  iVar3 = thunk_FUN_0084c064(param_1);
  if (iVar3 == 0) {
LAB_00849c04:
    if (*(int *)(param_1 + 0x4c) != 0) {
      cVar1 = (**(code **)(**(int **)(param_1 + 0x4c) + 0x1c))();
      bVar8 = 1;
      if (cVar1 == '\0') goto LAB_00849c1a;
    }
    local_d = 0;
    bVar8 = 1;
  }
  else {
    bVar8 = 0;
    if (*(char *)(iVar3 + 0x40) == '\0') {
      iVar3 = FUN_0084b67c(param_1);
      bVar8 = 0;
      if (iVar3 == 0) goto LAB_00849c04;
    }
LAB_00849c1a:
    local_d = 1;
  }
  FUN_00804d40(*(uint **)(param_1 + 0x30),(uint *)&DAT_00849da8);
  local_3d.fType =
       *(uint *)(&DAT_008c2d10 + (bVar8 & 0x7f) * 4) |
       *(uint *)(&DAT_008c2d08 + (uint)*(byte *)(param_1 + 0x3d) * 4) |
       *(uint *)(&DAT_008c2ce4 + (uint)*(byte *)(param_1 + 0x48) * 4) |
       *(uint *)(&DAT_008c2d18 + (uint)local_5 * 4) | *(uint *)(&DAT_008c2d20 + (uint)local_d * 4);
  local_3d.fState =
       *(uint *)(&DAT_008c2cf0 + (uint)*(byte *)(param_1 + 0x38) * 4) |
       *(uint *)(&DAT_008c2d00 + (uint)*(byte *)(param_1 + 0x39) * 4) |
       *(uint *)(&DAT_008c2cf8 + (uint)*(byte *)(param_1 + 0x3a) * 4);
  local_3d.wID = (UINT)*(ushort *)(param_1 + 0x50);
  local_3d.hSubMenu = (HMENU)0x0;
  local_3d.hbmpChecked = (HBITMAP)0x0;
  local_3d.hbmpUnchecked = (HBITMAP)0x0;
  local_3d.dwTypeData = FUN_00804df4(local_c);
  iVar3 = FUN_0084baa4(param_1);
  if (0 < iVar3) {
    local_3d.hSubMenu = (HMENU)FUN_0084a038(param_1);
  }
  InsertMenuItemA(param_2,0xffffffff,-1,&local_3d);
  iVar3 = iStack_54;
LAB_00849d65:
  iStack_54 = iVar3;
  *in_FS_OFFSET = iStack_68;
  FUN_00804934(&local_44);
  FUN_00804934((int *)&local_c);
  return;
}

