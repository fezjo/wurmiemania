// 00841ddc FUN_00841ddc size=473

void FUN_00841ddc(int *param_1,int *param_2,uint *param_3)

{
  int iVar1;
  HWND pHVar2;
  DWORD DVar3;
  undefined4 *in_FS_OFFSET;
  HWND hWndInsertAfter;
  int X;
  int Y;
  int cx;
  UINT uFlags;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  tagPOINT local_24;
  int local_1c;
  int local_18;
  int iStack_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = *param_2;
  local_18 = param_2[1];
  iStack_14 = param_2[2];
  local_10 = param_2[3];
  *(undefined1 *)(param_1 + 0x84) = 1;
  puStack_38 = &LAB_00841fb5;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_8 = param_1;
  FUN_0083a0dc((int)param_1,param_3);
  local_10 = local_10 + 4;
  FUN_0083b2f8((int)local_8,&local_1c);
  iVar1 = FUN_00857220();
  if (iVar1 < local_8[0x13] + local_18) {
    local_18 = FUN_00857220();
    local_18 = local_18 - local_8[0x13];
  }
  iVar1 = FUN_0085722c();
  if (iVar1 < local_8[0x12] + local_1c) {
    local_1c = FUN_0085722c();
    local_1c = local_1c - local_8[0x12];
  }
  iVar1 = FUN_00857214();
  if (local_1c < iVar1) {
    local_1c = FUN_00857214();
  }
  iVar1 = FUN_00857208();
  if (local_10 < iVar1) {
    local_10 = FUN_00857208();
  }
  uFlags = 0x10;
  iVar1 = local_8[0x13];
  cx = local_8[0x12];
  hWndInsertAfter = (HWND)0xffffffff;
  X = local_1c;
  Y = local_18;
  pHVar2 = (HWND)FUN_00840888(local_8);
  SetWindowPos(pHVar2,hWndInsertAfter,X,Y,cx,iVar1,uFlags);
  DVar3 = GetTickCount();
  if ((((0xfa < DVar3 - local_8[0x85]) && (iVar1 = FUN_00804bf4((int)param_3), iVar1 < 100)) &&
      (DAT_008c2b08 != (code *)0x0)) && (SystemParametersInfoA(0x1016,0,&local_c,0), local_c != 0))
  {
    SystemParametersInfoA(0x1018,0,&local_c,0);
    if (local_c == 0) {
      FUN_00845030(DAT_008c5b3c,&local_24);
    }
    FUN_00840888(local_8);
    (*DAT_008c2b08)();
  }
  FUN_0083dfbc(local_8,*(HWND *)(*(int *)PTR_DAT_008c3eb8 + 0x30));
  iVar1 = 4;
  pHVar2 = (HWND)FUN_00840888(local_8);
  ShowWindow(pHVar2,iVar1);
  (**(code **)(*local_8 + 0x7c))();
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00841fbc;
  puStack_38 = (undefined1 *)0x841fa1;
  DVar3 = GetTickCount();
  local_8[0x85] = DVar3;
  *(undefined1 *)(local_8 + 0x84) = 0;
  return;
}

