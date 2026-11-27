// 00839f80 FUN_00839f80 size=75

void FUN_00839f80(int *param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  if (param_2 != (int *)param_1[0xc]) {
    if (param_1 == param_2) {
      piVar1 = FUN_0080c468((int *)PTR_DAT_00816994,'\x01',(undefined4 *)PTR_PTR_008c3f18);
      FUN_00804350((int)piVar1);
      param_3 = extraout_ECX;
    }
    if ((int *)param_1[0xc] != (int *)0x0) {
      FUN_0083d500((int *)param_1[0xc],param_1);
      param_3 = extraout_ECX_00;
    }
    if (param_2 != (int *)0x0) {
      FUN_0083d42c(param_2,param_1,param_3);
      FUN_00839710((int)param_1);
    }
  }
  return;
}

