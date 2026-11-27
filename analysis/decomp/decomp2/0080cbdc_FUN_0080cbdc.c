// 0080cbdc FUN_0080cbdc size=30

undefined4 FUN_0080cbdc(int param_1,int param_2)

{
  if ((param_1 < DAT_008c20f8) || ((param_1 == DAT_008c20f8 && (param_2 <= DAT_008c20fc)))) {
    return CONCAT31((int3)((uint)param_1 >> 8),1);
  }
  return 0;
}

