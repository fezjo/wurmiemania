// 008949d8 FUN_008949d8 size=114

void FUN_008949d8(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined1 param_7,uint *param_8,
                 undefined4 param_9)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined4 uStack_14;
  
  uStack_14 = (undefined1 *)0x8949ec;
  FUN_00804de4((int)param_8);
  puStack_18 = &LAB_00894a4a;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  uStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  uVar1 = FUN_0089468c((int)PTR_DAT_00894520,'\x01',0,param_4,param_5,param_6,param_7,param_8,
                       param_9,param_3,param_2);
  if (*(int *)(param_1 + 4) == 0) {
    *(undefined4 *)(param_1 + 4) = uVar1;
  }
  else {
    *(undefined4 *)(*(int *)(param_1 + 8) + 4) = uVar1;
  }
  *(undefined4 *)(param_1 + 8) = uVar1;
  *in_FS_OFFSET = param_4;
  FUN_00804934((int *)&param_8);
  return;
}

