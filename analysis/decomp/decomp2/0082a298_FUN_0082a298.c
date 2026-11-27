// 0082a298 FUN_0082a298 size=69

int FUN_0082a298(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  
  if (param_1[0xb] == 0) {
    FUN_0082a544(param_1,param_2,param_3);
    if (param_1[0xb] == 0) {
      piVar1 = FUN_00829034((int *)PTR_PTR_00828e70,'\x01',(int)param_1);
      param_1[0xb] = (int)piVar1;
      piVar1[0xb] = (int)param_1;
      piVar1[10] = *(int *)(*param_1 + 0x10);
      piVar1[0xd] = (int)param_1;
      piVar1[0xc] = (int)FUN_00829f24;
    }
  }
  return param_1[0xb];
}

