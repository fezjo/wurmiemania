// 0084e5c0 FUN_0084e5c0 size=89

void FUN_0084e5c0(undefined4 *param_1,undefined4 *param_2)

{
  undefined *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined *)0x0;
  local_c = (undefined *)0x0;
  puStack_1c = &LAB_0084e619;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0084e4c8(param_2,&local_8);
  puVar1 = local_8;
  FUN_0084e4c8(param_1,(int *)&local_c);
  FUN_00808ad0(local_c,puVar1);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0084e620;
  puStack_1c = (undefined1 *)0x84e618;
  FUN_00804958((int *)&local_c,2);
  return;
}

