// 0082f55c FUN_0082f55c size=235

void FUN_0082f55c(undefined4 param_1,undefined *param_2)

{
  BOOL BVar1;
  int iVar2;
  HGLOBAL hMem;
  undefined4 *puVar3;
  uint uVar4;
  undefined4 *puVar5;
  int *piVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_48;
  undefined4 uStack_3c;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)0x82f570;
  local_8 = param_2;
  FUN_00804de4((int)param_2);
  puStack_20 = &LAB_0082f68a;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_2c = (undefined1 *)0x82f585;
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  BVar1 = OpenClipboard((HWND)0x0);
  if (BVar1 == 0) {
    piVar6 = FUN_0080c468((int *)PTR_DAT_00807bec,'\x01',(undefined4 *)PTR_PTR_008c3bb0);
    FUN_00804350((int)piVar6);
    *in_FS_OFFSET = uStack_24;
    puStack_1c = &LAB_0082f691;
    puStack_20 = (undefined1 *)0x82f689;
    FUN_00804934(&local_8);
    return;
  }
  puStack_2c = &LAB_0082f656;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  iVar2 = FUN_00804bf4((int)local_8);
  uStack_3c = 0x82f5af;
  hMem = GlobalAlloc(0x2002,iVar2 + 1);
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  puVar3 = GlobalLock(hMem);
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  iVar2 = FUN_00804bf4((int)local_8);
  uVar4 = iVar2 + 1;
  puVar5 = (undefined4 *)FUN_00804df4(local_8);
  FUN_00802944(puVar5,puVar3,uVar4);
  EmptyClipboard();
  SetClipboardData(1,hMem);
  *in_FS_OFFSET = uStack_48;
  uStack_48 = 0x82f619;
  GlobalUnlock(hMem);
  return;
}

