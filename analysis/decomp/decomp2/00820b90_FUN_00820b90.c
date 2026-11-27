// 00820b90 FUN_00820b90 size=239

void FUN_00820b90(int param_1,int *param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  puStack_1c = &LAB_00820c7f;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  iVar1 = *(int *)(*(int *)(param_4 + -4) + 0x1c);
  if (iVar1 == *(int *)(param_1 + 4)) {
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00804988(param_2,*(undefined4 **)(param_1 + 8));
  }
  else if (iVar1 == param_1) {
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00804988(param_2,(undefined4 *)"Owner");
  }
  else {
    iVar1 = *(int *)(param_1 + 4);
    if (((iVar1 == 0) || (*(int *)(iVar1 + 8) == 0)) || (*(int *)(param_1 + 8) == 0)) {
      if (*(int *)(param_1 + 8) == 0) {
        FUN_00804934(param_2);
      }
      else {
        puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
        FUN_00804c40(param_2,*(undefined4 **)(param_1 + 8),(undefined4 *)".Owner");
      }
    }
    else {
      puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
      uVar2 = FUN_00820b78(iVar1,*(int *)(*(int *)(param_4 + -4) + 0x1c));
      if ((char)uVar2 == '\0') {
        FUN_00804cb4(param_2,3);
      }
      else {
        FUN_00820b90(*(int *)(param_1 + 4),&local_8,extraout_ECX,param_4);
        FUN_00804cb4(param_2,3);
      }
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00820c86;
  puStack_1c = (undefined1 *)0x820c7e;
  FUN_00804934(&local_8);
  return;
}

