// 00818c4c FUN_00818c4c size=63

void FUN_00818c4c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  if (DAT_008c5860 == (int *)0x0) {
    DAT_008c5860 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
  }
  iVar1 = FUN_00819390((int)DAT_008c5860,param_1);
  if (iVar1 < 0) {
    FUN_00819188(DAT_008c5860,param_1);
  }
  return;
}

