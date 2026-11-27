// 00828558 FUN_00828558 size=39

void FUN_00828558(int param_1)

{
  int iVar1;
  undefined4 extraout_ECX;
  
  FUN_0082922c(*(int **)(param_1 + 0x28));
  iVar1 = FUN_00803b54((int *)PTR_PTR_00823cfc,'\x01',extraout_ECX);
  *(int *)(param_1 + 0x28) = iVar1;
  FUN_00829228(iVar1);
  return;
}

