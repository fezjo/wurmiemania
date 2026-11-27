// 00868744 FUN_00868744 size=196

void FUN_00868744(int *param_1,uint param_2)

{
  int iVar1;
  int *piVar2;
  int *in_FS_OFFSET;
  int iStack_128;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  int local_114 [2];
  byte local_10c [256];
  int local_c;
  undefined4 local_8;
  
  puStack_120 = local_10c + 0x108;
  local_8 = (undefined4 *)0x0;
  local_c = 0;
  local_114[1] = 0;
  local_114[0] = 0;
  puStack_124 = &LAB_00868808;
  iStack_128 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_128;
  FUN_00803ad4(*param_1,local_10c);
  FUN_00804b98(&local_c,local_10c);
  FUN_00806798((undefined4 *)0x868278,local_114 + 1);
  FUN_00808c08(param_2,local_114);
  iVar1 = local_114[0];
  FUN_00804cb4(&local_8,3);
  piVar2 = FUN_0080c3ac((int *)PTR_DAT_00868214,'\x01',local_8);
  FUN_00804350((int)piVar2);
  *in_FS_OFFSET = iVar1;
  FUN_00804958(local_114,2);
  FUN_00804958(&local_c,2);
  return;
}

