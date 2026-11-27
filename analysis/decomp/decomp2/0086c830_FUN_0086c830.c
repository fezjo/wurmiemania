// 0086c830 FUN_0086c830 size=59

void FUN_0086c830(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  if (DAT_008c85b8 == (int *)0x0) {
    DAT_008c85b8 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
  }
  iVar1 = FUN_00819390((int)DAT_008c85b8,param_1);
  if (iVar1 < 0) {
    FUN_00819188(DAT_008c85b8,param_1);
  }
  return;
}

