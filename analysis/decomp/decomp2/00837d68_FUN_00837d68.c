// 00837d68 FUN_00837d68 size=93

void FUN_00837d68(int param_1,char param_2,undefined4 param_3)

{
  int iVar1;
  
  if (param_1 != 0) {
    if (DAT_008c5b80 == (int *)0x0) {
      DAT_008c5b80 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
    }
    iVar1 = FUN_00819390((int)DAT_008c5b80,param_1);
    if (param_2 == '\0') {
      if (iVar1 != -1) {
        FUN_008191d4(DAT_008c5b80,iVar1);
      }
    }
    else if (iVar1 == -1) {
      FUN_00819188(DAT_008c5b80,param_1);
    }
  }
  return;
}

