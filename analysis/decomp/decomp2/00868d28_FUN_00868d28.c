// 00868d28 FUN_00868d28 size=71

int FUN_00868d28(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  bool bVar4;
  int local_14;
  
  iVar1 = *(int *)(param_1 + 0xc);
  bVar4 = iVar1 == 0;
  if (iVar1 < 1) {
    local_14 = -1;
  }
  else {
    iVar2 = iVar1;
    piVar3 = *(int **)(param_1 + 8);
    do {
      if (iVar2 == 0) break;
      iVar2 = iVar2 + -1;
      bVar4 = param_2 == *piVar3;
      piVar3 = piVar3 + 1;
    } while (!bVar4);
    if (bVar4) {
      local_14 = (iVar1 - iVar2) + -1;
    }
    else {
      local_14 = -1;
    }
  }
  return local_14;
}

