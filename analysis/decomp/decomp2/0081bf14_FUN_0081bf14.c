// 0081bf14 FUN_0081bf14 size=297

void FUN_0081bf14(int *param_1,char param_2,undefined *param_3,undefined4 param_4,ushort param_5)

{
  int iVar1;
  DWORD DVar2;
  HANDLE pvVar3;
  undefined *extraout_ECX;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffa8;
  undefined1 *puStack_50;
  undefined1 *puStack_4c;
  undefined1 *puStack_48;
  undefined4 in_stack_ffffffbc;
  undefined4 in_stack_ffffffc0;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  undefined1 local_14;
  int local_10;
  undefined1 local_c;
  undefined1 local_5;
  
  local_24 = 0;
  local_28 = 0;
  local_1c = 0;
  local_20 = 0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStack_48 = (undefined1 *)0x81bf37;
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffbc,in_stack_ffffffc0);
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puStack_4c = &LAB_0081c03d;
  puStack_50 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_50;
  if (param_5 == 0xffff) {
    puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
    iVar1 = FUN_00809008(param_3);
    FUN_0081be0c(param_1,'\0',iVar1);
    if (param_1[1] < 0) {
      FUN_00809238(param_3,&local_1c);
      local_18 = local_1c;
      local_14 = 0xb;
      DVar2 = GetLastError();
      FUN_0080bb80(DVar2,&local_20);
      local_10 = local_20;
      local_c = 0xb;
      in_stack_ffffffa8 = 1;
      iVar1 = FUN_0080c4a4((int)PTR_DAT_008164fc,'\x01',(undefined4 *)PTR_PTR_008c40f8,1,&local_18);
      FUN_00804350(iVar1);
    }
  }
  else {
    puStack_48 = (undefined1 *)((int)register0x00000010 + -4);
    pvVar3 = FUN_00808f8c(param_3,(uint)param_5);
    FUN_0081be0c(param_1,'\0',(int)pvVar3);
    if (param_1[1] < 0) {
      FUN_00809238(param_3,&local_24);
      local_18 = local_24;
      local_14 = 0xb;
      DVar2 = GetLastError();
      FUN_0080bb80(DVar2,&local_28);
      local_10 = local_28;
      local_c = 0xb;
      in_stack_ffffffa8 = 1;
      iVar1 = FUN_0080c4a4((int)PTR_DAT_00816558,'\x01',(undefined4 *)PTR_PTR_008c3b0c,1,&local_18);
      FUN_00804350(iVar1);
    }
  }
  *in_FS_OFFSET = in_stack_ffffffa8;
  puStack_50 = &LAB_0081c044;
  FUN_00804958(&local_28,4);
  return;
}

