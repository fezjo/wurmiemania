// 0083439c FUN_0083439c size=181

void FUN_0083439c(int param_1,int param_2,int *param_3)

{
  int *in_FS_OFFSET;
  undefined4 *puStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined1 *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  local_c = (undefined1 *)0x0;
  puStack_20 = &LAB_00834451;
  puStack_24 = (undefined4 *)*in_FS_OFFSET;
  *in_FS_OFFSET = (int)&puStack_24;
  FUN_00804934(param_3);
  if ((param_2 == 0) && (*(int *)(param_1 + 0x1c) != 0)) {
    (**(code **)(**(int **)(param_1 + 0x1c) + 0x10))(*(int **)(param_1 + 0x1c),&local_8);
  }
  else {
    FUN_008049cc(&local_8,param_2);
  }
  if ((local_8 == (undefined4 *)0x0) && (DAT_008c5b28 != (int *)0x0)) {
    (**(code **)(*DAT_008c5b28 + 0x20))(DAT_008c5b28,&local_8);
  }
  if (DAT_008c5b28 != (int *)0x0) {
    (**(code **)(*DAT_008c5b28 + 0x1c))(DAT_008c5b28,&local_c);
    puStack_1c = local_c;
    puStack_20 = &DAT_00834468;
    puStack_24 = local_8;
    FUN_00804cb4(&local_8,3);
  }
  FUN_00804988(param_3,local_8);
  *in_FS_OFFSET = (int)puStack_24;
  puStack_1c = &LAB_00834458;
  puStack_20 = (undefined1 *)0x834450;
  FUN_00804958((int *)&local_c,2);
  return;
}

