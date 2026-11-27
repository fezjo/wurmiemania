// 0080d93c FUN_0080d93c size=144

void FUN_0080d93c(void)

{
  DWORD DVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int local_18;
  DWORD local_14;
  undefined1 local_10;
  int local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_20 = auStack_7 + 3;
  local_18 = 0;
  puStack_24 = &LAB_0080d9cc;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  DVar1 = GetLastError();
  if (DVar1 == 0) {
    piVar2 = FUN_0080c468((int *)PTR_DAT_00808580,'\x01',(undefined4 *)PTR_PTR_008c406c);
  }
  else {
    local_10 = 0;
    local_14 = DVar1;
    FUN_0080bb80(DVar1,&local_18);
    local_c = local_18;
    local_8 = 0xb;
    piVar2 = (int *)FUN_0080c4a4((int)PTR_DAT_00808580,'\x01',(undefined4 *)PTR_PTR_008c3ef4,1,
                                 &local_14);
  }
  piVar2[3] = DVar1;
  FUN_00804350((int)piVar2);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0080d9d3;
  puStack_24 = (undefined1 *)0x80d9cb;
  FUN_00804934(&local_18);
  return;
}

