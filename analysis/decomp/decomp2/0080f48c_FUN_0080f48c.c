// 0080f48c FUN_0080f48c size=143

void FUN_0080f48c(uint param_1,uint param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  int *piVar3;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  byte *local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined1 local_10;
  int local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_2c = auStack_7 + 3;
  local_18 = 0;
  local_1c = 0;
  local_20 = (byte *)0x0;
  puStack_30 = &LAB_0080f51b;
  puStack_34 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_34;
  FUN_00814ac4(param_1,&local_18);
  local_14 = local_18;
  local_10 = 0xb;
  FUN_00814ac4(param_2,&local_1c);
  local_c = local_1c;
  local_8 = 0xb;
  piVar3 = &local_14;
  uVar2 = 1;
  FUN_00806798((undefined4 *)PTR_PTR_008c3eac,(int *)&local_20);
  iVar1 = FUN_0080c3e8((int)PTR_DAT_0080ee98,'\x01',local_20,uVar2,piVar3);
  FUN_00804350(iVar1);
  *in_FS_OFFSET = uVar2;
  puStack_34 = &LAB_0080f522;
  FUN_00804958((int *)&local_20,3);
  return;
}

