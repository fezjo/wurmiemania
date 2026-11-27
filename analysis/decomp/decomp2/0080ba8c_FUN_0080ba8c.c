// 0080ba8c FUN_0080ba8c size=51

undefined4 FUN_0080ba8c(undefined *param_1,double *param_2)

{
  char cVar1;
  int iVar2;
  int local_c;
  
  local_c = 1;
  cVar1 = FUN_0080b554(param_1,&local_c,param_2);
  if ((cVar1 == '\0') || (iVar2 = FUN_00804bf4((int)param_1), local_c <= iVar2)) {
    return 0;
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),1);
}

