// 0082d214 FUN_0082d214 size=70

undefined4 FUN_0082d214(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  
  if (param_1 != (int *)0x0) {
    *param_1 = 0;
  }
  if (DAT_008c5934 == (int *)0x0) {
    DAT_008c5934 = FUN_0082d2a8((int *)PTR_DAT_0082d0fc,'\x01',param_3);
  }
  piVar1 = DAT_008c5934;
  if (DAT_008c5934 != (int *)0x0) {
    piVar1 = DAT_008c5934 + 2;
  }
  FUN_00806318(param_1,piVar1);
  return 0;
}

