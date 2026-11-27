// 0081988c FUN_0081988c size=43

void FUN_0081988c(int param_1,uint param_2,char param_3)

{
  byte *pbVar1;
  int *piVar2;
  
  if (*(uint *)(param_1 + 4) <= param_2) {
    if ((int)param_2 < 0) {
      piVar2 = FUN_0080c468((int *)PTR_DAT_00816824,'\x01',(undefined4 *)PTR_PTR_008c3fe4);
      FUN_00804350((int)piVar2);
      return;
    }
    FUN_008197e8(param_1,param_2 + 1);
  }
  if (param_3 == '\0') {
    pbVar1 = (byte *)(*(int *)(param_1 + 8) + ((int)param_2 >> 3));
    *pbVar1 = *pbVar1 & ~('\x01' << (param_2 & 7));
    return;
  }
  pbVar1 = (byte *)(*(int *)(param_1 + 8) + ((int)param_2 >> 3));
  *pbVar1 = *pbVar1 | '\x01' << (param_2 & 7);
  return;
}

