// 0083d08c FUN_0083d08c size=140

void FUN_0083d08c(int *param_1,undefined4 param_2)

{
  bool bVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined1 local_18 [16];
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)0x83d0a0;
  local_8 = param_1;
  bVar1 = FUN_00840b60((int)param_1);
  if ((bVar1) && ((*(byte *)(local_8 + 7) & 8) == 0)) {
    if ((short)local_8[0x58] == 0) {
      puStack_20 = (undefined1 *)0x83d0cc;
      FUN_0083d120((int)local_8);
      puStack_24 = &LAB_0083d113;
      uStack_28 = *in_FS_OFFSET;
      *in_FS_OFFSET = &uStack_28;
      puStack_20 = local_18 + 0x14;
      (**(code **)(*local_8 + 0x44))(local_8,local_18);
      (**(code **)(*local_8 + 0x90))(local_8,param_2,local_18);
      *in_FS_OFFSET = uStack_28;
      puStack_20 = (undefined1 *)0x83d11a;
      *(ushort *)(local_8 + 0x15) = *(ushort *)(local_8 + 0x15) & 0xffef;
      puStack_24 = (undefined1 *)0x83d112;
      FUN_0083d128((int)local_8);
      return;
    }
    *(ushort *)(local_8 + 0x15) = *(ushort *)(local_8 + 0x15) | 0x10;
  }
  return;
}

