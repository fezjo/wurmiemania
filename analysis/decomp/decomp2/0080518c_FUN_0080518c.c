// 0080518c FUN_0080518c size=14

void FUN_0080518c(BSTR param_1,LPCSTR param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_2 != (LPCSTR)0x0) {
    iVar1 = *(int *)(param_2 + -4);
  }
  FUN_008050a0(param_1,param_2,iVar1);
  return;
}

