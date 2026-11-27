// 0085aa30 FUN_0085aa30 size=143

char FUN_0085aa30(int param_1,undefined4 param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = *(int *)(DAT_008c5be0 + 0x6c);
  if (iVar3 == 0) {
LAB_0085aa5b:
    iVar2 = *(int *)(param_1 + 0x44);
    if ((iVar3 != iVar2) && (iVar2 != 0)) {
      iVar3 = FUN_0083b254(iVar2,param_2,0,param_3);
      if (iVar3 == 1) goto LAB_0085aa7b;
    }
    cVar1 = '\0';
  }
  else {
    iVar2 = FUN_0083b254(iVar3,param_2,0,param_3);
    if (iVar2 != 1) goto LAB_0085aa5b;
LAB_0085aa7b:
    cVar1 = '\x01';
  }
  if (cVar1 == '\0') {
    uVar4 = FUN_00803d10(param_3,(int)PTR_PTR_00845b1c);
    if ((((char)uVar4 != '\0') && (*(char *)((int)param_3 + 0x6a) != '\0')) &&
       ((char)param_3[0x18] != '\0')) {
      FUN_00846608(param_3,*(short *)((int)param_3 + 0x42) != 0);
    }
  }
  return cVar1;
}

