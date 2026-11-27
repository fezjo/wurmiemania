// 00850978 FUN_00850978 size=94

void FUN_00850978(undefined4 param_1,int param_2)

{
  char *pcVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  char *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (char *)0x0;
  local_c = (char *)0x0;
  puStack_1c = &LAB_008509d6;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0084e55c(param_2,&local_8);
  pcVar1 = local_8;
  FUN_00804b1c((int *)&local_c,param_1);
  FUN_00808980(local_c,pcVar1);
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_008509dd;
  puStack_1c = (undefined1 *)0x8509d5;
  FUN_00804958((int *)&local_c,2);
  return;
}

