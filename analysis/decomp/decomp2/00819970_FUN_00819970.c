// 00819970 FUN_00819970 size=182

void FUN_00819970(int *param_1,int *param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  undefined1 *puStack_124;
  int local_118;
  undefined1 local_114;
  byte *local_110;
  undefined1 local_10c;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_124 = local_108 + 0x104;
  local_8 = 0;
  puStack_128 = &LAB_00819a26;
  puStack_12c = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_12c;
  if (param_2 == (int *)0x0) {
    FUN_008049cc(&local_8,0x819a3c);
  }
  else {
    puStack_124 = local_108 + 0x104;
    FUN_00803ad4(*param_2,local_108);
    FUN_00804b98(&local_8,local_108);
  }
  local_118 = local_8;
  local_114 = 0xb;
  FUN_00803ad4(*param_1,local_108);
  local_110 = local_108;
  local_10c = 4;
  uVar2 = 1;
  iVar1 = FUN_0080c4a4((int)PTR_DAT_00808244,'\x01',(undefined4 *)PTR_PTR_008c3d78,1,&local_118);
  FUN_00804350(iVar1);
  *in_FS_OFFSET = uVar2;
  puStack_12c = &LAB_00819a2d;
  FUN_00804934(&local_8);
  return;
}

