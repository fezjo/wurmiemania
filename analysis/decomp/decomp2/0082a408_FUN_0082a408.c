// 0082a408 FUN_0082a408 size=102

int FUN_0082a408(int *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  
  FUN_00829f24(param_1,param_1,param_3);
  iVar1 = param_1[10];
  if ((param_2 < 0) || (*(int *)(iVar1 + 0x20) <= param_2)) {
    FUN_00825f90((undefined4 *)PTR_PTR_008c3f70);
  }
  FUN_0082a4c0((int)param_1);
  GdiFlush();
  if (0 < *(int *)(iVar1 + 0x38)) {
    param_2 = (*(int *)(iVar1 + 0x38) - param_2) + -1;
  }
  iVar2 = FUN_00826270(*(int *)(iVar1 + 0x34),(uint)*(ushort *)(iVar1 + 0x3e),0x20);
  return iVar2 * param_2 + *(int *)(iVar1 + 0x2c);
}

