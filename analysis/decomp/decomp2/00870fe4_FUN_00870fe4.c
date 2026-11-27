// 00870fe4 FUN_00870fe4 size=243

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00870fe4(byte *param_1,int param_2,undefined4 param_3,float param_4)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  byte local_110 [256];
  float local_10;
  int local_c;
  byte *local_8;
  
  if (0 < param_2) {
    local_c = param_2;
    local_8 = param_1;
    if (param_4 <= _DAT_008710d8) {
      FUN_00804914("Assertion failure");
    }
    if (_DAT_0087112c <= (float10)param_4) {
      local_10 = _DAT_00871138 / param_4;
    }
    else {
      local_10 = 10.0;
    }
    iVar2 = 0;
    pbVar3 = local_110;
    do {
      FUN_008615cc();
      iVar1 = FUN_00861854();
      *pbVar3 = (byte)iVar1;
      iVar2 = iVar2 + 1;
      pbVar3 = pbVar3 + 1;
    } while (iVar2 != 0x100);
    pbVar3 = local_8 + local_c * 4;
    for (; (int)local_8 < (int)pbVar3; local_8 = local_8 + 4) {
      *local_8 = local_110[*local_8];
      local_8[1] = local_110[local_8[1]];
      local_8[2] = local_110[local_8[2]];
    }
  }
  return;
}

