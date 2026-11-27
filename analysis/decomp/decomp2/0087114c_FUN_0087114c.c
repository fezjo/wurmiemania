// 0087114c FUN_0087114c size=193

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0087114c(byte *param_1,int param_2,undefined4 param_3,float param_4)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  byte local_10c [256];
  int local_c;
  byte *local_8;
  
  if (0 < param_2) {
    local_c = param_2;
    local_8 = param_1;
    if (param_4 < _DAT_00871210) {
      FUN_00804914("Assertion failure");
    }
    iVar2 = 0;
    pbVar3 = local_10c;
    do {
      iVar1 = FUN_00861854();
      if (0xff < iVar1) {
        iVar1 = 0xff;
      }
      *pbVar3 = (byte)iVar1;
      iVar2 = iVar2 + 1;
      pbVar3 = pbVar3 + 1;
    } while (iVar2 != 0x100);
    pbVar3 = local_8 + local_c * 4;
    for (; (int)local_8 < (int)pbVar3; local_8 = local_8 + 4) {
      *local_8 = local_10c[*local_8];
      local_8[1] = local_10c[local_8[1]];
      local_8[2] = local_10c[local_8[2]];
    }
  }
  return;
}

