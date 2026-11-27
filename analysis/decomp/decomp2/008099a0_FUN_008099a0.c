// 008099a0 FUN_008099a0 size=64

byte * FUN_008099a0(byte *param_1,byte *param_2,byte *param_3,undefined4 param_4,undefined4 param_5)

{
  int iVar1;
  
  if ((param_1 == (byte *)0x0) || (param_3 == (byte *)0x0)) {
    param_1 = (byte *)0x0;
  }
  else {
    iVar1 = FUN_008092e8((char *)param_3);
    iVar1 = FUN_008095e8(param_1,param_2,param_3,param_4,param_5,iVar1);
    param_1[iVar1] = 0;
  }
  return param_1;
}

