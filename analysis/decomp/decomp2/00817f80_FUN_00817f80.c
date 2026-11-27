// 00817f80 FUN_00817f80 size=67

undefined4 FUN_00817f80(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 local_14;
  
  local_14 = 1;
  iVar1 = *(int *)(param_1 + 0xc);
  iVar2 = *(int *)(iVar1 + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      iVar1 = FUN_00819334(*(undefined4 **)(param_1 + 0xc),iVar3);
      iVar1 = thunk_FUN_00803db4(param_2,iVar1);
      if ((char)iVar1 != '\0') goto LAB_00817fba;
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  local_14 = 0;
LAB_00817fba:
  return CONCAT31((int3)((uint)iVar1 >> 8),local_14);
}

