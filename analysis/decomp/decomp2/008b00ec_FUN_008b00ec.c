// 008b00ec FUN_008b00ec size=109

void FUN_008b00ec(uint *param_1,uint *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uVar1;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  uint *local_c;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)0x8b0100;
  local_c = param_2;
  local_8 = param_1;
  FUN_00804de4((int)param_1);
  puStack_10 = (undefined1 *)0x8b0108;
  FUN_00804de4((int)local_c);
  puStack_14 = &LAB_008b0159;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_008bf6e8();
  uVar1 = 1;
  FUN_00879894(*(int *)(DAT_008c87b4 + 0x330),local_8,local_c,'\x01');
  FUN_00809120((undefined *)local_c);
  *in_FS_OFFSET = uVar1;
  puStack_14 = &LAB_008b0160;
  uStack_18 = 0x8b0158;
  FUN_00804958((int *)&local_c,2);
  return;
}

