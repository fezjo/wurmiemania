// 00817fc4 FUN_00817fc4 size=155

void FUN_00817fc4(int param_1,int param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_fffffed4;
  undefined1 *puStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  int local_110;
  undefined1 local_10c;
  byte local_108 [256];
  undefined4 local_8;
  
  puStack_11c = local_108 + 0x104;
  local_8 = 0;
  puStack_120 = &LAB_0081805f;
  puStack_124 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_124;
  FUN_00803ad4(param_2,local_108);
  FUN_00804b98(&local_8,local_108);
  iVar1 = FUN_00817f20(param_1,local_8);
  if (iVar1 != 0) {
    local_110 = local_8;
    local_10c = 0xb;
    in_stack_fffffed4 = 0;
    iVar1 = FUN_0080c4a4((int)PTR_DAT_008165b0,'\x01',(undefined4 *)PTR_PTR_008c3ee0,0,&local_110);
    FUN_00804350(iVar1);
  }
  FUN_00819188(*(int **)(param_1 + 4),param_2);
  *in_FS_OFFSET = in_stack_fffffed4;
  puStack_124 = &LAB_00818066;
  FUN_00804934(&local_8);
  return;
}

