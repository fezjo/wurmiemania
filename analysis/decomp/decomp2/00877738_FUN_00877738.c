// 00877738 FUN_00877738 size=31

undefined4 FUN_00877738(int param_1)

{
  int *piVar1;
  
  if (*(int *)(param_1 + 0x1c) == 0) {
    piVar1 = FUN_008742b0((int *)PTR_PTR_00873450,'\x01',param_1);
    *(int **)(param_1 + 0x1c) = piVar1;
  }
  return *(undefined4 *)(param_1 + 0x1c);
}

