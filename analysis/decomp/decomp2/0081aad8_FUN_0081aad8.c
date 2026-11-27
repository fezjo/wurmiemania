// 0081aad8 FUN_0081aad8 size=120

void FUN_0081aad8(int *param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 0;
  puStack_24 = &LAB_0081ab50;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = param_2;
  iVar1 = (**(code **)(*param_1 + 0x14))();
  if (-1 < iVar1 + -1) {
    local_c = 0;
    do {
      (**(code **)(*param_1 + 0xc))(param_1,local_c,&local_10);
      iVar2 = (**(code **)(*param_1 + 0x34))(param_1,local_10,local_8);
      if (iVar2 == 0) goto LAB_0081ab3a;
      local_c = local_c + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  local_c = -1;
LAB_0081ab3a:
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0081ab57;
  puStack_24 = (undefined1 *)0x81ab4f;
  FUN_00804934(&local_10);
  return;
}

