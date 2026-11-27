// 00842860 FUN_00842860 size=67

void FUN_00842860(int param_1,int *param_2)

{
  int *piVar1;
  
  FUN_00804934(param_2);
  if (*(int *)(param_1 + 4) != 0) {
    if (*(int *)(*(int *)(param_1 + 4) + 8) == 0) {
      piVar1 = FUN_0080c468((int *)PTR_DAT_00807bec,'\x01',(undefined4 *)PTR_PTR_008c3d98);
      FUN_00804350((int)piVar1);
    }
    FUN_00804988(param_2,*(undefined4 **)(*(int *)(param_1 + 4) + 8));
  }
  return;
}

