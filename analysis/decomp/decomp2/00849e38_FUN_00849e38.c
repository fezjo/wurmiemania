// 00849e38 FUN_00849e38 size=74

void FUN_00849e38(int *param_1,int param_2)

{
  short sVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined *)0x0;
  puStack_18 = &LAB_00849e82;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0081ea30(param_2,&local_8);
  sVar1 = FUN_008493ec(local_8);
  FUN_0084bad8(param_1,sVar1);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00849e89;
  puStack_18 = (undefined1 *)0x849e81;
  FUN_00804934(&local_8);
  return;
}

