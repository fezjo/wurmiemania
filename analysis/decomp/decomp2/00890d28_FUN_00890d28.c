// 00890d28 FUN_00890d28 size=131

void FUN_00890d28(int *param_1,undefined *param_2,undefined4 *param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 *local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (undefined4 *)0x0;
  puStack_24 = &LAB_00890dab;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_c = param_3;
  local_8 = param_2;
  puVar1 = FUN_00805708(0x10,PTR_DAT_00890324);
  FUN_00808a2c(local_8,(int *)&local_10);
  FUN_00804988(puVar1 + 1,local_10);
  *puVar1 = param_4;
  FUN_00804988(puVar1 + 2,local_c);
  puVar1[3] = param_5;
  FUN_00819188(param_1,(int)puVar1);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00890db2;
  puStack_24 = (undefined1 *)0x890daa;
  FUN_00804934((int *)&local_10);
  return;
}

