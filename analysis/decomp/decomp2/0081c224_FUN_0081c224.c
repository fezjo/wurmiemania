// 0081c224 FUN_0081c224 size=137

LPCVOID FUN_0081c224(int param_1,SIZE_T *param_2)

{
  int *piVar1;
  LPCVOID pvVar2;
  LPCVOID extraout_ECX;
  
  if ((0 < (int)*param_2) && (*param_2 != *(SIZE_T *)(param_1 + 8))) {
    *param_2 = *param_2 + 0x1fff & 0xffffe000;
  }
  pvVar2 = *(LPCVOID *)(param_1 + 4);
  if (*param_2 != *(SIZE_T *)(param_1 + 0x10)) {
    if (*param_2 == 0) {
      FUN_00807648(pvVar2);
      pvVar2 = (LPCVOID)0x0;
    }
    else {
      if (*(SIZE_T *)(param_1 + 0x10) == 0) {
        pvVar2 = (LPCVOID)FUN_0080761c((uint)*(ushort *)PTR_DAT_008c3f94,*param_2);
      }
      else {
        pvVar2 = (LPCVOID)FUN_0080762c(pvVar2,*param_2,(uint)*(ushort *)PTR_DAT_008c3f94);
      }
      if (pvVar2 == (LPCVOID)0x0) {
        piVar1 = FUN_0080c468((int *)PTR_DAT_00816440,'\x01',(undefined4 *)PTR_PTR_008c4060);
        FUN_00804350((int)piVar1);
        pvVar2 = extraout_ECX;
      }
    }
  }
  return pvVar2;
}

