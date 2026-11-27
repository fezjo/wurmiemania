// 0081d1e0 FUN_0081d1e0 size=58

void FUN_0081d1e0(int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = (**(code **)(**(int **)(param_1 + 4) + 0xc))
                    (*(int **)(param_1 + 4),*(undefined4 *)(param_1 + 8),
                     *(undefined4 *)(param_1 + 0xc));
  *(int *)(param_1 + 0x14) = iVar1;
  if (iVar1 == 0) {
    piVar2 = FUN_0080c468((int *)PTR_DAT_00816608,'\x01',(undefined4 *)PTR_PTR_008c401c);
    FUN_00804350((int)piVar2);
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}

