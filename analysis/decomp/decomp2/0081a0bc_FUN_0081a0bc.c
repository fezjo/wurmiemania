// 0081a0bc FUN_0081a0bc size=174

void FUN_0081a0bc(int *param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int *in_FS_OFFSET;
  int iStack_130;
  int iStack_124;
  undefined1 *puStack_120;
  undefined1 *puStack_11c;
  byte local_10c [256];
  int local_c;
  undefined4 local_8;
  
  puStack_11c = local_10c + 0x108;
  local_8 = 0;
  local_c = 0;
  puStack_120 = &LAB_0081a16a;
  iStack_124 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_124;
  FUN_00803ad4(*param_1,local_10c);
  FUN_00804b98(param_2,local_10c);
  iVar1 = FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
  if (iVar1 != 0) {
    piVar2 = (int *)FUN_00803d80(param_1,extraout_EDX_00,extraout_ECX_00);
    FUN_00803d80(piVar2,&local_8,extraout_ECX_01);
    if (local_8 != 0) {
      FUN_0081a184(param_1,&local_c);
      if (local_c != 0) {
        iStack_130 = local_c;
        FUN_00804cb4(param_2,3);
      }
    }
  }
  *in_FS_OFFSET = iStack_130;
  FUN_00804958(&local_c,2);
  return;
}

