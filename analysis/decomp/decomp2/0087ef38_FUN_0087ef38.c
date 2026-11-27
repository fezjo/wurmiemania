// 0087ef38 FUN_0087ef38 size=44

void FUN_0087ef38(int param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 0xc);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      piVar1 = (int *)FUN_0086f9d0(param_1,iVar3);
      (**(code **)(*piVar1 + 0x30))(piVar1,param_2);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

