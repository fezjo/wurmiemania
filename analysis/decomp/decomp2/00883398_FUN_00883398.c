// 00883398 FUN_00883398 size=121

void FUN_00883398(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  if (*(char *)(param_1 + 0x60) == '\x01') {
    if (DAT_008c8740 == (int *)0x0) {
      DAT_008c8740 = (int *)FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
    }
    iVar1 = FUN_00819390((int)DAT_008c8740,param_1);
    if (iVar1 < 0) {
      FUN_00819188(DAT_008c8740,param_1);
      if (DAT_008c8744 == (int *)0x0) {
        DAT_008c8744 = FUN_00883460((int *)PTR_DAT_0088333c,'\x01',extraout_ECX);
        return;
      }
    }
  }
  else if (*(char *)(param_1 + 0x60) == '\x02') {
    iVar1 = *(int *)PTR_DAT_008c3eb8;
    *(int *)(iVar1 + 0x104) = param_1;
    *(undefined1 **)(iVar1 + 0x100) = &LAB_008838ec;
  }
  return;
}

