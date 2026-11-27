// 008522d0 FUN_008522d0 size=93

void FUN_008522d0(int *param_1,undefined4 param_2,undefined1 *param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(short *)((int)param_1 + 0x2d2) != 0) {
    puStack_1c = &LAB_00852311;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    (*(code *)param_1[0xb4])(param_1[0xb5],param_1);
    *in_FS_OFFSET = uStack_20;
    param_3 = puStack_18;
    param_2 = uStack_20;
  }
  if ((*(byte *)(param_1 + 0xbd) & 2) != 0) {
    puStack_18 = (undefined1 *)0x852346;
    FUN_00852c88(param_1,CONCAT31((int3)((uint)param_2 >> 8),1),param_3);
  }
  return;
}

