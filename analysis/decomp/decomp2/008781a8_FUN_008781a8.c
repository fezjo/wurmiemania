// 008781a8 FUN_008781a8 size=378

void FUN_008781a8(int param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  
  FUN_0086b834();
  piVar3 = *(int **)(param_1 + 0x6c);
  if (piVar3 != (int *)0x0) {
    if ((char)piVar3[0xf] == '\0') {
      FUN_0087592c(piVar3,param_2,param_1);
    }
    else if ((char)piVar3[0xf] == '\x02') {
      FUN_0087592c(piVar3,param_2,param_1);
      return;
    }
  }
  if (((*(int *)(param_1 + 0x68) == 0) || (*PTR_DAT_008c3ebc == '\0')) ||
     (*PTR_DAT_008c3b98 != '\0')) {
    bVar1 = false;
  }
  else {
    if (*(int *)(param_1 + 0x74) == 0) {
      iVar2 = FUN_00878be4(*(int *)(param_1 + 4),*(uint **)(param_1 + 0x68));
      *(int *)(param_1 + 0x74) = iVar2;
      if (iVar2 == 0) {
        FUN_00804934((int *)(param_1 + 0x68));
      }
      else {
        FUN_00878460(iVar2,param_1);
      }
    }
    if ((*(int *)(param_1 + 0x74) == 0) ||
       (iVar2 = FUN_008777a4(*(int *)(*(int *)(param_1 + 0x74) + 0x18)),
       *(char *)(iVar2 + 0x22) != '\0')) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  if (bVar1) {
    if (*(char *)(param_1 + 0x24) == '\0') {
      FUN_0086eddc(*(int *)(param_2 + 0x5c));
    }
    FUN_008779c0(*(int *)(param_1 + 0x18),(int *)param_2);
    piVar3 = (int *)FUN_008777a4(*(int *)(*(int *)(param_1 + 0x74) + 0x18));
    FUN_008767b8(piVar3,param_2,*(int *)(param_1 + 0x74));
    iVar2 = FUN_008777a4(*(int *)(param_1 + 0x18));
    if ((*(char *)(iVar2 + 0x22) == '\0') &&
       (iVar2 = FUN_008777a4(*(int *)(param_1 + 0x18)), *(char *)(iVar2 + 0x34) == '\0')) {
      iVar2 = FUN_008777a4(*(int *)(*(int *)(param_1 + 0x74) + 0x18));
      if (*(char *)(iVar2 + 0x34) == '\0') {
        FUN_0086bbf8();
      }
      else {
        FUN_0086b9fc();
      }
    }
    else {
      iVar2 = FUN_008777a4(*(int *)(*(int *)(param_1 + 0x74) + 0x18));
      if (*(char *)(iVar2 + 0x34) == '\0') {
        FUN_0086bab8();
      }
      else {
        FUN_0086b9fc();
      }
    }
  }
  else {
    iVar2 = FUN_008777a4(*(int *)(param_1 + 0x18));
    if ((*(char *)(iVar2 + 0x22) == '\0') && (*(char *)(param_1 + 0x24) == '\0')) {
      FUN_0086eddc(*(int *)(param_2 + 0x5c));
    }
    FUN_008779c0(*(int *)(param_1 + 0x18),(int *)param_2);
  }
  piVar3 = *(int **)(param_1 + 0x6c);
  if ((piVar3 != (int *)0x0) && ((char)piVar3[0xf] == '\x01')) {
    FUN_0087592c(piVar3,param_2,param_1);
  }
  FUN_0086b85c();
  return;
}

