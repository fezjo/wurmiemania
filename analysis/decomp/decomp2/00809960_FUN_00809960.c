// 00809960 FUN_00809960 size=64

byte * FUN_00809960(byte *param_1,byte *param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  if ((param_1 == (byte *)0x0) || (param_2 == (byte *)0x0)) {
    param_1 = (byte *)0x0;
  }
  else {
    iVar1 = FUN_008092e8((char *)param_2);
    iVar1 = FUN_008095e8(param_1,(byte *)0x7fffffff,param_2,param_4,param_3,iVar1);
    param_1[iVar1] = 0;
  }
  return param_1;
}

