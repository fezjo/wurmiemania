// 00859294 FUN_00859294 size=130

void FUN_00859294(int param_1,uint *param_2)

{
  LPCSTR lpString;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar1;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (uint *)0x0;
  puStack_18 = &LAB_00859316;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  uVar1 = *(char *)(param_1 + 0xa4) == '\0';
  if ((bool)uVar1) {
    FUN_00804988((int *)(param_1 + 0x8c),param_2);
  }
  else {
    puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00859248(param_1,&local_8);
    FUN_00804d40(local_8,param_2);
    if ((!(bool)uVar1) || (*(int *)(param_1 + 0x8c) != 0)) {
      lpString = FUN_00804df4((undefined *)param_2);
      SetWindowTextA(*(HWND *)(param_1 + 0x30),lpString);
      FUN_00804934((int *)(param_1 + 0x8c));
    }
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0085931d;
  puStack_18 = (undefined1 *)0x859315;
  FUN_00804934(&local_8);
  return;
}

