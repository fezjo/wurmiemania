// 0088d240 FUN_0088d240 size=94

void FUN_0088d240(int param_1,int *param_2)

{
  uint local_30;
  undefined1 local_2c;
  uint local_28;
  undefined1 local_24;
  int local_20;
  undefined1 local_1c;
  int local_18;
  undefined1 local_14;
  
  local_30 = (uint)*(byte *)(param_1 + 0xc);
  local_2c = 0;
  local_28 = (uint)*(byte *)(param_1 + 0xd);
  local_24 = 0;
  local_20 = *(int *)(param_1 + 0x10);
  local_1c = 0;
  local_18 = (local_28 + local_20) - local_30;
  local_14 = 0;
  FUN_008099e0((byte *)"ASCII [#%d, #%d] -> Glyphs [%d, %d]",&local_30,3,param_2);
  return;
}

