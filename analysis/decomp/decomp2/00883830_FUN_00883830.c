// 00883830 FUN_00883830 size=63

void FUN_00883830(int param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 extraout_ECX;
  
  if (*(int *)(param_1 + 0x30) == 0) {
    uVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
    *(undefined4 *)(param_1 + 0x30) = uVar1;
  }
  iVar2 = FUN_00819390(*(int *)(param_1 + 0x30),param_2);
  if (iVar2 < 0) {
    FUN_00819188(*(int **)(param_1 + 0x30),param_2);
    FUN_00821b5c(param_2,param_1,extraout_ECX);
  }
  return;
}

