// 00870dc4 FUN_00870dc4 size=101

void FUN_00870dc4(void)

{
  DWORD DVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  local_c = (undefined4 *)0x0;
  puStack_14 = &LAB_00870e29;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  DVar1 = GetLastError();
  FUN_0080bb80(DVar1,(int *)&local_c);
  FUN_00804c40(&local_8,(undefined4 *)"OS Error : ",local_c);
  piVar2 = FUN_0080c3ac((int *)PTR_DAT_00808580,'\x01',local_8);
  FUN_00804350((int)piVar2);
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00870e30;
  puStack_14 = (undefined1 *)0x870e28;
  FUN_00804958((int *)&local_c,2);
  return;
}

