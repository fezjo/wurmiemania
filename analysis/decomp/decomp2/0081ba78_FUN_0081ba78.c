// 0081ba78 FUN_0081ba78 size=55

void FUN_0081ba78(int *param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  
  if (param_3 != 0) {
    iVar1 = (**(code **)(*param_1 + 0xc))(param_1,param_2,param_3);
    if (param_3 != iVar1) {
      piVar2 = FUN_0080c468((int *)PTR_DAT_00816608,'\x01',(undefined4 *)PTR_PTR_008c401c);
      FUN_00804350((int)piVar2);
    }
  }
  return;
}

