// 00834c38 FUN_00834c38 size=118

void FUN_00834c38(int param_1,char param_2,char *param_3,int param_4)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  undefined1 local_1c [12];
  char local_10;
  undefined1 local_9;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)0x834c4f;
  local_8 = param_3;
  FUN_00804de4((int)param_3);
  puStack_2c = &LAB_00834cae;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_9 = 1;
  puStack_28 = local_1c + 0x18;
  FUN_00834c1c((int)local_1c);
  if ((local_10 != '\0') && (param_2 == *(char *)(param_1 + 0x10))) {
    if (param_2 == '\0') {
      local_9 = param_4 != *(int *)(param_1 + 0x18);
    }
    else if (param_2 == '\x01') {
      iVar1 = FUN_00808930(local_8,*(char **)(param_1 + 0x14));
      local_9 = iVar1 != 0;
    }
  }
  *in_FS_OFFSET = uStack_30;
  puStack_28 = &LAB_00834cb5;
  puStack_2c = (undefined1 *)0x834cad;
  FUN_00804934(&local_8);
  return;
}

