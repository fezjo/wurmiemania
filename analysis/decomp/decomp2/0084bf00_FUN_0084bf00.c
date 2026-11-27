// 0084bf00 FUN_0084bf00 size=39

undefined4 FUN_0084bf00(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  
  if (*(int *)(param_1 + 0x4c) == 0) {
    piVar1 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',param_3);
    *(int **)(param_1 + 0x4c) = piVar1;
  }
  (**(code **)(**(int **)(param_1 + 0x4c) + 0x3c))(*(int **)(param_1 + 0x4c),1);
  return *(undefined4 *)(param_1 + 0x4c);
}

