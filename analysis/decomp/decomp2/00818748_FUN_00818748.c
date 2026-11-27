// 00818748 FUN_00818748 size=96

void FUN_00818748(undefined4 param_1)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined4 *puVar3;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  byte *local_10;
  undefined4 local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_18 = auStack_7 + 3;
  local_10 = (byte *)0x0;
  puStack_1c = &LAB_008187a8;
  puStack_20 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_20;
  local_8 = 0xb;
  puVar3 = &local_c;
  uVar2 = 0;
  local_c = param_1;
  FUN_00806798((undefined4 *)PTR_PTR_008c4004,(int *)&local_10);
  iVar1 = FUN_0080c3e8((int)PTR_DAT_008166b8,'\x01',local_10,uVar2,puVar3);
  FUN_00804350(iVar1);
  *in_FS_OFFSET = uVar2;
  puStack_20 = &LAB_008187af;
  FUN_00804934((int *)&local_10);
  return;
}

