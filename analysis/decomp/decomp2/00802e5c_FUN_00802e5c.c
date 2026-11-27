// 00802e5c FUN_00802e5c size=101

undefined4 FUN_00802e5c(undefined4 *param_1,undefined *param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  int iVar3;
  
  FUN_0080315c(param_1,0x14c,0);
  param_1[5] = param_1 + 0x53;
  *(undefined2 *)(param_1 + 1) = 0xd7b0;
  *(ushort *)((int)param_1 + 6) = (ushort)DAT_008c2038;
  param_1[2] = 0x80;
  param_1[6] = FUN_00802cb0;
  uVar1 = FUN_00804bf4((int)param_2);
  puVar2 = (undefined4 *)FUN_00804df4(param_2);
  FUN_00802944(puVar2,param_1 + 0x12,uVar1);
  iVar3 = FUN_00804bf4((int)param_2);
  *(undefined1 *)((int)param_1 + iVar3 + 0x48) = 0;
  return 0;
}

