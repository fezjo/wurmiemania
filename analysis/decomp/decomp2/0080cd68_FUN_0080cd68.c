// 0080cd68 FUN_0080cd68 size=35

undefined4 FUN_0080cd68(undefined *param_1,int param_2)

{
  undefined4 uVar1;
  byte *pbVar2;
  
  uVar1 = 0;
  if (DAT_008c574c != '\0') {
    pbVar2 = FUN_00804df4(param_1);
    uVar1 = FUN_0080ccf0(pbVar2,param_2 + -1);
  }
  return uVar1;
}

