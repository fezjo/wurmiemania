// 00819d80 FUN_00819d80 size=149

void FUN_00819d80(int *param_1,int *param_2)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_130;
  undefined1 *puStack_12c;
  undefined1 *puStack_128;
  byte local_118 [256];
  int local_18;
  int local_14;
  undefined1 local_10;
  int local_c;
  undefined1 local_8;
  undefined1 auStack_7 [3];
  
  puStack_128 = auStack_7 + 3;
  local_18 = 0;
  puStack_12c = &LAB_00819e15;
  uStack_130 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_130;
  if (param_1[1] == 0) {
    FUN_00803ad4(*param_1,local_118);
    FUN_00804b98(param_2,local_118);
  }
  else {
    puStack_128 = auStack_7 + 3;
    FUN_00803d80((int *)param_1[1],&local_18,0);
    local_14 = local_18;
    local_10 = 0xb;
    local_c = FUN_00819d40((int)param_1);
    local_8 = 0;
    FUN_008099e0((byte *)"%s[%d]",&local_14,1,param_2);
  }
  *in_FS_OFFSET = uStack_130;
  puStack_128 = &LAB_00819e1c;
  puStack_12c = (undefined1 *)0x819e14;
  FUN_00804934(&local_18);
  return;
}

